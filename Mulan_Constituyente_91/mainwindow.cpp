#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "imagen.h"
#include "nivel1plataformas.h"
#include "nivel2asamblea.h"
#include "agentemushu.h"
#include "audio.h"
#include <QKeyEvent>
#include <QMessageBox>
#include <QSettings>
#include <QPainter>
#include <QIcon>

namespace {
const char *ORG = "InformaticaII";
const char *APP = "MulanConstituyente91";
}

mainWindow::mainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::mainWindow) {
    ui->setupUi(this);
    m_audio = new Audio(this);

    // Vista del juego: sin barras, sin foco (el teclado lo recibe la ventana)
    ui->vistaJuego->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->vistaJuego->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->vistaJuego->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    ui->vistaJuego->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    ui->vistaJuego->setFocusPolicy(Qt::NoFocus);
    ui->vistaJuego->setInteractive(false);
    for (QAbstractButton *b : ui->paginaJuego->findChildren<QAbstractButton *>())
        b->setFocusPolicy(Qt::NoFocus);

    // Texto de instrucciones
    ui->txtInstrucciones->setHtml(tr(
        "<h2>Instrucciones</h2>"
        "<p>Mulán debe lograr que la Asamblea Nacional Constituyente de 1991 apruebe las reformas de una nueva Constitución.</p>"
        "<h3>Nivel 1 – Recolección de Documentos (100 s)</h3>"
        "<p>Recorre el escenario, salta entre plataformas (algunas móviles) y evita los muros de burocracia o caer al vacío. "
        "Recoge los <b>5 documentos, con propuestas para la Asamblea,</b> con la tecla <b>E</b> cuando estés cerca. Si te quedas sin energía o sin tiempo, pierdes. "
        "Caer al vacío te resta 30 de energía.</p>"
        "<h3>Nivel 2 – Asamblea Constituyente (150 s)</h3>"
        "<p>Convence a <b>4 de 6 representantes</b>. Elige uno con ←/→, pulsa E, escoge un documento como argumento (1-5) y detén el marcador "
        "oscilante lo más cerca posible del centro. Cada representante tiene intereses y resistencia distintos y concede sólo 2 oportunidades.</p>"
        "<h3>Controles</h3><ul>"
        "<li><b>Flechas / A-D</b>: Mover (Nivel 1) o elegir representante (Nivel 2)</li>"
        "<li><b>Espacio</b>: Saltar (Nivel 1) / Detener marcador (Nivel 2)</li>"
        "<li><b>E</b>: Interactuar (recoger / hablar)</li>"
        "<li><b>1-5</b>: Elegir propuesta · <b>Esc</b>: Cancelar</li>"
        "<li><b>H</b>: Pedir ayuda a Mushu · <b>P</b>: Pausa</li></ul>"
        "<h3>Atributos</h3><p>En Configuración repartes puntos entre <b>agilidad</b> (velocidad y salto) y <b>persuasión</b> (probabilidad de convencer).</p>"
        "<h3>Mushu</h3><p>Observa el juego, razona, te aconseja y aprende de qué consejos te sirven más para avanzar en el juego.</p>"
        ""));

    // Conexiones de la interfaz (todos los botones tienen funcionalidad)
    connect(ui->btnIniciar, &QPushButton::clicked, this, &mainWindow::iniciarJuego);
    connect(ui->btnInstrucciones, &QPushButton::clicked, this, &mainWindow::mostrarInstrucciones);
    connect(ui->btnConfiguracion, &QPushButton::clicked, this, &mainWindow::mostrarConfiguracion);
    connect(ui->btnSalir, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->btnVolverInstr, &QPushButton::clicked, this, &mainWindow::volverAlMenu);
    connect(ui->btnVolverConfig, &QPushButton::clicked, this, &mainWindow::cerrarConfiguracion);
    connect(ui->sliderBalance, &QSlider::valueChanged, this, &mainWindow::actualizarBalance);
    connect(ui->btnReiniciarAprendizaje, &QPushButton::clicked, this, &mainWindow::reiniciarAprendizaje);
    connect(ui->btnPausa, &QPushButton::clicked, this, &mainWindow::alternarPausa);
    connect(ui->btnMenuJuego, &QPushButton::clicked, this, &mainWindow::volverAlMenu);
    connect(ui->btnContinuar, &QPushButton::clicked, this, &mainWindow::continuarNivel2);
    connect(ui->btnJugarDeNuevo, &QPushButton::clicked, this, &mainWindow::iniciarJuego);
    connect(ui->btnMenuFin, &QPushButton::clicked, this, &mainWindow::volverAlMenu);
    connect(&m_timer, &QTimer::timeout, this, &mainWindow::tick);

    cargarAjustes();
    ponerLogo();
    ui->stackPaginas->setCurrentWidget(ui->paginaMenu);
}

