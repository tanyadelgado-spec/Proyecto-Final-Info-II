#include "agentemushu.h"
#include "imagen.h"
#include <QSettings>
#include <algorithm>
#include <cmath>

QString nombreAccion(TipoAccion a) {
    switch (a) {
    case TipoAccion::IrADocumento:
        return QStringLiteral("Señalar Documento");
    case TipoAccion::EvitarObstaculo:
        return QStringLiteral("Advertir Obstáculo");
    case TipoAccion::AdvertirVacio:
        return QStringLiteral("Advertir Vacío");
    case TipoAccion::DescansarEnergia:
        return QStringLiteral("Recomendar Descanso");
    case TipoAccion::ApurarTiempo:
        return QStringLiteral("Apurar por el Tiempo");
    case TipoAccion::Animar:
        return QStringLiteral("Animar");
    case TipoAccion::RecomendarRepresentante:
        return QStringLiteral("Recomendar Representante");
    case TipoAccion::RecomendarArgumento:
        return QStringLiteral("Recomendar Argumento");
    case TipoAccion::AdvertirTiempoAsamblea:
        return QStringLiteral("Advertir Tiempo (Asamblea)");
    default: return QString();
    }
}

//Percepción
Percepcion PercepcionMushu::percibir(const EstadoJuego &e) const {
    Percepcion p;
    p.estado = e;
    p.urgenciaTiempo = e.tiempoTotal > 0 ? std::clamp(1.0 - e.tiempoRestante / e.tiempoTotal, 0.0, 1.0) : 1.0;
    p.fatiga = std::clamp(1.0 - e.energia / 100.0, 0.0, 1.0);
    p.objetivoLejano = e.hayObjetivo && std::abs(e.posObjetivo.x() - e.posJugador.x()) > 250;
    p.peligroObstaculo = e.distObstaculo >= 0 && e.distObstaculo < 260;
    p.peligroVacio = e.distVacio >= 0 && e.distVacio < 260;

    return p;
}

//Aprendizaje
AprendizajeMushu::AprendizajeMushu() : m_est(int(TipoAccion::Total)) {
    cargar();
}

double AprendizajeMushu::peso(TipoAccion a) const {
    const Estad &s = m_est[int(a)];
    return 0.6 + 0.8 * double(s.exitos + 1) / double(s.usos + 2);
}

void AprendizajeMushu::registrarAccion(TipoAccion a, const EstadoJuego &e) {
    m_est[int(a)].usos++;

    m_pend.activo = true;
    m_pend.accion = a;
    m_pend.progresoBase = e.progreso;
    m_pend.t0 = e.tiempoRestante;
    m_pend.energiaBase = e.energia;
}

void AprendizajeMushu::evaluar(const EstadoJuego &e) {
    if (!m_pend.activo)
        return;
    const bool advertencia = m_pend.accion == TipoAccion::EvitarObstaculo ||
                             m_pend.accion == TipoAccion::AdvertirVacio ||
                             m_pend.accion == TipoAccion::DescansarEnergia;
    if (!advertencia && e.progreso > m_pend.progresoBase) {          //la recomendación produjo progreso
        m_est[int(m_pend.accion)].exitos++;
        m_pend.activo = false;
        return;
    }
    if (m_pend.t0 - e.tiempoRestante >= VENTANA) {
        if (advertencia && e.energia >= m_pend.energiaBase - 5.0)
            m_est[int(m_pend.accion)].exitos++;
        m_pend.activo = false;
    }
}

void AprendizajeMushu::registrarPartida(bool victoria) {
    m_partidas++;
    if (victoria) m_victorias++;
    guardar();
}

void AprendizajeMushu::reiniciar() {
    m_est = QVector<Estad>(int(TipoAccion::Total));
    m_partidas = m_victorias = 0;
    m_pend = Pendiente();
    guardar();
}

void AprendizajeMushu::cargar() {
    QSettings s(QStringLiteral("InformaticaII"), QStringLiteral("MulanConstituyente91"));
    for (int i = 0; i < m_est.size(); ++i) {
        m_est[i].usos = s.value(QStringLiteral("mushu/%1/usos").arg(i), 0).toInt();
        m_est[i].exitos = s.value(QStringLiteral("mushu/%1/exitos").arg(i), 0).toInt();
    }
    m_partidas = s.value(QStringLiteral("mushu/partidas"), 0).toInt();
    m_victorias = s.value(QStringLiteral("mushu/victorias"), 0).toInt();
}

