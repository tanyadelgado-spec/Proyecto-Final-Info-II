#include "entidades.h"
#include "imagen.h"
#include <QPen>
#include <QBrush>
#include <algorithm>

//Plataforma
Plataforma::Plataforma(Tipo tipo, double x, double y, double ancho, double alto) : m_tipo(tipo) {
    static const char *const SPRITES[3] = {":/Objects/suelo.png", ":/Objects/plataforma.png", ":/Objects/plataforma_movil.png"};
    setPixmap(cargarPixmap(QString::fromLatin1(SPRITES[int(tipo)]), int(ancho), int(alto)));
    setZValue(1);
    colocar(x, y);
    if (tipo == Tipo::Movil)
        m_osc = std::make_unique<Oscilacion>(170.0, 800.0, 0.5, (int(x) % 628) / 100.0);
}
void Plataforma::actualizar(double dt) {
    m_delta = QPointF(0, 0);
    if (!m_osc) return;
    const QPointF anterior = pos();
    m_osc->actualizar(dt);
    setPos(m_posBase + m_osc -> posicion());
    m_delta = pos() - anterior;
}

//Obstaculo
Obstaculo::Obstaculo(double x, double y, double ancho, double alto)
    : m_mov(std::make_unique<MovimientoAmortiguado>(QPointF(1, 0), 40.0, 3.0, 0.002)) {

    setPixmap(cargarPixmap(QStringLiteral(":/Objects/obstaculo.png"), int(ancho), int(alto)));
    setZValue(2);
    colocar(x, y);
}
void Obstaculo::golpeado(int dir) {
    m_mov->impulsar(dir * 350.0); m_enfriamiento = 1.0; }

void Obstaculo::actualizar(double dt) {
    if (m_enfriamiento > 0)
        m_enfriamiento -= dt;
    m_mov->actualizar(dt);
    setPos(m_posBase + m_mov->posicion());
}

//Documento
QString Documento::nombre(int i) {
    static const char *const N[TOTAL] = {"Ampliar los derechos básicos (vida, igualdad, libre desarrollo de la personalidad, salud, etc.) y crear mecanismo Acción de Tutela.",
                                         "Superar el centralismo, mayor independencia política, administrativa y fiscal a los departamentos, distritos y municipios.",
                                         "Reconoce y protege a Colombia como una nación pluriétnica y multicultural, garantizando derechos especiales.",
                                         "Establecer el derecho de todas las personas a gozar de un ambiente sano; proteger la biodiversidad y desarrollo sostenible.",
                                         "Transformar sistema político de una democracia representativa a una participativa; la paz como un derecho y un deber."};

    return (i >= 0 && i < TOTAL) ? QString::fromUtf8(N[i]) : QStringLiteral("Documento");
}

QString Documento::intereses(int i) {
    static const char *const N[TOTAL] = {"Derechos fundamentales y tutelas",
                                         "Descentralización y autonomía regional.",
                                         "Diversidad étnica y cultural.",
                                         "Protección del medio ambiente.",
                                         "Participación ciudadana y paz."};

    return (i >= 0 && i < TOTAL) ? QString::fromUtf8(N[i]) : QStringLiteral("Documento");
}


Documento::Documento(int indice, double x, double y)
    : m_indice(indice), m_osc(std::make_unique<Oscilacion>(12.0, 60.0, 1.0, (indice * 1.4))) {
    setPixmap(cargarPixmap(QStringLiteral(":/Objects/doc_%1.png").arg(indice + 1), 32, 40));
    setZValue(3);
    colocar(x, y);
}
void Documento::actualizar(double dt) {
    if (m_recogido) return;
    m_osc->actualizar(dt);
    setPos(m_posBase + QPointF(0, m_osc->posicion().x() * 0.5));   //flotar vertical
}

