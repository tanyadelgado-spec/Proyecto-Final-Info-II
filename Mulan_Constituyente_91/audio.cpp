#include "audio.h"
#include <QSoundEffect>
#include <QUrl>

namespace {
//Volúmenes
constexpr float VOL_MUSICA = 0.35f;
constexpr float VOL_MUSICA_BAJA = 0.12f;
constexpr float VOL_EFECTO = 0.80f;
}

Audio::Audio(QObject *parent) : QObject(parent) {
    m_musica = new QSoundEffect(this);
    m_musica->setSource(QUrl(QStringLiteral("qrc:/Audio/musica_fondo.wav")));
    m_musica->setLoopCount(QSoundEffect::Infinite);   // bucle continuo
    m_musica->setVolume(VOL_MUSICA);

    m_salto = new QSoundEffect(this);
    m_salto->setSource(QUrl(QStringLiteral("qrc:/Audio/salto.wav")));
    m_salto->setVolume(VOL_EFECTO);

    m_fin = new QSoundEffect(this);
    m_fin->setSource(QUrl(QStringLiteral("qrc:/Audio/fin_nivel.wav")));
    m_fin->setVolume(VOL_EFECTO);
}

void Audio::iniciarMusica() {
    if (m_activo && !m_musica->isPlaying()) m_musica->play();
}
void Audio::detenerMusica() { m_musica->stop(); }
void Audio::bajarMusica(bool bajo) { m_musica->setVolume(bajo ? VOL_MUSICA_BAJA : VOL_MUSICA); }

void Audio::setActivo(bool activo) {
    m_activo = activo;
    if (!activo) { m_musica->stop(); m_salto->stop(); m_fin->stop(); }
}

void Audio::reproducirSalto() { if (m_activo) m_salto->play(); }
void Audio::reproducirFinNivel() { if (m_activo) m_fin->play(); }