mainWindow::~mainWindow() {
    m_timer.stop();
    liberarNivel();
    delete ui;
}

// ------------------------------------------------------------ ajustes
void mainWindow::cargarAjustes() {
    QSettings s(ORG, APP);
    ui->sliderBalance->setValue(s.value("Balance", 50).toInt());
    ui->chkAyudaAutonoma->setChecked(s.value("Autonomo", true).toBool());
    ui->chkSonido->setChecked(s.value("sonido", true).toBool());
    m_audio->setActivo(ui->chkSonido->isChecked());
    actualizarBalance(ui->sliderBalance->value());
}
AtributosMulan mainWindow::atributos() const {
    const double b = ui->sliderBalance->value() / 100.0;
    AtributosMulan a;
    a.agilidad = 0.7 + 0.6 * b;
    a.persuasion = 1.3 - 0.6 * b;
    return a;
}
bool mainWindow::mushuAutonomo() const {
    return ui->chkAyudaAutonoma->isChecked();
}

void mainWindow::actualizarBalance(int) {
    const AtributosMulan a = atributos();
    ui->lblAgilidad->setText(tr("Agilidad: %1  (velocidad y altura de salto)").arg(a.agilidad, 0, 'f', 2));
    ui->lblPersuasion->setText(tr("Persuasión: %1  (probabilidad de convencer)").arg(a.persuasion, 0, 'f', 2));
}
void mainWindow::cerrarConfiguracion() {
    QSettings s(ORG, APP);
    s.setValue("balance", ui->sliderBalance->value());
    s.setValue("autonomo", ui->chkAyudaAutonoma->isChecked());
    s.setValue("sonido", ui->chkSonido->isChecked());
    m_audio->setActivo(ui->chkSonido->isChecked());
    volverAlMenu();
}
void mainWindow::reiniciarAprendizaje() {
    AprendizajeMushu a;   // carga lo persistido
    a.reiniciar();        // borra y guarda
    QMessageBox::information(this, tr("Mushu"), tr("Mushu olvidó todo lo aprendido. ¡Empezará de cero!"));
}
//Poner duo allado de logo-----------
void mainWindow::ponerLogo() {
    const QPixmap p = cargarPixmap(QStringLiteral(":/UI/logo3.png"), 220, 120);   // sprite del menú (QImage -> QPixmap)
    ui->lblLogo->setPixmap(p);
    setWindowIcon(QIcon(p));

}

// ------------------------------------------------------------ navegación
void mainWindow::mostrarInstrucciones() {
    ui->stackPaginas->setCurrentWidget(ui->paginaInstrucciones);
}

void mainWindow::mostrarConfiguracion() {
    ui->stackPaginas->setCurrentWidget(ui->paginaConfig);
}

void mainWindow::volverAlMenu() {
    m_timer.stop();
    m_audio->detenerMusica();
    liberarNivel();
    m_pausado = false;
    ui->stackPaginas->setCurrentWidget(ui->paginaMenu);
}

void mainWindow::liberarNivel() {
    if (!m_nivel)
        return;
    ui->vistaJuego->setScene(nullptr);   // la vista deja de usar la escena antes de destruirla
    delete m_nivel;
    m_nivel = nullptr;
}

void mainWindow::iniciarJuego() {
    m_docs.clear();
    abrirNivel(new Nivel1Plataformas(atributos(), mushuAutonomo()));
}
void mainWindow::continuarNivel2() {
    abrirNivel(new Nivel2Asamblea(atributos(), m_docs, mushuAutonomo()));
}

