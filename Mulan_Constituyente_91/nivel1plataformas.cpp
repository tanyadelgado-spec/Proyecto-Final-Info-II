#include "nivel1plataformas.h"
#include "manejocolision.h"
#include "imagen.h"
#include <QLineF>
#include <cmath>
#include <algorithm>

Nivel1Plataformas::Nivel1Plataformas(const AtributosMulan &at, bool autonomo, QObject *parent)
    : Nivel(parent), m_atributos(at) {

    m_tiempo = m_tiempoTotal = 60.0;//Tiempo de juego
    m_escena->setSceneRect(0, 0, 3200, 540);

    m_agente = new AgenteMushu(this);
    m_agente->setAutonomo(autonomo);
    connect(m_agente, &AgenteMushu::mensaje, this,
            [this](const QString &t) {
                emit mensaje(QStringLiteral("Mushu"), t);
            }
            );

    m_pista = m_escena->addSimpleText(QString());
    m_pista->setBrush(QColor(255, 242, 192));
    m_pista->setZValue(100);
    m_pista->hide();
    construirEscenario();
}

//Sprites del nivel 1
void Nivel1Plataformas::construirEscenario() {
    m_escena->setBackgroundBrush(QBrush(cargarImagen(QStringLiteral(":/Backgrounds/fondo_nivel1.png"), 960, 540)));
    crearEfecto(cargarPixmap(QStringLiteral(":/Effects/efecto_recoger.png"), 56, 56));

    struct R { double x, y, w, h; };
    for (const R &r : {R{0, 500, 900, 40}, R{1200, 500, 900, 40}, R{2400, 500, 1040, 40}})//suelo
        m_plataformas.append(new Plataforma(Plataforma::Tipo::Suelo, r.x, r.y, r.w, r.h));
    for (const R &r : {R{300, 420, 140, 22}, R{520, 340, 140, 22}, R{740, 260, 140, 22}, R{1250, 410, 140, 22},
                       R{1480, 330, 140, 22}, R{1700, 410, 140, 22}, R{2400, 410, 140, 22}, R{2640, 330, 140, 22},
                       R{2870, 250, 140, 22}})// plataformas flotantes
        m_plataformas.append(new Plataforma(Plataforma::Tipo::Flotante, r.x, r.y, r.w, r.h));
    for (const R &r : {R{1010, 470, 100, 20}, R{2200, 470, 100, 20}})// plataformas móviles
        m_plataformas.append(new Plataforma(Plataforma::Tipo::Movil, r.x, r.y, r.w, r.h));

    for (Plataforma *p : m_plataformas) agregar(p);

    for (double x : {620.0, 1400.0, 2300.0, 2760.0}) {// obstáculos
        auto *o = new Obstaculo(x, 452, 48, 48);
        m_obstaculos.append(o); agregar(o);
    }
    const QPointF pos[Documento::TOTAL] = {{330, 380}, {770, 220}, {1520, 290}, {2680, 290}, {2910, 210}};
    for (int i = 0; i < Documento::TOTAL; ++i) {// documentos
        auto *d = new Documento(i, pos[i].x(), pos[i].y());
        m_documentos.append(d); agregar(d);
    }

    m_mulan = new Mulan(m_atributos, 48, 70);//Mulan
    m_mulan->colocar(60, 430);
    m_mulan->setPosicionSegura(QPointF(60, 430));
    m_escena->addItem(m_mulan);
    m_agente->crearSprite(m_escena, QPointF(20, 380), 48, 48); //Mushu
}

QString Nivel1Plataformas::controles() const {
    return QStringLiteral("Flechas / A-D: Mover   |   Espacio: Saltar   |   E: Recoger Documento   |   H: Pedir Ayuda a Mushu   |   P: Pausa");
}
QString Nivel1Plataformas::textoContador() const {
    return QStringLiteral("Documentos: %1/%2").arg(contador()).arg(meta()); }

void Nivel1Plataformas::iniciar() {
    emit mensaje(QStringLiteral("Mushu"),
                 QStringLiteral("¡Mulán! Encuentra los documentos con propuestas para Constitución antes de que se acabe el tiempo. Pulsa H si necesitas mi ayuda."));
}

//Entrada por teclado
void Nivel1Plataformas::teclaPresionada(QKeyEvent *e) {
    if (m_resultado)
        return;

    switch (e->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        m_izq = true;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        m_der = true;
        break;
    case Qt::Key_Space:
        m_salto = true;
        break;
    case Qt::Key_E:
        m_interactuar = true;
        break;
    case Qt::Key_H:
        m_agente->solicitarAyuda(estado());
        break;
    default: break;
    }
}
void Nivel1Plataformas::teclaSoltada(QKeyEvent *e) {

    switch (e->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        m_izq = false;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        m_der = false;
        break;
    case Qt::Key_Space:
        m_salto = false;
        break;
    default: break;
    }
}