//Representante
namespace {
struct PerfilRep {
    const char *nombre; double resistencia; double afin[Documento::TOTAL]; };

const PerfilRep PERFILES[6] = {
    {"Delegada Esperanza (Alianza Democrática M-19)", 0.30, {0.90, 0.40, 0.50, 0.30, 0.80}},
    {"Delegado Juan (Partido Liberal)", 0.40, {0.60, 0.80, 0.30, 0.50, 0.70}},
    {"Delegado Aurelio (Partido Conservador)", 0.70, {0.40, 0.70, 0.20, 0.40, 0.50}},
    {"Delegado Yarumo (Movimiento Indígena AICO)", 0.35, {0.60, 0.50, 0.95, 0.90, 0.60}},
    {"Delegado Camilo (Unión Patriótica)", 0.50, {0.80, 0.30, 0.70, 0.60, 0.90}},
    {"Delegada Inés (Independientes)", 0.45, {0.50, 0.60, 0.60, 0.80, 0.40}},
    };
}

Representante::Representante(int numero, double x, double y)
    : m_numero(numero), m_mov(std::make_unique<MovimientoAmortiguado>(QPointF(0, 1), 60.0, 3.5, 0.002)) {

    const PerfilRep &p = PERFILES[std::clamp(numero, 1, 6) - 1];
    m_resistencia = p.resistencia;

    for (int i = 0; i < Documento::TOTAL; ++i)
        m_afin[i] = p.afin[i];

    setPixmap(cargarPixmap(QStringLiteral(":/Characters/rep_%1.png").arg(numero), 90, 110));
    setZValue(3);
    colocar(x, y);

    m_marco = new QGraphicsRectItem(-4, -4, 98, 118, this);
    m_marco->setPen(QPen(QColor(255, 215, 70), 4));
    m_marco->setBrush(Qt::NoBrush);
    m_marco->hide();

    m_etiqueta = new QGraphicsSimpleTextItem(this);
    m_etiqueta->setBrush(QColor(255, 242, 192));
    m_etiqueta->setPos(0, 112);
}

QString Representante::nombre() const {
    return QString::fromUtf8(PERFILES[std::clamp(m_numero, 1, 6) - 1].nombre); }

double Representante::afinidad(int d) const {
    return (d >= 0 && d < Documento::TOTAL) ? m_afin[d] : 0.45; }

QString Representante::pista() const {
    int idx[Documento::TOTAL] = {0, 1, 2, 3, 4};
    std::sort(idx, idx + Documento::TOTAL, [this](int a, int b) {
        return m_afin[a] > m_afin[b]; });

    return Documento::intereses(idx[0]) + QStringLiteral(" y ") + Documento::intereses(idx[1]);
}

double Representante::probabilidad(int d, double persuasion, double precision) const {
    const double p = 0.15 + 0.75 * afinidad(d) * persuasion - 0.25 * m_resistencia + 0.25 * precision - 0.08 * m_intentos;

    return std::clamp(p, 0.05, 0.95);
}

void Representante::registrarIntento(int d, bool exito) {
    if (d >= 0 && d < Documento::TOTAL)
        m_usados[d] = true;

    ++m_intentos;
    if (exito)
        m_postura = Postura::Apoya;
    else if
        (m_intentos >= INTENTOS_MAX) m_postura = Postura::Rechaza;
}

void Representante::reaccionar(bool positiva) {
    if (positiva){
        m_mov.reset(new MovimientoAmortiguado(QPointF(0, 1), 60.0, 3.5, 0.002));
        m_mov->impulsar(-260.0); }   //rebote
    else{
        m_mov.reset(new MovimientoAmortiguado(QPointF(1, 0), 120.0, 4.0, 0.002));
        m_mov->impulsar(320.0); }   //sacudida
}

void Representante::actualizar(double dt) {
    m_mov->actualizar(dt);
    setPos(m_posBase + m_mov->posicion());
    QString t;
    switch (m_postura) {
    case Postura::Apoya:
        t = QStringLiteral("Apoya iniciativa");
        break;
    case Postura::Rechaza:
        t = QStringLiteral("Rechaza iniciativa");
        break;
    default: t = QStringLiteral("Intentos: %1/%2").arg(m_intentos).arg(INTENTOS_MAX);
    }

    if (t != m_textoPrevio) {
        m_etiqueta->setText(t);
        m_textoPrevio = t;
    }
}
