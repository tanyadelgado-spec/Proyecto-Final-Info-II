#include "nivel2asamblea.h"
#include "imagen.h"
#include <QRandomGenerator>
#include <QPen>
#include <QBrush>
#include <QtMath>
#include <algorithm>
#include <cmath>

Nivel2Asamblea::Nivel2Asamblea(const AtributosMulan &at, const QVector<int> &docs, bool autonomo, QObject *parent)
    : Nivel(parent), m_atributos(at), m_docs(docs) {
    m_tiempo = m_tiempoTotal = 150.0; //Tiempo de la partida
    m_escena->setSceneRect(0, 0, 960, 540);
    m_agente = new AgenteMushu(this);
    m_agente->setAutonomo(autonomo);
    connect(m_agente, &AgenteMushu::mensaje, this, [this](const QString &t) { emit mensaje(QStringLiteral("Mushu"), t); });
    m_flota = std::make_unique<Oscilacion>(14.0, 70.0, 1.0);
    construirEscenario();
    setSeleccion(m_reps.isEmpty() ? 0 : m_reps.first()->numero());
}

// Sprites del nivel 2
void Nivel2Asamblea::construirEscenario() {
    m_escena->setBackgroundBrush(QBrush(cargarImagen(QStringLiteral(":/Backgrounds/fondo_nivel2.png"), 960, 540)));
    crearEfecto(cargarPixmap(QStringLiteral(":/Effects/efecto_apoyo.png"), 64, 64));

    const double ys[6] = {190, 140, 110, 110, 140, 190}; //Representantes en semicírculo
    for (int i = 0; i < 6; ++i) {
        auto *r = new Representante(i + 1, 75 + 150 * i, ys[i]);
        m_reps.append(r);
        agregar(r);
    }
    m_mulan = new Mulan(m_atributos, 80, 90);//Mulán en el estrado
    m_mulan->colocar(440, 390);
    m_escena->addItem(m_mulan);
    m_agente->crearSprite(m_escena, QPointF(448, 335), 48, 70);

    const QBrush fondoPanel(QColor(40, 22, 16, 225));
    const QPen bordePanel(QColor(201, 151, 46), 3);
    m_panelInfo = m_escena->addRect(20, 340, 400, 190, bordePanel, fondoPanel);
    m_panelAccion = m_escena->addRect(540, 340, 400, 190, bordePanel, fondoPanel);
    m_panelInfo->setZValue(50);
    m_panelAccion->setZValue(50);
    m_txtInfo = m_escena->addText(QString());
    m_txtAccion = m_escena->addText(QString());
    for (QGraphicsTextItem *t : {m_txtInfo, m_txtAccion}) {
        t->setDefaultTextColor(QColor(243, 230, 200));
        t->setTextWidth(380);
        t->setZValue(60);
    }
    m_txtInfo->setPos(30, 344);
    m_txtAccion->setPos(550, 344);
    m_barra = m_escena->addRect(560, 482, 360, 26, QPen(QColor(201, 151, 46), 2), QBrush(QColor(20, 10, 8)));
    m_zona = m_escena->addRect(710, 482, 60, 26, Qt::NoPen, QBrush(QColor(80, 190, 100)));
    m_marcador = m_escena->addRect(0, 0, 8, 38, QPen(Qt::white, 1), QBrush(QColor(230, 70, 50)));
    m_barra->setZValue(70);
    m_zona->setZValue(70);
    m_marcador->setZValue(70);
    mostrarMarcador(false);
}

QString Nivel2Asamblea::controles() const {
    return QStringLiteral("A/D o Flechas: Elegir Representante  |  E: Hablar  |  1-5: Elegir Argumento  |  Espacio/E: Detener Marcador  |  Esc: Cancelar  |  H: Mushu  |  P: Pausa");
}
int Nivel2Asamblea::contador() const {
    int n = 0;
    for (const Representante *r : m_reps)
        if (r->postura() == Postura::Apoya)
            ++n;
    return n;
}
QString Nivel2Asamblea::textoContador() const {
    return QStringLiteral("Apoyos: %1/%2").arg(contador()).arg(APOYOS_NECESARIOS); }

void Nivel2Asamblea::iniciar() {
    emit mensaje(QStringLiteral("Mushu"), QStringLiteral("¡La Asamblea nos espera! Convence al menos a %1 de los %2 delegados. Elígelo con ←/→, pulsa E y escoge un argumento (1-%3). Cada uno solo da %4 oportunidades.")
                                              .arg(APOYOS_NECESARIOS).arg(m_reps.size()).arg(qMax(1, int(m_docs.size()))).arg(Representante::INTENTOS_MAX));
}

