#ifndef MANEJOCOLISION_H
#define MANEJOCOLISION_H

#include <QRectF>

//Utilidades de colisión
class Entidad;

class ManejoColision {
public:
    static bool intersecta(const QRectF &a, const QRectF &b);
    // Aterrizaje "desde arriba": el jugador cae, antes estaba sobre la plataforma y ahora la toca.
    static bool aterrizaSobre(const QRectF &previo, const QRectF &ahora, const QRectF &plataforma, double velocidadY);
    // Proximidad entre dos entidades (rect de a ampliado en 'margen' píxeles).
    static bool cercania(const Entidad *a, const Entidad *b, double margen);//'cerca'
};

#endif // MANEJOCOLISION_H
