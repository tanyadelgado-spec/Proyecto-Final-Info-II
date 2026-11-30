#ifndef ENTIDAD_H
#define ENTIDAD_H

//Clase base de los objetos de un nivel
#include <QGraphicsPixmapItem>

class Entidad : public QGraphicsPixmapItem {
public:
    explicit Entidad(QGraphicsItem *parent = nullptr) : QGraphicsPixmapItem(parent) {}
    ~Entidad() override = default;
    virtual void actualizar(double dt) { Q_UNUSED(dt); }
    virtual QRectF rectColision() const { return sceneBoundingRect(); }
    QPointF posBase() const { return m_posBase; }
    void colocar(double x, double y) { m_posBase = QPointF(x, y); setPos(m_posBase); }
protected:
    QPointF m_posBase;
};


#endif // ENTIDAD_H
