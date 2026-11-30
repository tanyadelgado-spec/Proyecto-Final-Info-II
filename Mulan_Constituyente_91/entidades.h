#ifndef ENTIDADES_H
#define ENTIDADES_H

#include <memory>
#include <QSet>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include "entidad.h"
#include "fisica.h"

//Plataformas: suelo, flotante o móvil
class Plataforma : public Entidad {
public:
    enum class Tipo { Suelo, Flotante, Movil };
    Plataforma(Tipo tipo, double x, double y, double ancho, double alto);
    bool movil() const {
        return m_tipo == Tipo::Movil; }
    QPointF deltaFrame() const {
        return m_delta; }
    void actualizar(double dt) override;

private:
    Tipo m_tipo;
    std::unique_ptr<Oscilacion> m_osc;
    QPointF m_delta;
};

//Obstáculo: al ser golpeado retrocede con movimiento amortiguado
class Obstaculo : public Entidad {
public:
    Obstaculo(double x, double y, double ancho, double alto);
    bool puedeAfectar() const {//'puedeDanar'
        return m_enfriamiento <= 0; }
    double afectacion() const {//'dano'
        return 20.0; }
    void golpeado(int direccion);
    void actualizar(double dt) override;
    QRectF rectColision() const override {
        return sceneBoundingRect().adjusted(5, 5, -5, 0); }

private:
    std::unique_ptr<MovimientoAmortiguado> m_mov;
    double m_enfriamiento = 0;
};

//Documento recolectable (0-4)
class Documento : public Entidad {
public:
    static constexpr int TOTAL = 5;
    Documento(int indice, double x, double y);
    static QString nombre(int indice);
    static QString intereses(int indice);
    int indice() const {
        return m_indice; }
    bool recogido() const {
        return m_recogido; }
    void recoger() {
        m_recogido = true;
        hide(); }
    void actualizar(double dt) override;

private:
    int m_indice;
    bool m_recogido = false;
    std::unique_ptr<Oscilacion> m_osc;
};

enum class Postura { Indeciso, Apoya, Rechaza };

// Representante de la Asamblea (1-6): perfil propio (resistencia y afinidad por documento).
class Representante : public Entidad {
public:
    static constexpr int INTENTOS_MAX = 2;
    Representante(int numero, double x, double y);
    int numero() const {
        return m_numero; }
    QString nombre() const;
    double resistencia() const {
        return m_resistencia; }
    double afinidad(int documento) const;
    QString pista() const;
    int intentos() const {
        return m_intentos; }

    bool puedeIntentar() const {
        return m_postura == Postura::Indeciso && m_intentos < INTENTOS_MAX; }

    bool yaUsado(int documento) const {
        return documento >= 0 &&
               documento < Documento::TOTAL &&
               m_usados[documento];
    }

    Postura postura() const {
        return m_postura; }
    double probabilidad(int documento, double persuasion, double precision) const;
    void registrarIntento(int documento, bool exito);
    void reaccionar(bool positiva);
    void setSeleccionado(bool s) {
        m_marco->setVisible(s); }
    void actualizar(double dt) override;

private:
    int m_numero;
    double m_resistencia = 0.5;
    double m_afin[Documento::TOTAL] = {0.45, 0.45, 0.45, 0.45, 0.45};
    int m_intentos = 0;
    Postura m_postura = Postura::Indeciso;
    bool m_usados[Documento::TOTAL] = {};
    std::unique_ptr<MovimientoAmortiguado> m_mov;
    QGraphicsRectItem *m_marco = nullptr;
    QGraphicsSimpleTextItem *m_etiqueta = nullptr;
    QString m_textoPrevio;
};

#endif // ENTIDADES_H
