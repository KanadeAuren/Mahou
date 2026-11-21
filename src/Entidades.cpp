#include "Entidades.h"
#include "DatosPartida.h"
#include <algorithm>

void actualizarJugador(Partida& partida, sf::Vector2f direccion, float deltaTime)
{
    Jugador& jugador = partida.jugador;
    jugador.posicion += direccion * jugador.velocidad * deltaTime;
    jugador.posicion.x = std::clamp(jugador.posicion.x, jugador.radio,
                                   partida.tamanoEscena.x - jugador.radio);
    jugador.posicion.y = std::clamp(jugador.posicion.y, jugador.radio,
                                   partida.tamanoEscena.y - jugador.radio);
}

void actualizarBlancos(Partida& partida, float deltaTime)
{
    for (Blanco& blanco : partida.blancos)
    {
        const sf::Vector2f haciaJugador = partida.jugador.posicion - blanco.posicion;
        const float distancia = haciaJugador.length();

        if (distancia <= Blanco::rapidez * deltaTime)
        {
            blanco.posicion = partida.jugador.posicion;
            blanco.velocidad = {};
            continue;
        }

        blanco.velocidad = haciaJugador * (Blanco::rapidez / distancia);
        blanco.posicion += blanco.velocidad * deltaTime;
    }
}

void actualizarGeneracion(Partida& partida, float deltaTime, std::mt19937& generador)
{
    partida.tiempoHastaGeneracion -= deltaTime;
    if (partida.tiempoHastaGeneracion > 0.f)
        return;

    // Cada turno abre una nueva espera, aunque el mapa esté lleno.
    partida.tiempoHastaGeneracion = Partida::intervaloGeneracion;
    if (partida.blancos.size() >= Partida::maxBlancos)
        return;

    if (partida.tamanoEscena.x < 2.f * Blanco::radio ||
        partida.tamanoEscena.y < 2.f * Blanco::radio)
        return;

    std::uniform_real_distribution<float> elegirX(Blanco::radio, partida.tamanoEscena.x - Blanco::radio);
    std::uniform_real_distribution<float> elegirY(Blanco::radio, partida.tamanoEscena.y - Blanco::radio);
    const float distanciaMinima = Partida::distanciaMinimaGeneracion + Blanco::radio;

    for (int intento = 0; intento < Partida::maxIntentosGeneracion; ++intento)
    {
        const sf::Vector2f posicion{elegirX(generador), elegirY(generador)};
        if ((posicion - partida.jugador.posicion).lengthSquared() > distanciaMinima * distanciaMinima)
        {
            partida.blancos.push_back({posicion});
            return;
        }
    }
}
