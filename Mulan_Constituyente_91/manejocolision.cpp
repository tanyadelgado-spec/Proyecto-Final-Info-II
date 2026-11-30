#include "manejocolision.h"
#include "entidad.h"

bool ManejoColision::intersecta(const QRectF &a, const QRectF &b) { return a.intersects(b); }

bool ManejoColision::aterrizaSobre(const QRectF &previo, const QRectF &ahora, const QRectF &plat, double vy) {
    if (vy < 0)
        return false;//subiendo atraviesa la plataforma
    if (ahora.right() <= plat.left() + 2 || ahora.left() >= plat.right() - 2)
        return false;
    return previo.bottom() <= plat.top() + 8 && ahora.bottom() >= plat.top();
}

bool ManejoColision::cercania(const Entidad *a, const Entidad *b, double margen) {
    if (!a || !b)
        return false;
    return a->rectColision().adjusted(-margen, -margen, margen, margen).intersects(b->sceneBoundingRect());
}