//Datos
Representante *Nivel2Asamblea::repPorNumero(int n) const {
    for (Representante *r : m_reps)
        if (r->numero() == n)
            return r;
    return nullptr;
}
bool Nivel2Asamblea::quedanArgumentos(const Representante *r) const {
    for (int d : m_docs)
        if (!r->yaUsado(d))
            return true;
    return false;
}
Nivel2Asamblea::Mejor Nivel2Asamblea::mejorPara(Representante *r) const {
    Mejor m; m.r = r;
    if (!r || !r->puedeIntentar())
        return m;
    for (int d : m_docs) {
        if (r->yaUsado(d))
            continue;
        const double p = r->probabilidad(d, m_atributos.persuasion, 0.8);//Supone una precisión del 80%
        if (p > m.p) {
            m.p = p;
            m.doc = d;
        }
    }
    return m;
}
Nivel2Asamblea::Mejor Nivel2Asamblea::mejorGlobal() const {
    Mejor mejor;
    for (Representante *r : m_reps) {
        const Mejor m = mejorPara(r);
        if (m.p > mejor.p)
            mejor = m;
    }
    return mejor;
}

//Selección
void Nivel2Asamblea::setSeleccion(int n) {
    m_repSel = n;
    for (Representante *r : m_reps)
        r->setSeleccionado(r->numero() == n);
}
void Nivel2Asamblea::moverSeleccion(int d) {
    if (m_reps.isEmpty())
        return;
    int idx = 0;
    for (int i = 0; i < m_reps.size(); ++i)
        if (m_reps[i]->numero() == m_repSel)
            idx = i;
    setSeleccion(m_reps[(idx + d + m_reps.size()) % m_reps.size()]->numero());
}

//Mecánica de persuasión
void Nivel2Asamblea::iniciarArgumento() {
    Representante *r = repPorNumero(m_repSel);
    if (!r)
        return;
    if (!r->puedeIntentar()) {
        emit mensaje(QStringLiteral("Juego"), r->postura() == Postura::Apoya ? QStringLiteral("%1 ya te apoya.").arg(r->nombre())
                     : QStringLiteral("%1 ya no quiere recibir más propuestas.").arg(r->nombre()));
        return;
    }
    if (m_docs.isEmpty() || !quedanArgumentos(r)) {
        emit mensaje(QStringLiteral("Juego"), QStringLiteral("No te quedan argumentos nuevos para %1.").arg(r->nombre()));
        return;
    }
    m_fase = Fase::Argumento;
}

void Nivel2Asamblea::elegirArgumento(int n) {
    Representante *r = repPorNumero(m_repSel);
    if (!r || n < 1 || n > m_docs.size())
        return;
    const int doc = m_docs[n - 1];
    if (r->yaUsado(doc)) {
        emit mensaje(QStringLiteral("Juego"), QStringLiteral("Ya usaste ese argumento con %1.").arg(r->nombre()));
        return;
    }
    m_argumento = doc;
    const double T = 2.4 - 1.0 * r->resistencia();//más resistencia = marcador más veloz
    const double w0 = 2.0 * M_PI / T;
    m_marcadorFis = std::make_unique<Oscilacion>(150.0, 150.0 * w0 * w0, 1.1, 0.0);
    m_tPrecision = 0;
    m_fase = Fase::Precision;
    mostrarMarcador(true);
}

void Nivel2Asamblea::detenerMarcador() {
    if (m_fase != Fase::Precision || !m_marcadorFis)
        return;
    resolverIntento(1.0 - std::abs(m_marcadorFis->normalizada()));
}

void Nivel2Asamblea::resolverIntento(double precision) {
    mostrarMarcador(false);
    Representante *r = repPorNumero(m_repSel);
    if (!r) {
        m_fase = Fase::Seleccion;
        return;
    }
    const double af = r->afinidad(m_argumento);
    const double p = r->probabilidad(m_argumento, m_atributos.persuasion, precision);
    const bool exito = QRandomGenerator::global()->generateDouble() < p;
    m_energia = qMax(0.0, m_energia - 8.0);
    m_tiempo -= 6.0 / m_atributos.agilidad;
    r->registrarIntento(m_argumento, exito);
    r->reaccionar(exito);
    ++m_intentos;
    if (exito) {
        ++m_exitos;
        mostrarEfecto(r->sceneBoundingRect().center(), 1.2);
    }
    m_ultimoResultado = QStringLiteral("%1 escuchó «%2». Afinidad %3%, precisión del discurso %4%, persuasión ×%5, terquedad %6% → probabilidad %7%. %8")
                            .arg(r->nombre(), Documento::nombre(m_argumento)).arg(int(af * 100)).arg(int(precision * 100))
                            .arg(m_atributos.persuasion, 0, 'f', 2).arg(int(r->resistencia() * 100)).arg(int(p * 100))
                            .arg(exito ? QStringLiteral("¡Obtuviste su apoyo!")
                                       : (r->postura() == Postura::Rechaza ? QStringLiteral("No lo convenciste y no escuchará otras propuestas.")
                                                                           : QStringLiteral("No lo convenciste, pero aún tiene paciencia para un intento más.")));
    emit mensaje(QStringLiteral("Juego"), m_ultimoResultado);
    m_fase = Fase::Resultado;
    m_tResultado = 2;//Tiempo en pantalla resultadoo
}

