#ifndef NIVEL_H
#define NIVEL_H


// Nivel. Administrae la escena, las entidades, el efecto visual y el cierre
#include <QObject>
#include <QVector>
#include <QStringList>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QKeyEvent>
#include "entidad.h"

class Nivel : public QObject {
    Q_OBJECT
public:
    explicit Nivel(QObject *parent = nullptr);
    ~Nivel() override;

    QGraphicsScene *escena() const {
        return m_escena; }
    double tiempoRestante() const {
        return m_tiempo; }
    bool haTerminado() const {
        return m_terminado; }
    double progreso() const {
        const int m = meta();
        return m > 0 ? 100.0 * contador() / m : 0.0; }

    virtual int numero() const = 0;
    virtual QString titulo() const = 0;
    virtual QString controles() const = 0;
    virtual QString textoContador() const = 0;
    virtual double energia() const = 0;
    virtual int contador() const = 0;
    virtual int meta() const = 0;
    virtual QVector<int> documentosRecolectados() const {
        return QVector<int>(); }
    virtual void iniciar() = 0;
    virtual void actualizar(double dt) = 0;
    virtual void teclaPresionada(QKeyEvent *e) = 0;
    virtual void teclaSoltada(QKeyEvent *e) = 0;
    virtual void ajustarVista(QGraphicsView *vista) = 0;

signals:
    void mensaje(const QString &origen, const QString &texto);
    void terminado(bool victoria, const QString &resumenHtml);
    void saltoRealizado();
    void finalizando(bool victoria);

protected:
    QGraphicsScene *m_escena;
    QVector<Entidad *> m_entidades;
    QGraphicsPixmapItem *m_efecto = nullptr;

    double m_tEfecto = 0;
    double m_tiempo = 100, m_tiempoTotal = 100, m_espera = 0;
    int m_resultado = 0;
    bool m_terminado = false;
    QSize m_vpPrevio;

    virtual QString resumen(bool victoria) const = 0;
    virtual void alTerminar(bool victoria) {
        Q_UNUSED(victoria); }
    virtual void alFinalizar(bool victoria) {
        Q_UNUSED(victoria); }

    void agregar(Entidad *e);
    void crearEfecto(const QPixmap &pixmap);
    void mostrarEfecto(const QPointF &centro, double duracion);
    void actualizarEfecto(double dt);
    void finalizar(bool victoria);
    bool enFinalizacion(double dt);
    void terminar(bool victoria);
};
#endif // NIVEL_H
