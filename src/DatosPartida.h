#pragma once

#include "Vector2.h"
#include <array>
#include <cstddef>
#include <vector>

struct Jugador
{
    static constexpr float duracionInvulnerabilidad = 1.f;

    Vector2 posicion;
    Vector2 direccionApuntado{1.f, 0.f};
    float radio = 25.f;
    float velocidad = 1000.f;
    int vidaMaxima = 100;
    int vidaActual = vidaMaxima;
    float tiempoInvulnerabilidad = 0.f;
};

struct Proyectil
{
    static constexpr float rapidezInicial = 1800;
    static constexpr float duracionInicial = 1.5f;
    static constexpr float radioVisual = 8.f;
    static constexpr float radioColision = 8.f;
    static constexpr int danio = 20;

    Vector2 posicion;
    Vector2 velocidad;
    float tiempoRestante = duracionInicial;
    bool activo = true;
};

enum class TipoEnemigo
{
    Basico,
    Rapido,
    Tanque,
    Minijefe,
    Jefe
};

struct AtributosEnemigo
{
    int vidaInicial;
    float rapidez;
    int danoContacto;
    float radio;
};

struct Enemigo
{
    static constexpr std::array<AtributosEnemigo, 5> atributosPorTipo{{
        { 90, 300.f, 20, 35.f},  // Basico
        { 60, 450.f, 15, 25.f},  // Rapido
        {180, 180.f, 25, 45.f},  // Tanque
        {40, 220.f, 30, 55.f},   // Minijefe
        {600, 200.f, 40, 70.f}   // Jefe
    }};

    TipoEnemigo tipo;
    Vector2 posicion;
    Vector2 velocidad;
    int vidaActual;
    float rapidez;
    int danoContacto;
    float radio;
};

enum class Pantalla
{
    Menu, Partida, Resultados, Ajustes, MejoresPartidas, EstadisticasPorJugador
};

enum class ResultadoPartida
{
    EnCurso, Victoria, Derrota
};

struct GrupoOleada
{
    TipoEnemigo tipo = TipoEnemigo::Basico;
    int cantidad = 0;
};

using GruposOleada = std::array<GrupoOleada, 6>;

struct PlanificarOleada
{
    float instanteInicio;
    GruposOleada grupos;
};

struct Partida
{
    static constexpr float intervaloGeneracion = 0.5;
    static constexpr float distanciaMinimaGeneracion = 600.f;
    static constexpr float distanciaMaximaGeneracion = 4.f * distanciaMinimaGeneracion;
    static constexpr int maxIntentosGeneracion = 30;
    static constexpr std::size_t maxEnemigos = 10;

    static constexpr std::array<PlanificarOleada, 5> planOleadas{{
        { 0.f, {{{TipoEnemigo::Basico, 4}, {TipoEnemigo::Tanque, 3} ,{TipoEnemigo::Rapido, 2}, {TipoEnemigo::Tanque, 3}, {TipoEnemigo::Rapido, 5}}}},
        {10.f, {{{TipoEnemigo::Basico, 4}, {TipoEnemigo::Rapido, 3}}}},
        {30.f, {{{TipoEnemigo::Basico, 2}, {TipoEnemigo::Rapido, 2}, {TipoEnemigo::Tanque, 2}}}},
        {40.f, {{{TipoEnemigo::Minijefe, 1}}}},
        {50.f, {{{TipoEnemigo::Jefe, 1}}}}
    }};

    Vector2 tamanoEscenario;
    Jugador jugador;
    std::vector<Enemigo> enemigos;
    std::vector<Proyectil> proyectiles;
    float tiempoTranscurrido = 0.f;
    std::size_t oleadaActual = 0;
    int enemigosDerrotados = 0;
    std::array<GruposOleada, planOleadas.size()> aparicionesPendientes{};
    float tiempoHastaGeneracion = intervaloGeneracion;
    ResultadoPartida resultado = ResultadoPartida::EnCurso;
};

struct Configuracion
{
    int volumenMusica = 70;
    int volumenEfectos = 70;
};