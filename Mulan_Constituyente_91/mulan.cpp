#include "mulan.h"
#include "imagen.h"
#include <cmath>

Mulan::Mulan(const AtributosMulan &at, int ancho, int alto)
    : m_at(at), m_fisica(std::make_unique<SaltoParabolico>(1500.0, 0.00022)) {
    // Sprites por acción (reemplazables cambiando el PNG con el mismo nombre en Resources/)
    static const char *const SPRITES[6] = {
                                            ":/Characters/mulan_reposo.png",       // reposo
                                            ":/Animations/mulan_caminar_1.png",    // caminar (cuadro 1)
                                            ":/Animations/mulan_caminar_2.png",    // caminar (cuadro 2)
                                            ":/Characters/mulan_salto.png",        // salto
                                            ":/Characters/mulan_victoria.png",     // victoria
                                            ":/Characters/mulan_derrota.png"};     // derrota
    for (int i = 0; i < 6; ++i) {
        m_px[i][0] = cargarPixmap(QString::fromLatin1(SPRITES[i]), ancho, alto, false);
        m_px[i][1] = cargarPixmap(QString::fromLatin1(SPRITES[i]), ancho, alto, true);   // mirando a la izquierda
    }
    setZValue(10);
    mostrarPose(Pose::Reposo);
}

QRectF Mulan::rectColision() const {
    const QRectF r = sceneBoundingRect();
    return r.adjusted(r.width() * 0.2, r.height() * 0.08, -r.width() * 0.2, 0);
}

void Mulan::mostrarPose(Pose p) {
    m_pose = p;
    const QPixmap &px = m_px[int(p)][m_mirada < 0 ? 1 : 0];
    if (pixmap().cacheKey() != px.cacheKey())
        setPixmap(px);
}

void Mulan::fijarPose(Pose p) {
    m_poseFija = true;
    mostrarPose(p); }

void Mulan::aterrizar(double yPlataforma) {
    setY(yPlataforma - boundingRect().height());
    m_fisica->setVelocidad(QPointF(m_fisica->velocidad().x(), 0));
    m_enSuelo = true;
}

void Mulan::golpear(int dir) {
    m_empuje = dir * 320.0;
    m_fisica->setVelocidad(QPointF(0, -260.0));
    m_enSuelo = false;
}

void Mulan::reaparecer(const QPointF &p) {
    setPos(p);
    m_fisica->reiniciar();
    m_empuje = 0;
    m_enSuelo = false;
}

void Mulan::actualizar(double dt) {
    if (m_poseFija)
        return;

    m_fisica->setPosicion(pos());
    QPointF v = m_fisica->velocidad();
    v.setX(m_dir * velocidadHorizontal() + m_empuje);   // la agilidad modifica la velocidad
    m_empuje *= std::exp(-5.0 * dt);

    if (m_saltoPedido && m_enSuelo && m_energia > 2.0) {
        v.setY(-velocidadSalto());                      // la agilidad modifica la altura del salto
        m_enSuelo = false;
        m_saltoEjecutado = true;
        consumir(3.0);
    }
    m_saltoPedido = false;
    m_fisica->setVelocidad(v);
    m_fisica->actualizar(dt);                           // integración parabólica con arrastre
    setPos(m_fisica->posicion());

    if (m_enSuelo) {                                    // sistema de energía
        if (m_dir != 0)
            consumir(2.0 * dt);
        else
            recuperar(5.0 * dt);
    }
    if (m_dir != 0)
        m_mirada = m_dir;

    // Selección del sprite según la acción
    Pose p;
    if (!m_enSuelo) {
        p = Pose::Salto;
        m_tAnim = 0;
    }
    else if (m_dir != 0) {
        m_tAnim += dt;
        p = (int(m_tAnim / 0.14) % 2 == 0) ? Pose::Caminar1 : Pose::Caminar2; }
    else {
        p = Pose::Reposo;
        m_tAnim = 0;
    }
    mostrarPose(p);
}

