#ifndef ESTADOJUEGO_H
#define ESTADOJUEGO_H

#include <QPointF>
#include <QString>

//Estado base del juego que cada nivel entrega al agente Mushu
struct EstadoJuego {
    int nivel = 1;
    double tiempoRestante = 0, tiempoTotal = 1, energia = 100;
    int progreso = 0, meta = 1;
    QPointF posJugador;
    bool jugadorEnSuelo = true;

    // Nivel 1
    bool hayObjetivo = false;
    QPointF posObjetivo;
    QString nombreObjetivo;
    double distObstaculo = -1;
    QPointF posObstaculo;
    double distVacio = -1;
    QPointF posVacio;

    // Nivel 2
    bool eligiendoArgumento = false;
    int repSeleccionado = -1;
    QString mejorArgumento;
    double probMejor = 0;
    QString nombreSeleccion;
    QString argSeleccion;
    double probSeleccion = 0;
    bool seleccionEsMejor = false;
};


#endif // ESTADOJUEGO_H
