#ifndef AUDIO_H
#define AUDIO_H

#include <QObject>

//Audio. música de fondo y efectos de sonido (salto y fin de nivel)
class QSoundEffect;

class Audio : public QObject {
    Q_OBJECT
public:
    explicit Audio(QObject *parent = nullptr);
    void iniciarMusica();
    void detenerMusica();
    void bajarMusica(bool bajo);
    void setActivo(bool activo);
    bool activo() const { return m_activo; }

public slots:
    void reproducirSalto();
    void reproducirFinNivel();

private:
    QSoundEffect *m_musica;
    QSoundEffect *m_salto;
    QSoundEffect *m_fin;
    bool m_activo = true;
};

#endif // AUDIO_H
