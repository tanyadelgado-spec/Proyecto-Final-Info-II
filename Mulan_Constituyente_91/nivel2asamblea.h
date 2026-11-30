#ifndef NIVEL2ASAMBLEA_H
#define NIVEL2ASAMBLEA_H

#include <memory>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include "nivel.h"
#include "mulan.h"
#include "agentemushu.h"
#include "entidades.h"

// Nivel 2: Asamblea Constituyente. Mulán convence a 4 o mas representantes (150s).
class Nivel2Asamblea : public Nivel {
    Q_OBJECT
public:
    static constexpr int APOYOS_NECESARIOS = 4;
    Nivel2Asamblea(const AtributosMulan &atributos, const QVector<int> &documentos, bool mushuAutonomo, QObject *parent = nullptr);
    int numero() const override {
        return 2; }
    QString titulo() const override {
        return QStringLiteral("Nivel 2: Asamblea Constituyente"); }
    QString controles() const override;
    QString textoContador() const override;
    double energia() const override {
        return m_energia; }
    int contador() const override;
    int meta() const override {
        return APOYOS_NECESARIOS; }
    void iniciar() override;
    void actualizar(double dt) override;
    void teclaPresionada(QKeyEvent *e) override;
    void teclaSoltada(QKeyEvent *e) override {
        Q_UNUSED(e);
    }
    void ajustarVista(QGraphicsView *vista) override;

protected:
    QString resumen(bool victoria) const override;
    void alTerminar(bool victoria) override;
    void alFinalizar(bool victoria) override;

private:
    enum class Fase { Seleccion, Argumento, Precision, Resultado };
    struct Mejor {
        Representante *r = nullptr;
        int doc = -1;
        double p = -1;
    };

    AtributosMulan m_atributos;
    QVector<int> m_docs;//documentos obtenidos en el nivel 1
    Mulan *m_mulan = nullptr;
    AgenteMushu *m_agente = nullptr;
    QVector<Representante *> m_reps;
    std::unique_ptr<Oscilacion> m_flota;
    std::unique_ptr<Oscilacion> m_marcadorFis;
    QGraphicsRectItem *m_panelInfo = nullptr;
    QGraphicsRectItem *m_panelAccion = nullptr;
    QGraphicsRectItem *m_barra = nullptr;
    QGraphicsRectItem *m_zona = nullptr;
    QGraphicsRectItem *m_marcador = nullptr;
    QGraphicsTextItem *m_txtInfo = nullptr;
    QGraphicsTextItem *m_txtAccion = nullptr;
    QString m_ultimoResultado, m_htmlInfo, m_htmlAccion, m_motivo;
    int m_repSel = 0, m_argumento = -1;
    Fase m_fase = Fase::Seleccion;
    double m_energia = 100.0, m_tPrecision = 0, m_tResultado = 0, m_tPanel = 1.0;
    int m_intentos = 0, m_exitos = 0;

    void construirEscenario();
    Representante *repPorNumero(int numero) const;
    void setSeleccion(int numero);
    void moverSeleccion(int d);
    void iniciarArgumento();
    void elegirArgumento(int n);
    void detenerMarcador();
    void resolverIntento(double precision);
    void evaluarFin();
    bool quedanArgumentos(const Representante *r) const;
    Mejor mejorPara(Representante *r) const;
    Mejor mejorGlobal() const;
    EstadoJuego estado() const;
    void actualizarPaneles();
    void mostrarMarcador(bool visible);
};

#endif // NIVEL2ASAMBLEA_H