void AprendizajeMushu::guardar() const {
    QSettings s(QStringLiteral("InformaticaII"), QStringLiteral("MulanConstituyente91"));
    for (int i = 0; i < m_est.size(); ++i) {
        s.setValue(QStringLiteral("mushu/%1/usos").arg(i), m_est[i].usos);
        s.setValue(QStringLiteral("mushu/%1/exitos").arg(i), m_est[i].exitos);
    }
    s.setValue(QStringLiteral("mushu/partidas"), m_partidas);
    s.setValue(QStringLiteral("mushu/victorias"), m_victorias);
}

QString AprendizajeMushu::resumen() const {
    QString h = QStringLiteral("<p><b>Lo que Mushu ha aprendido</b> (%1 partidas, %2 victorias):</p><ul>").arg(m_partidas).arg(m_victorias);
    bool alguno = false;
    for (int i = 0; i < m_est.size(); ++i) {
        if (m_est[i].usos == 0)
            continue;
        alguno = true;
        h += QStringLiteral("<li>%1: %2 usos, %3 aciertos (%4%) &rarr; peso %5</li>")
                 .arg(nombreAccion(TipoAccion(i))).arg(m_est[i].usos).arg(m_est[i].exitos)
                 .arg(100 * m_est[i].exitos / m_est[i].usos).arg(peso(TipoAccion(i)), 0, 'f', 2);
    }
    if (!alguno)
        h += QStringLiteral("<li>Aún no tiene experiencia. ¡Pídele ayuda con la tecla H!</li>");
    return h + QStringLiteral("</ul>");
}

//Razonamiento
Decision RazonamientoMushu::decidir(const Percepcion &p, const AprendizajeMushu &ap) const {
    const EstadoJuego &e = p.estado;
    QVector<Decision> c;
    auto add = [&](TipoAccion a, double u) {
        if (u > 0)
            c.append({a, u * ap.peso(a)});
    };

    if (e.nivel == 1) {
        if (e.hayObjetivo)
            add(TipoAccion::IrADocumento, 0.7 + (p.objetivoLejano ? 0.2 : 0.0) + 0.2 * p.urgenciaTiempo);
        if (p.peligroObstaculo)
            add(TipoAccion::EvitarObstaculo, 1.0 + 0.6 * (1.0 - e.distObstaculo / 260.0));
        if (p.peligroVacio)
            add(TipoAccion::AdvertirVacio, 1.1 + 0.6 * (1.0 - e.distVacio / 260.0));
        if (e.energia < 35.0)
            add(TipoAccion::DescansarEnergia, 0.8 + p.fatiga);
        if (p.urgenciaTiempo > 0.6 && e.progreso < e.meta)
            add(TipoAccion::ApurarTiempo, 0.6 + p.urgenciaTiempo);
    } else {
        if (e.hayObjetivo && !e.seleccionEsMejor && !e.eligiendoArgumento)
            add(TipoAccion::RecomendarRepresentante, 1.0 + 0.4 * e.probMejor);
        if (e.repSeleccionado >= 0 && !e.argSeleccion.isEmpty())
            add(TipoAccion::RecomendarArgumento, 1.1 + (e.eligiendoArgumento ? 0.5 : 0.0));
        if (p.urgenciaTiempo > 0.6)
            add(TipoAccion::AdvertirTiempoAsamblea, 0.6 + p.urgenciaTiempo);
    }
    add(TipoAccion::Animar, 0.35);
    return *std::max_element(c.begin(), c.end(), [](const Decision &a, const Decision &b) { return a.utilidad < b.utilidad; });
}

bool RazonamientoMushu::esUrgente(const Decision &d) const {
    switch (d.accion) {
    case TipoAccion::EvitarObstaculo:
    case TipoAccion::AdvertirVacio:
    case TipoAccion::DescansarEnergia:
    case TipoAccion::ApurarTiempo:
    case TipoAccion::AdvertirTiempoAsamblea:
        return d.utilidad > 1.2;
    default:
        return false;
    }
}

