#include "Combate.h"
#include "DatosPartida.h"
#include <algorithm>
#include <cmath>

namespace
{
bool tocaPared(sf::Vector2f posicion, sf::Vector2f tamanoEscena)
{
    const float radio = Proyectil::radioColision;
    return posicion.x <= radio || posicion.x >= tamanoEscena.x - radio ||
           posicion.y <= radio || posicion.y >= tamanoEscena.y - radio;
}

float avanceHastaImpacto(sf::Vector2f inicio, sf::Vector2f tramo, const Blanco& blanco)
{
    const sf::Vector2f distancia = inicio - blanco.posicion;
    const float sumaRadios = Proyectil::radioColision + blanco.radio;
    const float separacion = distancia.lengthSquared() - sumaRadios * sumaRadios;
    if (separacion <= 0.f)
        return 0.f;

    const float longitudCuadrada = tramo.lengthSquared();
    const float proyeccion = distancia.dot(tramo);
    const float discriminante = proyeccion * proyeccion - longitudCuadrada * separacion;
    // Un avance mayor que 1 queda fuera del tramo de este fotograma.
    if (longitudCuadrada == 0.f || proyeccion >= 0.f || discriminante < 0.f)
        return 2.f;

    return (-proyeccion - std::sqrt(discriminante)) / longitudCuadrada;
}
}

void crearProyectil(Partida& partida, sf::Vector2f direccionDisparo)
{
    const Jugador& jugador = partida.jugador;
    partida.proyectiles.push_back({jugador.posicion + direccionDisparo * jugador.radio,
                                   direccionDisparo * Proyectil::rapidezInicial});
}

void actualizarDanioContacto(Partida& partida, float deltaTime)
{
    Jugador& jugador = partida.jugador;
    jugador.tiempoInvulnerabilidad = std::max(0.f, jugador.tiempoInvulnerabilidad - deltaTime);
    if (jugador.tiempoInvulnerabilidad > 0.f)
        return;

    for (const Blanco& blanco : partida.blancos)
    {
        const float sumaRadios = jugador.radio + blanco.radio;
        if ((jugador.posicion - blanco.posicion).lengthSquared() <= sumaRadios * sumaRadios)
        {
            jugador.vidaActual = std::max(0, jugador.vidaActual - blanco.danoContacto);
            if (jugador.vidaActual > 0)
                jugador.tiempoInvulnerabilidad = Jugador::duracionInvulnerabilidad;
            return;
        }
    }
}

void actualizarProyectiles(Partida& partida, float deltaTime)
{
    auto& proyectiles = partida.proyectiles;
    for (Proyectil& proyectil : proyectiles)
    {
        if (!proyectil.activo)
            continue;

        proyectil.tiempoRestante = std::max(0.f, proyectil.tiempoRestante - deltaTime);
        if (proyectil.tiempoRestante == 0.f || tocaPared(proyectil.posicion, partida.tamanoEscena))
        {
            proyectil.activo = false;
            continue;
        }

        const sf::Vector2f tramo = proyectil.velocidad * deltaTime;
        auto blancoImpactado = partida.blancos.end();
        float primerAvance = 2.f;
        for (auto blanco = partida.blancos.begin(); blanco != partida.blancos.end(); ++blanco)
        {
            const float avance = avanceHastaImpacto(proyectil.posicion, tramo, *blanco);
            if (avance <= 1.f && avance < primerAvance)
            {
                primerAvance = avance;
                blancoImpactado = blanco;
            }
        }

        if (blancoImpactado != partida.blancos.end())
        {
            blancoImpactado->vidaActual = std::max(0, blancoImpactado->vidaActual - Proyectil::danio);
            if (blancoImpactado->vidaActual == 0)
                partida.blancos.erase(blancoImpactado);

            proyectil.activo = false;
            continue;
        }

        proyectil.posicion += tramo;
        proyectil.activo = !tocaPared(proyectil.posicion, partida.tamanoEscena);
    }

    const auto primerInactivo = std::remove_if(proyectiles.begin(), proyectiles.end(),
        [](const Proyectil& proyectil) { return !proyectil.activo; });
    proyectiles.erase(primerInactivo, proyectiles.end());
}