void Nivel2Asamblea::evaluarFin() {
    if (m_resultado)
        return;
    const int apoyos = contador();
    if (apoyos >= APOYOS_NECESARIOS) {
        m_motivo = QStringLiteral("¡Reuniste los apoyos necesarios para aprobar las reformas!");
        finalizar(true);
        return;
    }
    if (m_energia <= 0) {
        m_motivo = QStringLiteral("Mulán se quedó sin voz, ni energía.");
        finalizar(false);
        return;
    }
    int posibles = 0;
    for (const Representante *r : m_reps)
        if (r->puedeIntentar() && quedanArgumentos(r))
            ++posibles;
    if (apoyos + posibles < APOYOS_NECESARIOS) {
        m_motivo = QStringLiteral("Ya no quedan suficientes representantes por convencer.");
        finalizar(false);
    }
}

void Nivel2Asamblea::mostrarMarcador(bool v) {
    m_barra->setVisible(v);
    m_zona->setVisible(v);
    m_marcador->setVisible(v);
}

void Nivel2Asamblea::alFinalizar(bool victoria) {
    mostrarMarcador(false);
    m_mulan->fijarPose(victoria ? Mulan::Pose::Victoria : Mulan::Pose::Derrota);
}

//Entrada teclado
void Nivel2Asamblea::teclaPresionada(QKeyEvent *e) {
    if (m_resultado)
        return;
    switch (e->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        if (m_fase == Fase::Seleccion)
            moverSeleccion(-1);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        if (m_fase == Fase::Seleccion)
            moverSeleccion(1);
        break;
    case Qt::Key_E:
    case Qt::Key_Return:
    case Qt::Key_Enter:
        if (m_fase == Fase::Seleccion)
            iniciarArgumento();
        else if (m_fase == Fase::Precision)
            detenerMarcador();
        break;
    case Qt::Key_Space:
        detenerMarcador();
        break;
    case Qt::Key_Escape:
        if (m_fase == Fase::Argumento)
            m_fase = Fase::Seleccion;
        break;
    case Qt::Key_H:
        m_agente->solicitarAyuda(estado());
        break;
    default:
        if (e->key() >= Qt::Key_1 && e->key() <= Qt::Key_9 && m_fase == Fase::Argumento)
            elegirArgumento(e->key() - Qt::Key_0);
        break;
    }
}


void Nivel2Asamblea::actualizar(double dt) {
    if (m_terminado)
        return;
    dt = std::min(dt, 0.05);
    if (enFinalizacion(dt)) {
        for (Entidad *e : m_entidades)
            e->actualizar(dt);
        actualizarEfecto(dt);
        return; }

    m_tiempo -= dt;
    if (m_tiempo <= 0) {
        m_tiempo = 0;
        m_motivo = QStringLiteral("Se agotó el tiempo del nivel.");
        finalizar(false);
        return;
    }
    for (Entidad *e : m_entidades)
        e->actualizar(dt);

    if (m_fase == Fase::Precision && m_marcadorFis) {
        m_marcadorFis->actualizar(dt);                       // péndulo no lineal que mueve el marcador
        m_tPrecision += dt;
        m_marcador->setPos(740 + m_marcadorFis->normalizada() * 176 - 4, 476);
        if (m_tPrecision > 8.0)
            resolverIntento(0.0);
    } else if (m_fase == Fase::Resultado) {
        m_tResultado -= dt;
        if (m_tResultado <= 0) {
            m_fase = Fase::Seleccion;
            evaluarFin();
        }
    }

    m_flota->actualizar(dt);
    m_agente->volar(QPointF(448, 335 + m_flota->posicion().x() * 0.4), dt);
    actualizarEfecto(dt);
    m_agente->actualizar(dt, [this]() {return estado(); });
    m_tPanel += dt;
    if (m_tPanel >= 0.1) {
        m_tPanel = 0;
        actualizarPaneles();
    }
}

