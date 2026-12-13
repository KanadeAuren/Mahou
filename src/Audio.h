#pragma once

#include <SFML/Audio/Music.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <optional>

struct Configuracion;

struct Audio
{
    sf::Music musica;
    sf::SoundBuffer sonidoDisparo;
    std::optional<sf::Sound> disparo;
};

void iniciarAudio(Audio& audio, const Configuracion& configuracion);
void aplicarVolumenes(Audio& audio, const Configuracion& configuracion);
void reproducirDisparo(Audio& audio);