//Bucle act
void Nivel1Plataformas::actualizar(double dt) {
    if (m_terminado)
        return;
    dt = std::min(dt, 0.05);


    if (enFinalizacion(dt)) {
        actualizarEfecto(dt);
        return; }   //pose de victoria/derrota

    m_tiempo -= dt;
    if (m_tiempo <= 0) {
        m_tiempo = 0;
        m_motivo = QStringLiteral("Se agotó el tiempo.");
        finalizar(false); return; }

    for (Entidad *e : m_entidades)
        e->actualizar(dt);
    if (m_apoyo)
        m_mulan->moveBy(m_apoyo->deltaFrame().x(), m_apoyo->deltaFrame().y());

    m_mulan->setDireccion((m_der ? 1 : 0) - (m_izq ? 1 : 0));
    if (m_salto)
        m_mulan->solicitarSalto();
    const QRectF previo = m_mulan->rectColision();
    m_mulan->actualizar(dt);
    if (m_mulan->tomarSalto())
        emit saltoRealizado();

    const double maxX = m_escena->sceneRect().width() - m_mulan->boundingRect().width();//límites del escenario
    if (m_mulan->x() < 0)
        m_mulan->setX(0);
    if (m_mulan->x() > maxX)
        m_mulan->setX(maxX);

    resolverPlataformas(previo);
    resolverObstaculos();
    resolverCaida();

    if (m_interactuar) {
        recogerDocumento();
        m_interactuar = false;
    }

    if (documentoCercano()) {
        m_pista->setText(QStringLiteral("Pulsa E para recoger"));
        m_pista->setPos(m_mulan->x() - 30, m_mulan->y() - 24);
        m_pista->show();
    } else
        m_pista->hide();

    m_agente->volar(m_mulan->pos() + QPointF(-45, -55), dt);
    actualizarEfecto(dt);
    m_agente->actualizar(dt, [this]() {
        return estado();
    }
                         );

    if (m_docs.size() >= meta()) {
        m_motivo = QStringLiteral("¡Reuniste todos los documentos!");
        finalizar(true);
    }
    else if (m_mulan->energia() <= 0) {
        m_motivo = QStringLiteral("Mulán se quedó sin energía.");
        finalizar(false); }
}

void Nivel1Plataformas::alFinalizar(bool victoria) {
    m_pista->hide();
    m_mulan->fijarPose(victoria ? Mulan::Pose::Victoria : Mulan::Pose::Derrota);
}

void Nivel1Plataformas::resolverPlataformas(const QRectF &previo) {
    const QRectF ahora = m_mulan->rectColision();
    Plataforma *mejor = nullptr;

    for (Plataforma *p : m_plataformas) {
        if (ManejoColision::aterrizaSobre(previo, ahora, p->rectColision(), m_mulan->velocidadY())) {
            if (!mejor || p->rectColision().top() < mejor->rectColision().top())
                mejor = p;
        }
    }
    if (mejor) {
        m_mulan->aterrizar(mejor->rectColision().top());
        m_apoyo = mejor;
        if (!mejor->movil())
            m_mulan->setPosicionSegura(m_mulan->pos());
    } else {
        m_mulan->setEnSuelo(false);
        m_apoyo = nullptr;
    }
}

void Nivel1Plataformas::resolverObstaculos() {
    const QRectF r = m_mulan->rectColision();
    for (Obstaculo *o : m_obstaculos) {
        if (!o->puedeAfectar())
            continue;
        if (ManejoColision::intersecta(r, o->rectColision())) {
            const int dir = r.center().x() < o->rectColision().center().x() ? -1 : 1;
            m_mulan->consumir(o->afectacion());
            m_mulan->golpear(dir);
            o->golpeado(-dir);
            ++m_golpes;
            emit mensaje(QStringLiteral("Juego"), QStringLiteral("¡Chocaste con un muro de burocracia! -%1 de energía.").arg(int(o->afectacion())));
            break;
        }
    }
}

void Nivel1Plataformas::resolverCaida() {
    if (m_mulan->y() > m_escena->sceneRect().height() + 100) {
        m_mulan->consumir(30.0);
        m_mulan->reaparecer(m_mulan->posicionSegura());
        m_apoyo = nullptr;
        ++m_caidas;
        emit mensaje(QStringLiteral("Juego"), QStringLiteral("Mulán cayó al vacío: -30 de energía."));
    }
}

