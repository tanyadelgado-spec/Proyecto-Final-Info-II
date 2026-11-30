#ifndef FISICA_H
#define FISICA_H

#include <QPointF>//Representar puntos/vectores bidimensionales en coordenadas 'double'
#include <QString>

//Interfaz comun para todos los modelos de movimiento
class Fisica {
public:
    virtual ~Fisica() = default;
    virtual void actualizar(double dt) = 0;     // avanza la simulación dt segundos
    virtual void reiniciar() = 0;
    virtual QPointF posicion() const = 0;
    virtual QString nombre() const = 0;
    virtual QString ecuacion() const = 0;
};


//Movimiento parabólico de un objeto sometido a la gravedad
class SaltoParabolico : public Fisica {
public:
    explicit SaltoParabolico(double gravedad = 1500.0, double arrastre = 0.00022);
    void actualizar(double dt) override;
    void reiniciar() override;
    QPointF posicion() const override {
        return m_pos; }
    QString nombre() const override {
        return QStringLiteral("Salto parabólico"); }
    QString ecuacion() const override {
        return QStringLiteral("a_y = g - c·v_y·|v_y| ;  y += v_y·dt"); }
    void setPosicion(const QPointF &p) { m_pos = p; }
    QPointF velocidad() const { return m_vel; }
    void setVelocidad(const QPointF &v) { m_vel = v; }
    double gravedad() const { return m_g; }
    double arrastre() const { return m_c; }
    void setGravedad(double g) { m_g = g; }
    void setArrastre(double c) { m_c = c; }

private:
    double m_g, m_c;
    QPointF m_pos, m_vel;
};

//Oscilacion angular de objetos colgantes
class Oscilacion : public Fisica {
public:
    Oscilacion(double longitud = 170.0, double gravedad = 800.0, double amplitudAngular = 0.5, double fase = 0.0);
    void actualizar(double dt) override;
    void reiniciar() override;
    QPointF posicion() const override;//(L·sin θ, L·(1-cos θ))
    QString nombre() const override {
        return QStringLiteral("Oscilación (péndulo no lineal)"); }
    QString ecuacion() const override {
        return QStringLiteral("θ'' = -(g/L)·sin θ"); }
    double normalizada() const;//sin θ / sin θ0 en [-1, 1]
    double theta() const { return m_theta; }

private:
    double m_L, m_g, m_a0, m_fase, m_theta = 0, m_omega = 0;
};


// Movimiento con aceleracion externa y amortiguamiento lineal
class MovimientoAmortiguado : public Fisica {
public:
    explicit MovimientoAmortiguado(const QPointF &eje = QPointF(1, 0), double k = 40.0, double c = 3.0, double b = 0.002);
    void actualizar(double dt) override;
    void reiniciar() override {
        m_x = 0; m_v = 0; }
    QPointF posicion() const override {
        return m_eje * m_x; }
    QString nombre() const override {
        return QStringLiteral("Movimiento amortiguado"); }
    QString ecuacion() const override {
        return QStringLiteral("x'' = -k·x - c·x' - b·x'·|x'|"); }
    void impulsar(double v) { m_v += v; }
    bool enReposo() const;

private:
    QPointF m_eje;
    double m_k, m_c, m_b, m_x = 0, m_v = 0;
};

#endif // FISICA_H