//Acción
QString AccionMushu::ejecutar(const Decision &d, const Percepcion &p) {
    const EstadoJuego &e = p.estado;
    m_restante = 0;
    auto lado = [&](const QPointF &t) {
        return t.x() >= e.posJugador.x()
            ? QStringLiteral("a la derecha")
            : QStringLiteral("a la izquierda"); };
    auto pasos = [&](double dx) {
        return qMax(1, int(std::abs(dx) / 50.0)); };

    switch (d.accion) {
    case TipoAccion::IrADocumento: {
        m_destino = e.posObjetivo + QPointF(0, -50); m_restante = 4.0;
        const bool arriba = e.posObjetivo.y() < e.posJugador.y() - 60;
        return QStringLiteral("El documento «%1» está a unos %2 pasos %3%4.")
            .arg(e.nombreObjetivo).arg(pasos(e.posObjetivo.x() - e.posJugador.x())).arg(lado(e.posObjetivo))
            .arg(arriba ? QStringLiteral(", más arriba: busca plataformas para subir") : QString());
    }
    case TipoAccion::EvitarObstaculo:
        m_destino = e.posObstaculo + QPointF(0, -60); m_restante = 3.0;
        return QStringLiteral("¡Cuidado! Un muro de burocracia a unos %1 pasos. ¡Salta!").arg(pasos(e.distObstaculo));
    case TipoAccion::AdvertirVacio:
        m_destino = e.posVacio + QPointF(0, -60); m_restante = 3.0;
        return QStringLiteral("¡Hay un vacío a unos %1 pasos! Salta antes del borde o usa la plataforma móvil.").arg(pasos(e.distVacio));
    case TipoAccion::DescansarEnergia:
        return QStringLiteral("Tu energía está en %1%. Quédate quieta unos segundos para recuperarla.").arg(int(e.energia));
    case TipoAccion::ApurarTiempo:
        return QStringLiteral("Quedan %1 s y faltan %2 por lograr. ¡Prioriza lo más cercano!").arg(int(e.tiempoRestante)).arg(e.meta - e.progreso);
    case TipoAccion::RecomendarRepresentante:
        m_destino = e.posObjetivo + QPointF(0, -40); m_restante = 4.0;
        return QStringLiteral("Habla primero con %1: usa «%2» (probabilidad estimada %3%).")
            .arg(e.nombreObjetivo, e.mejorArgumento).arg(int(e.probMejor * 100));
    case TipoAccion::RecomendarArgumento:
        return QStringLiteral("Con %1 funcionará mejor «%2» (probabilidad estimada %3%).")
            .arg(e.nombreSeleccion, e.argSeleccion).arg(int(e.probSeleccion * 100));
    case TipoAccion::AdvertirTiempoAsamblea:
        return QStringLiteral("Quedan %1 s y llevas %2 de %3 apoyos. ¡No dudes más!").arg(int(e.tiempoRestante)).arg(e.progreso).arg(e.meta);
    default:
        return QStringLiteral("Vas bien: %1/%2. ¡La sabiduría está de tu lado!").arg(e.progreso).arg(e.meta);
    }
}

//Agente
AgenteMushu::AgenteMushu(QObject *parent) : QObject(parent) {}
AgenteMushu::~AgenteMushu() {}

bool AgenteMushu::intervenir(const EstadoJuego &e, bool soloSiUrgente) {
    const Percepcion p = m_percepcion.percibir(e);              //percepción
    const Decision d = m_razonamiento.decidir(p, m_aprendizaje); //razonamiento
    if (soloSiUrgente && !m_razonamiento.esUrgente(d))
        return false;
    const QString msg = m_accion.ejecutar(d, p);                //acción
    m_aprendizaje.registrarAccion(d.accion, e);                 //aprendizaje
    emit mensaje(msg);

    return true;
}

void AgenteMushu::solicitarAyuda(const EstadoJuego &e) {
    if (m_enfriamiento > 0) {
        emit mensaje(QStringLiteral("Mushu se está recuperando… (%1 s)").arg(int(std::ceil(m_enfriamiento))));
        return;
    }
    intervenir(e, false);
    m_enfriamiento = 6.0;
}

void AgenteMushu::actualizar(double dt, const std::function<EstadoJuego()> &obtenerEstado) {
    m_enfriamiento = qMax(0.0, m_enfriamiento - dt);
    m_enfriamientoAuto -= dt;
    m_accion.avanzar(dt);
    m_acum += dt;
    if (m_acum < 0.5)
        return;
    m_acum = 0;

    const EstadoJuego e = obtenerEstado();
    m_aprendizaje.evaluar(e);
    if (m_autonomo && m_enfriamiento <= 0 && m_enfriamientoAuto <= 0) {
        if (intervenir(e, true)) {
            m_enfriamiento = 3.0;
            m_enfriamientoAuto = 9.0;
        }
    }
}

void AgenteMushu::finPartida(bool victoria) {
    m_aprendizaje.registrarPartida(victoria); }

void AgenteMushu::crearSprite(QGraphicsScene *escena, const QPointF &pos, int ancho, int alto) {
    m_sprite = escena->addPixmap(cargarPixmap(QStringLiteral(":/Characters/mushu.png"), ancho, alto));
    m_sprite->setZValue(11);
    m_sprite->setPos(pos);
}

void AgenteMushu::volar(const QPointF &reposo, double dt) {
    if (!m_sprite)
        return;
    const QPointF objetivo = m_accion.tieneDestino() ? m_accion.destino() : reposo;
    m_sprite->setPos(m_sprite->pos() + (objetivo - m_sprite->pos()) * std::min(1.0, 4.0 * dt));   //vuelo suave
}
