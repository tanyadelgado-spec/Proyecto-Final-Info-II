#ifndef IMAGEN_H
#define IMAGEN_H

#include <QImage>
#include <QPixmap>
#include <QPainter>
#include <QHash>
#include <QDebug>

//Carga imagenes
inline QImage cargarImagen(const QString &ruta, int ancho = 0, int alto = 0, bool espejo = false) {
    static QHash<QString, QImage> originales;
    static QHash<QString, QImage> escaladas;
    const QString clave = QStringLiteral("%1|%2|%3|%4").arg(ruta).arg(ancho).arg(alto).arg(espejo ? 1 : 0);
    auto e = escaladas.constFind(clave);
    if (e != escaladas.constEnd())
        return e.value();

    QImage img;
    auto o = originales.constFind(ruta);
    if (o != originales.constEnd())
        img = o.value();
    else {
        if (!img.load(ruta)) {
            qWarning() << "No se pudo leer la imagen:" << ruta;
            img = QImage(qMax(8, ancho), qMax(8, alto), QImage::Format_ARGB32_Premultiplied);
            QPainter p(&img);
            p.fillRect(img.rect(), QColor(255, 0, 255));
            p.fillRect(0, 0, img.width() / 2, img.height() / 2, Qt::black);
            p.fillRect(img.width() / 2, img.height() / 2, img.width() / 2, img.height() / 2, Qt::black);
        } else {
            img = img.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        }
        originales.insert(ruta, img);
    }
    if (ancho > 0 && alto > 0 && (img.width() != ancho || img.height() != alto))
        img = img.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    if (espejo)
        img = img.mirrored(true, false);
    escaladas.insert(clave, img);

    return img;
}


inline QPixmap cargarPixmap(const QString &ruta, int ancho = 0, int alto = 0, bool espejo = false) {
    static QHash<QString, QPixmap> cache;
    const QString clave = QStringLiteral("%1|%2|%3|%4").arg(ruta).arg(ancho).arg(alto).arg(espejo ? 1 : 0);

    auto it = cache.constFind(clave);
    if (it != cache.constEnd())
        return it.value();
    const QPixmap p = QPixmap::fromImage(cargarImagen(ruta, ancho, alto, espejo));
    cache.insert(clave, p);

    return p;
}

#endif // IMAGEN_H
