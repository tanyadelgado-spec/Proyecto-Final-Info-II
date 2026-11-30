#ifndef MULAN_H
#define MULAN_H

#include <memory>
#include <QPixmap>
#include "entidad.h"
#include "fisica.h"

// Mulán, atributos
struct AtributosMulan {
    double agilidad = 1.0;    //0.7-1.3 velocidad de desplazamiento y altura de salto
    double persuasion = 1.0;  //0.7-1.3 probabilidad de convencer a representantes
};

class Mulan : public Entidad {
public:
    enum class Pose { Reposo = 0, Caminar1, Caminar2, Salto, Victoria, Derrota };

    Mulan(const AtributosMulan &atributos, int ancho, int alto);
    const AtributosMulan &atributos() const {
        return m_at; }
    double velocidadHorizontal() const {
        return 230.0 * m_at.agilidad; }
    double velocidadSalto() const {
        return 580.0 * (0.8 + 0.2 * m_at.agilidad); }

    /*void setDireccion(int d) {
        m_dir = d; }*/
    void setDireccion(int d) {
        m_dir = (d > 0) ? 1 : (d < 0 ? -1 : 0);}
    void solicitarSalto() {
        m_saltoPedido = true; }
    bool tomarSalto() {
        const bool s = m_saltoEjecutado;
        m_saltoEjecutado = false;
        return s; }

    void actualizar(double dt) override;
    QRectF rectColision() const override;
    void fijarPose(Pose p);
    void mostrarPose(Pose p);

    double energia() const {
        return m_energia; }
    void consumir(double v) {
        m_energia = qMax(0.0, m_energia - v); }
    void recuperar(double v) {
        m_energia = qMin(100.0, m_energia + v); }

    bool enSuelo() const {
        return m_enSuelo; }
    void setEnSuelo(bool s) {
        m_enSuelo = s; }
    void aterrizar(double yPlataforma);
    double velocidadY() const {
        return m_fisica->velocidad().y(); }
    void golpear(int direccion);
    void reaparecer(const QPointF &p);
    QPointF posicionSegura() const {
        return m_segura; }
    void setPosicionSegura(const QPointF &p) {
        m_segura = p; }
    int direccionMirada() const {
        return m_mirada; }

private:
    AtributosMulan m_at;
    std::unique_ptr<SaltoParabolico> m_fisica;
    QPixmap m_px[6][2];
    double m_energia = 100.0, m_empuje = 0.0, m_tAnim = 0.0;
    int m_dir = 0, m_mirada = 1;
    bool m_saltoPedido = false, m_enSuelo = false, m_poseFija = false,  m_saltoEjecutado = false;
    Pose m_pose = Pose::Reposo;
    QPointF m_segura;
};

#endif // MULAN_H
