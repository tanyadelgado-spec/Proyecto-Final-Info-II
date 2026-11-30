#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QElapsedTimer>
#include <QVector>
#include "mulan.h"

//Administra la interfaz y el flujo del videojuego
QT_BEGIN_NAMESPACE
namespace Ui { class mainWindow; }
QT_END_NAMESPACE
class Nivel;
class Audio;

class mainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit mainWindow(QWidget *parent = nullptr);
    ~mainWindow() override;

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;

private slots:
    void iniciarJuego();
    void continuarNivel2();
    void mostrarInstrucciones();
    void mostrarConfiguracion();
    void cerrarConfiguracion();
    void volverAlMenu();
    void alternarPausa();
    void actualizarBalance(int valor);
    void reiniciarAprendizaje();
    void tick();
    void alMensaje(const QString &origen, const QString &texto);
    void alTerminarNivel(bool victoria, const QString &resumenHtml);

private:
    void abrirNivel(Nivel *n);
    void liberarNivel();
    void refrescarHud();
    void cargarAjustes();
    void ponerLogo();
    AtributosMulan atributos() const;
    bool mushuAutonomo() const;

    Ui::mainWindow *ui;
    Audio *m_audio = nullptr;
    Nivel *m_nivel = nullptr;
    QTimer m_timer;
    QElapsedTimer m_reloj;
    QVector<int> m_docs;
    bool m_pausado = false;
};

#endif // MAINWINDOW_H
