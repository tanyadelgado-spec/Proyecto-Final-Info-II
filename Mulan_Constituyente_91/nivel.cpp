#include "nivel.h"

Nivel::Nivel(QObject *parent) : QObject(parent) {
    m_escena = new QGraphicsScene(this);
}

Nivel::~Nivel()  = default;

void Nivel::agregar(Entidad *e) {
    if (!e)
        return;

    m_escena->addItem(e);
    m_entidades.append(e);
}

void Nivel::crearEfecto(const QPixmap &pixmap) {
    m_efecto = m_escena->addPixmap(pixmap);
    m_efecto->setZValue(20);
    m_efecto->hide();
}

void Nivel::mostrarEfecto(const QPointF &centro, double dur) {
    if (!m_efecto)
        return;
    m_efecto->setPos(centro - QPointF(m_efecto->pixmap().width() / 3.0, m_efecto->pixmap().height() / 3.0));
    m_efecto->show();
    m_tEfecto = dur;
}

void Nivel::actualizarEfecto(double dt) {
    if (m_efecto && m_efecto->isVisible()) {
        m_tEfecto -= dt;
        if (m_tEfecto <= 0)
            m_efecto->hide();
    }
}

void Nivel::finalizar(bool victoria) {
    if (m_resultado != 0)
        return;

    m_resultado = victoria ? 1 : 2;
    m_espera = 2; //Tiempo pose de victoria/derrota
    alFinalizar(victoria);
    emit finalizando(victoria);
}

bool Nivel::enFinalizacion(double dt) {
    if (m_resultado == 0)
        return false;

    m_espera -= dt;
    if (m_espera <= 0)
        terminar(m_resultado == 1);

    return true;
}

void Nivel::terminar(bool victoria) {
    if (m_terminado)
        return;

    m_terminado = true;
    alTerminar(victoria);
    emit terminado(victoria, resumen(victoria));
}