void mainWindow::abrirNivel(Nivel *n) {
    m_timer.stop();
    liberarNivel();
    m_nivel = n;
    connect(n, &Nivel::mensaje, this, &mainWindow::alMensaje);
    connect(n, &Nivel::terminado, this, &mainWindow::alTerminarNivel);
    connect(n, &Nivel::saltoRealizado, m_audio, &Audio::reproducirSalto);
    connect(n, &Nivel::finalizando, this, [this](bool) {                          // efecto de fin de nivel
        m_audio->bajarMusica(true);                                               // la música baja para oír el efecto
        m_audio->reproducirFinNivel();
    });

    ui->vistaJuego->setScene(n->escena());
    ui->vistaJuego->resetTransform();
    ui->lblNivel->setText(n->titulo());
    ui->lblControles->setText(n->controles());
    ui->lblMushu->setText(QString());
    ui->lblJuego->setText(QString());
    m_pausado = false;

    ui->btnPausa->setText(tr("Pausa"));
    ui->stackPaginas->setCurrentWidget(ui->paginaJuego);
    m_audio->bajarMusica(false);          // volumen normal
    m_audio->iniciarMusica();             // la misma música en ambos niveles (no se reinicia si ya suena)
    n->iniciar();
    n->ajustarVista(ui->vistaJuego);
    refrescarHud();
    m_reloj.restart();
    m_timer.start(16);
    setFocus();
}

// ------------------------------------------------------------ bucle y HUD
void mainWindow::tick() {
    const double dt = m_reloj.restart() / 1000.0;
    if (!m_nivel)
        return;
    if (!m_pausado)
        m_nivel->actualizar(dt);
    if (m_nivel) {
        m_nivel->ajustarVista(ui->vistaJuego);
        refrescarHud();
    }
}

void mainWindow::refrescarHud() {
    const int t = int(m_nivel->tiempoRestante());
    ui->lblTiempo->setText(tr("Tiempo: %1:%2").arg(t / 60, 2, 10, QChar('0')).arg(t % 60, 2, 10, QChar('0')));
    ui->barEnergia->setValue(int(m_nivel->energia()));
    ui->lblDocumentos->setText(m_nivel->textoContador());
    ui->barProgreso->setValue(int(m_nivel->progreso()));
}

void mainWindow::alMensaje(const QString &origen, const QString &texto) {
    if (origen == QLatin1String("Mushu"))
        ui->lblMushu->setText(tr("<b>Mushu:</b> %1").arg(texto.toHtmlEscaped()));
    else
        ui->lblJuego->setText(tr("<b>Juego:</b> %1").arg(texto.toHtmlEscaped()));
}

void mainWindow::alTerminarNivel(bool victoria, const QString &resumenHtml) {
    // Se invoca desde dentro de Nivel::actualizar: aquí NO se destruye el nivel.
    m_timer.stop();
    const int numero = m_nivel ? m_nivel->numero() : 1;
    if (numero == 1 && victoria && m_nivel)
        m_docs = m_nivel->documentosRecolectados();
    QString titulo;
    if (victoria)
        titulo = numero == 1 ? tr("¡Nivel 1 superado!") : tr("¡VICTORIA! La reforma ha sido aprobada");
    else titulo = tr("DERROTA");
    ui->lblResultado->setText(QStringLiteral("<span style='font-size:30px;font-weight:bold;color:%1'>%2</span>")
                                  .arg(victoria ? QStringLiteral("#7be07b") : QStringLiteral("#ff7b6b"), titulo));
    ui->txtResumen->setHtml(resumenHtml);
    ui->btnContinuar->setVisible(victoria && numero == 1);
    ui->stackPaginas->setCurrentWidget(ui->paginaFin);
}

void mainWindow::alternarPausa() {
    if (!m_nivel || m_nivel->haTerminado())
        return;
    m_pausado = !m_pausado;
    ui->btnPausa->setText(m_pausado ? tr("Reanudar") : tr("Pausa"));
    m_reloj.restart();
    setFocus();
}

// ------------------------------------------------------------ teclado
void mainWindow::keyPressEvent(QKeyEvent *e) {
    if (e->isAutoRepeat())
        return;
    if (ui->stackPaginas->currentWidget() == ui->paginaJuego && m_nivel && !m_nivel->haTerminado()) {
        if (e->key() == Qt::Key_P) {
            alternarPausa();
            return; }
        if (!m_pausado) {
            m_nivel->teclaPresionada(e);
            return; }
    }
    QMainWindow::keyPressEvent(e);
}
void mainWindow::keyReleaseEvent(QKeyEvent *e) {
    if (e->isAutoRepeat())
        return;
    if (m_nivel && ui->stackPaginas->currentWidget() == ui->paginaJuego)
        m_nivel->teclaSoltada(e);   // evita teclas "pegadas"
    QMainWindow::keyReleaseEvent(e);
}