void Nivel2Asamblea::actualizarPaneles() {
    QString info, accion;
    if (Representante *r = repPorNumero(m_repSel)) {
        const QString post = r->postura() == Postura::Apoya
                                 ? QStringLiteral("Apoya")
                                 : (r->postura() == Postura::Rechaza
                                        ? QStringLiteral("Rechaza")
                                        : QStringLiteral("Indeciso"));
        info = QStringLiteral("<b>%1</b><br>Resistencia: %2%<br>Le importan: %3<br>Intentos: %4/%5 · Postura: %6")
                   .arg(r->nombre()).arg(int(r->resistencia() * 100)).arg(r->pista()).arg(r->intentos()).arg(Representante::INTENTOS_MAX).arg(post);
    } else
        info = QStringLiteral("No hay representantes en este escenario.");
    info += QStringLiteral("<br><br>Energía: %1% · Apoyos: %2/%3").arg(int(m_energia)).arg(contador()).arg(APOYOS_NECESARIOS);

    switch (m_fase) {
    case Fase::Seleccion:
        accion = QStringLiteral("<b>Elige un representante a convencer</b><br>←/→ o A/D: Cambiar de representante<br>E: Hablar con el seleccionado<br>H: Pedir consejo a Mushu");
        break;
    case Fase::Argumento: {
        accion = QStringLiteral("<b>Elige tu argumento</b> (Esc para cancelar)<br>");
        const Representante *r = repPorNumero(m_repSel);
        for (int i = 0; i < m_docs.size(); ++i)
            accion += QStringLiteral("%1) %2%3<br>").arg(i + 1).arg(Documento::nombre(m_docs[i]), (r && r->yaUsado(m_docs[i])) ? QStringLiteral(" <i>(ya usado)</i>") : QString());
        if (m_docs.isEmpty())
            accion += QStringLiteral("No recolectaste documentos.");
        break;
    }
    case Fase::Precision:
        accion = QStringLiteral("<b>¡Detén el marcador en la zona verde!</b><br>Espacio o E. Mientras más centrado, mayor probabilidad.");
        break;
    case Fase::Resultado:
        accion = m_ultimoResultado;
        break;
    }
    if (info != m_htmlInfo) {
        m_txtInfo->setHtml(info);
        m_htmlInfo = info;
    }
    if (accion != m_htmlAccion) {
        m_txtAccion->setHtml(accion);
        m_htmlAccion = accion;
    }
}

EstadoJuego Nivel2Asamblea::estado() const {
    EstadoJuego e;
    e.nivel = 2;
    e.tiempoRestante = m_tiempo;
    e.tiempoTotal = m_tiempoTotal;
    e.energia = m_energia;
    e.progreso = contador();
    e.meta = APOYOS_NECESARIOS;
    e.posJugador = m_mulan->pos();

    const Mejor g = mejorGlobal();
    if (g.r) {
        e.hayObjetivo = true;
        e.posObjetivo = g.r->pos();
        e.nombreObjetivo = g.r->nombre();
        e.mejorArgumento = Documento::nombre(g.doc);
        e.probMejor = g.p;
    }
    if (Representante *s = repPorNumero(m_repSel)) {
        const Mejor ms = mejorPara(s);
        e.repSeleccionado = s->numero() - 1;
        e.nombreSeleccion = s->nombre();
        e.argSeleccion = ms.doc < 0 ? QString() : Documento::nombre(ms.doc);
        e.probSeleccion = qMax(0.0, ms.p);
        e.seleccionEsMejor = (g.r == s);
    }
    e.eligiendoArgumento = (m_fase == Fase::Argumento);

    return e;
}

void Nivel2Asamblea::ajustarVista(QGraphicsView *v) {
    if (!v)
        return;

    const QSize vp = v->viewport()->size();
    if (vp != m_vpPrevio) {
        v->resetTransform();
        v->fitInView(m_escena->sceneRect(), Qt::KeepAspectRatio);
        m_vpPrevio = vp;
    }
}

void Nivel2Asamblea::alTerminar(bool victoria) {
    m_agente->finPartida(victoria);
}

QString Nivel2Asamblea::resumen(bool victoria) const {
    Q_UNUSED(victoria);
    return QStringLiteral("<h3>%1</h3><ul>"
                          "<li>Apoyos: %2/%3</li>"
                          "<li>Discursos: %4 (exitosos: %5)</li>"
                          "<li>Tiempo Usado: %6 s</li>"
                          "<li>Energía Restante: %7%</li>"
                          "<li>Persuasión: %8 · Agilidad: %9</li>"
                          "</ul>%10")
        .arg(m_motivo)
        .arg(contador())
        .arg(APOYOS_NECESARIOS)
        .arg(m_intentos)
        .arg(m_exitos)
        .arg(int(m_tiempoTotal - m_tiempo))
        .arg(int(m_energia))
        .arg(m_atributos.persuasion, 0, 'f', 2)
        .arg(m_atributos.agilidad, 0, 'f', 2)
        .arg(m_agente->aprendizaje().resumen());
}
