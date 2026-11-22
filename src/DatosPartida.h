#pragma once

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <vector>

struct Jugador
{
    static constexpr float duracionInvulnerabilidad = 1.f;

    sf::Vector2f posicion;
    sf::Vector2f direccionApuntado{1.f, 0.f};
    float radio = 25.f;
    float velocidad = 1000.f;
    int vidaMaxima = 100;
    int vidaActual = vidaMaxima;
    float tiempoInvulnerabilidad = 0.f;
};

struct Proyectil
{
    static constexpr float rapidezInicial = 1800.f;
    static constexpr float duracionInicial = 1.5f;
    static constexpr float radioVisual = 8.f;
    static constexpr float radioColision = 8.f;
    static constexpr int danio = 20;

    sf::Vector2f posicion;
    sf::Vector2f velocidad;
    float tiempoRestante = duracionInicial;
    bool activo = true;
};

struct Blanco
{
    static constexpr float radio = 35.f;
    static constexpr float rapidez = 300.f;
    sf::Vector2f posicion;
    sf::Vector2f velocidad{};
    int vidaActual = 90;
    int danoContacto = 20;
};

enum class ResultadoPartida
{
    EnCurso,
    Victoria,
    Derrota
};

struct Partida
{
    static constexpr float intervaloGeneracion = 2.f;
    static constexpr float distanciaMinimaGeneracion = 350.f;
    static constexpr int maxIntentosGeneracion = 30;
    static constexpr std::size_t maxBlancos = 10;

    sf::Vector2f tamanoEscena;
    Jugador jugador;
    std::vector<Blanco> blancos;
    std::vector<Proyectil> proyectiles;
    float tiempoHastaGeneracion = intervaloGeneracion;
    ResultadoPartida resultado = ResultadoPartida::EnCurso;
};