Documento *Nivel1Plataformas::documentoCercano() const {
    Documento *mejor = nullptr; double mejorD = 1e9;
    const QRectF zona = m_mulan->rectColision().adjusted(-30, -30, 30, 30);

    for (Documento *d : m_documentos) {
        if (d->recogido())
            continue;
        if (zona.intersects(d->sceneBoundingRect())) {
            const double dist = QLineF(zona.center(), d->sceneBoundingRect().center()).length();
            if (dist < mejorD) {
                mejorD = dist;
                mejor = d;
            }
        }
    }
    return mejor;
}

void Nivel1Plataformas::recogerDocumento() {
    Documento *d = documentoCercano();
    if (!d)
        return;
    const int idx = d->indice();
    const QPointF centro = d->sceneBoundingRect().center();
    d->recoger();
    m_docs.append(idx);
    m_mulan->recuperar(5.0);
    mostrarEfecto(centro, 0.6);
    emit mensaje(QStringLiteral("Juego"), QStringLiteral("Documento recogido: «%1» (%2/%3). +5 de energía.").arg(Documento::nombre(idx)).arg(m_docs.size()).arg(meta()));
}

bool Nivel1Plataformas::hayApoyoEn(double x, double yPies) const {
    for (Plataforma *p : m_plataformas) {
        const QRectF r = p->rectColision();
        if (x >= r.left() && x <= r.right() && r.top() >= yPies - 12 && r.top() <= yPies + 30)
            return true;
    }
    return false;
}

EstadoJuego Nivel1Plataformas::estado() const {
    EstadoJuego e;
    e.nivel = 1;
    e.tiempoRestante = m_tiempo;
    e.tiempoTotal = m_tiempoTotal;
    e.energia = m_mulan->energia();
    e.progreso = m_docs.size();
    e.meta = meta();
    e.posJugador = m_mulan->pos();
    e.jugadorEnSuelo = m_mulan->enSuelo();

    const QRectF rc = m_mulan->rectColision();
    const QPointF centro = rc.center();
    double mejor = 1e12;//documento más cercano sin recoger
    for (Documento *d : m_documentos) {
        if (d->recogido())
            continue;
        const double dist = QLineF(centro, d->sceneBoundingRect().center()).length();
        if (dist < mejor) {
            mejor = dist;
            e.hayObjetivo = true;
            e.posObjetivo = d->pos();
            e.nombreObjetivo = Documento::nombre(d->indice());
        }
    }
    const int dir = m_mulan->direccionMirada();//obstáculos/vacíos por delante
    for (Obstaculo *o : m_obstaculos) {
        const QRectF r = o->rectColision();
        const double dx = (r.center().x() - centro.x()) * dir;
        if (dx > 0 && dx < 320 && std::abs(r.center().y() - centro.y()) < 90 && (e.distObstaculo < 0 || dx < e.distObstaculo)) {
            e.distObstaculo = dx;
            e.posObstaculo = o->pos();
        }
    }
    if (m_mulan->enSuelo()) {
        for (double d = 40; d <= 300; d += 20) {
            if (!hayApoyoEn(centro.x() + dir * d, rc.bottom())) {
                e.distVacio = d;
                e.posVacio = QPointF(centro.x() + dir * d, rc.bottom());
                break;
            }
        }
    }
    return e;
}

void Nivel1Plataformas::ajustarVista(QGraphicsView *v) {
    if (!v)
        return;
    const QSize vp = v->viewport()->size();
    if (vp != m_vpPrevio) {   //Reescala si cambia el tamaño de la vista
        v->resetTransform();
        const double s = double(vp.height()) / m_escena->sceneRect().height();
        v->scale(s, s);
        m_vpPrevio = vp;
    }
    v->centerOn(m_mulan);
}

void Nivel1Plataformas::alTerminar(bool victoria) {
    m_agente->finPartida(victoria);
}

QString Nivel1Plataformas::resumen(bool victoria) const {
    Q_UNUSED(victoria);
    return QStringLiteral("<h3>%1</h3><ul>"
                          "<li>Documentos: %2/%3</li>"
                          "<li>Tiempo de Juego: %4 s</li>"
                          "<li>Energía Restante: %5%</li>"
                          "<li>Caídas al Vacío: %6 · Choques con obstáculos: %7</li>"
                          "<li>Agilidad: %8 · Persuasión: %9</li>"
                          "</ul>%10")
        .arg(m_motivo)
        .arg(m_docs.size())
        .arg(meta())
        .arg(int(m_tiempoTotal - m_tiempo))
        .arg(int(m_mulan->energia()))
        .arg(m_caidas).arg(m_golpes)
        .arg(m_atributos.agilidad, 0, 'f', 2)
        .arg(m_atributos.persuasion, 0, 'f', 2)
        .arg(m_agente->aprendizaje().resumen());
}
