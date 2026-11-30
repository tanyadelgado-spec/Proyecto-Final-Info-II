#include "fisica.h"
#include <cmath>//Calculo de funciones trigonometricas
#include <algorithm>

//SaltoParabolico
SaltoParabolico::SaltoParabolico(double g, double c) : m_g(g), m_c(c) {}

void SaltoParabolico::reiniciar() {
    m_vel = QPointF(0, 0); }

void SaltoParabolico::actualizar(double dt) {
    const double vy = m_vel.y();
    const double ay = m_g - m_c * vy * std::abs(vy);
    m_vel.setY(vy + ay * dt);
    m_pos += m_vel * dt;
}

//Oscilacion
Oscilacion::Oscilacion(double L, double g, double a0, double fase)
    : m_L(L > 1 ? L : 1), m_g(g), m_a0(a0), m_fase(fase) {
    reiniciar(); }

void Oscilacion::reiniciar() {
    const double w0 = std::sqrt(m_g / m_L);
    m_theta = m_a0 * std::cos(m_fase);
    m_omega = -m_a0 * w0 * std::sin(m_fase);
}
void Oscilacion::actualizar(double dt) {
    const int n = std::max(1, int(std::ceil(dt / 0.008)));
    const double h = dt / n;

    for (int i = 0; i < n; ++i) {
        m_omega += -(m_g / m_L) * std::sin(m_theta) * h;
        m_theta += m_omega * h;
    }
}

QPointF Oscilacion::posicion() const {
    return QPointF(m_L * std::sin(m_theta), m_L * (1.0 - std::cos(m_theta))); }

double Oscilacion::normalizada() const {
    const double d = std::sin(m_a0);
    return std::abs(d) < 1e-6 ? 0.0 : std::clamp(std::sin(m_theta) / d, -1.0, 1.0);
}

//Movimiento Amortiguado
MovimientoAmortiguado::MovimientoAmortiguado(const QPointF &eje, double k, double c, double b)
    : m_eje(eje), m_k(k), m_c(c), m_b(b) {}

void MovimientoAmortiguado::actualizar(double dt) {
    const int n = std::max(1, int(std::ceil(dt / 0.008)));
    const double h = dt / n;

    for (int i = 0; i < n; ++i) {
        const double a = -m_k * m_x - m_c * m_v - m_b * m_v * std::abs(m_v);
        m_v += a * h;
        m_x += m_v * h;
    }
}
bool MovimientoAmortiguado::enReposo() const {
    return std::abs(m_x) < 0.3 && std::abs(m_v) < 2.0; }

