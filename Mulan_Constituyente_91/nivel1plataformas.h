#ifndef NIVEL1PLATAFORMAS_H
#define NIVEL1PLATAFORMAS_H


// Nivel 1: plataformas lateral y recolección de documentos (60s).
#include <QGraphicsSimpleTextItem>
#include "nivel.h"
#include "mulan.h"
#include "agentemushu.h"
#include "entidades.h"

class Nivel1Plataformas : public Nivel {
    Q_OBJECT
public:
    Nivel1Plataformas(const AtributosMulan &atributos, bool mushuAutonomo, QObject *parent = nullptr);
    int numero() const override {
        return 1; }
    QString titulo() const override {
        return QStringLiteral("Nivel 1: Recolección de Documentos"); }
    QString controles() const override;
    QString textoContador() const override;
    double energia() const override {
        return m_mulan->energia(); }
    int contador() const override {
        return m_docs.size(); }
    int meta() const override {
        return qMax(1, int(m_documentos.size())); }
    QVector<int> documentosRecolectados() const override {
        return m_docs; }

    void iniciar() override;
    void actualizar(double dt) override;
    void teclaPresionada(QKeyEvent *e) override;
    void teclaSoltada(QKeyEvent *e) override;
    void ajustarVista(QGraphicsView *vista) override;

protected:
    QString resumen(bool victoria) const override;
    void alTerminar(bool victoria) override;
    void alFinalizar(bool victoria) override;

private:
    AtributosMulan m_atributos;
    Mulan *m_mulan = nullptr;
    Plataforma *m_apoyo = nullptr;          //plataforma sobre la que está Mulán
    AgenteMushu *m_agente = nullptr;

    QGraphicsSimpleTextItem *m_pista = nullptr;
    QVector<Plataforma *> m_plataformas;
    QVector<Obstaculo *> m_obstaculos;
    QVector<Documento *> m_documentos;
    QVector<int> m_docs;                    //indices de documentos recogidos
    QString m_motivo;

    bool m_izq = false, m_der = false, m_salto = false, m_interactuar = false;
    int m_caidas = 0, m_golpes = 0;

    void construirEscenario();
    void resolverPlataformas(const QRectF &previo);
    void resolverObstaculos();
    void resolverCaida();
    Documento *documentoCercano() const;
    void recogerDocumento();
    bool hayApoyoEn(double x, double yPies) const;
    EstadoJuego estado() const;
};

#endif // NIVEL1PLATAFORMAS_H
