#ifndef AGENTEMUSHU_H
#define AGENTEMUSHU_H

#include <functional>
#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QVector>
#include <QString>
#include <QPointF>
#include "estadojuego.h"

// Agente autónomo Mushu. PercepcionMushu, RazonamientoMushu, AccionMushu y AprendizajeMushu

enum class TipoAccion {
    IrADocumento = 0, EvitarObstaculo, AdvertirVacio, DescansarEnergia, ApurarTiempo, Animar,
    RecomendarRepresentante, RecomendarArgumento, AdvertirTiempoAsamblea, Total
};
QString nombreAccion(TipoAccion a);

//Percepción
struct Percepcion {
    EstadoJuego estado;
    double urgenciaTiempo = 0;
    double fatiga = 0;
    double progresoRel = 0;
    bool objetivoLejano = false;
    bool peligroObstaculo = false;
    bool peligroVacio = false;
};

class PercepcionMushu {
public:
    Percepcion percibir(const EstadoJuego &e) const;
};

//Aprendizaje
class AprendizajeMushu {
public:
    AprendizajeMushu();
    double peso(TipoAccion a) const;
    void registrarAccion(TipoAccion a, const EstadoJuego &e);
    void evaluar(const EstadoJuego &e);
    void registrarPartida(bool victoria);
    void reiniciar();
    void cargar();
    void guardar() const;
    QString resumen() const;

private:
    struct Estad {
        int usos = 0;
        int exitos = 0;
    };
    struct Pendiente {
        bool activo = false;
        TipoAccion accion = TipoAccion::Animar;
        int progresoBase = 0;
        double t0 = 0;
        double energiaBase = 0;
    };

    QVector<Estad> m_est;
    Pendiente m_pend;
    int m_partidas = 0, m_victorias = 0;
    static constexpr double VENTANA = 12.0; //seg para juzgar una recomendación
};

//Razonamiento
struct Decision {
    TipoAccion accion = TipoAccion::Animar;
    double utilidad = 0;
};

class RazonamientoMushu {
public:
    Decision decidir(const Percepcion &p, const AprendizajeMushu &ap) const;
    bool esUrgente(const Decision &d) const;
};

//Acción
class AccionMushu {
public:
    QString ejecutar(const Decision &d, const Percepcion &p);
    void avanzar(double dt) {
        if (m_restante > 0)
            m_restante -= dt; }
    bool tieneDestino() const {
        return m_restante > 0; }
    QPointF destino() const {
        return m_destino; }

private:
    QPointF m_destino;
    double m_restante = 0;
};

//gente
class AgenteMushu : public QObject {
    Q_OBJECT
public:
    explicit AgenteMushu(QObject *parent = nullptr);
    ~AgenteMushu() override;

    void solicitarAyuda(const EstadoJuego &e);                        //tecla 'H'
    void actualizar(double dt, const std::function<EstadoJuego()> &obtenerEstado);
    void setAutonomo(bool a) {
        m_autonomo = a; }
    bool tieneDestino() const {
        return m_accion.tieneDestino(); }
    QPointF destino() const {
        return m_accion.destino(); }
    void finPartida(bool victoria);

    void crearSprite(QGraphicsScene *escena, const QPointF &pos, int ancho, int alto);
    void volar(const QPointF &reposo, double dt);
    QGraphicsPixmapItem *sprite() const {
        return m_sprite; }
    AprendizajeMushu &aprendizaje() {
        return m_aprendizaje; }

signals:
    void mensaje(const QString &texto);

private:
    bool intervenir(const EstadoJuego &e, bool soloSiUrgente);
    PercepcionMushu m_percepcion;
    RazonamientoMushu m_razonamiento;
    AccionMushu m_accion;
    AprendizajeMushu m_aprendizaje;
    double m_enfriamiento = 0, m_enfriamientoAuto = 6.0, m_acum = 0;
    bool m_autonomo = true;
    QGraphicsPixmapItem *m_sprite = nullptr;
};

#endif // AGENTEMUSHU_H
