#include "Audio.h"
#include "Configuracion.h"
#include <filesystem>

void iniciarAudio(Audio& audio, const Configuracion& configuracion)
{
    const char* rutaMusica = "assets/audio/music/Musica.mp3";
    const char* rutaDisparo = "assets/audio/sfx/laserSmall_002.ogg";
    std::error_code error;
    if (std::filesystem::exists(rutaDisparo, error) && audio.sonidoDisparo.loadFromFile(rutaDisparo))
        audio.disparo.emplace(audio.sonidoDisparo);

    const bool musicaCargada = std::filesystem::exists(rutaMusica, error) && audio.musica.openFromFile(rutaMusica);
    aplicarVolumenes(audio, configuracion);
    if (musicaCargada)
    {
        audio.musica.setLooping(true);
        audio.musica.play();
    }
}

void aplicarVolumenes(Audio& audio, const Configuracion& configuracion)
{
    audio.musica.setVolume(static_cast<float>(configuracion.volumenMusica));
    if (audio.disparo)
        audio.disparo->setVolume(static_cast<float>(configuracion.volumenEfectos));
}

void reproducirDisparo(Audio& audio)
{
    if (audio.disparo)
        audio.disparo->play();
}
