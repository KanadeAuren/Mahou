#include "Entidades.h"
#include "DatosPartida.h"
#include <algorithm>

Enemigo crearEnemigo(TipoEnemigo tipo, Vector2 posicion)
{
    const auto& atributos = Enemigo::atributosPorTipo[static_cast<std::size_t>(tipo)];
    return {tipo, posicion, {}, atributos.vidaInicial, atributos.rapidez,
            atributos.danoContacto, atributos.radio};
}

void actualizarJugador(Partida& partida, Vector2 direccion, float deltaTime)
{
    Jugador& jugador = partida.jugador;
    const Vector2 velocidad = escalarVector(direccion, jugador.velocidad);
    const Vector2 desplazamiento = escalarVector(velocidad, deltaTime);
    jugador.posicion = sumarVectores(jugador.posicion, desplazamiento);
    jugador.posicion.x = std::clamp(jugador.posicion.x, jugador.radio,
                                   partida.tamanoEscenario.x - jugador.radio);
    jugador.posicion.y = std::clamp(jugador.posicion.y, jugador.radio,
                                   partida.tamanoEscenario.y - jugador.radio);
}

void actualizarEnemigos(Partida& partida, float deltaTime)
{
    for (Enemigo& enemigo : partida.enemigos)
    {
        const Vector2 haciaJugador = restarVectores(partida.jugador.posicion, enemigo.posicion);
        const float distancia = longitud(haciaJugador);

        if (distancia <= enemigo.rapidez * deltaTime)
        {
            enemigo.posicion = partida.jugador.posicion;
            enemigo.velocidad = {};
            continue;
        }

        enemigo.velocidad = escalarVector(haciaJugador, enemigo.rapidez / distancia);
        const Vector2 desplazamiento = escalarVector(enemigo.velocidad, deltaTime);
        enemigo.posicion = sumarVectores(enemigo.posicion, desplazamiento);
    }
}

void actualizarOleadas(Partida& partida, float deltaTime)
{
    partida.tiempoTranscurrido += deltaTime;
    while (partida.oleadaActual < Partida::planOleadas.size())
    {
        const PlanificarOleada& siguiente = Partida::planOleadas[partida.oleadaActual];
        if (partida.tiempoTranscurrido < siguiente.instanteInicio)
            break;

        partida.aparicionesPendientes[partida.oleadaActual] = siguiente.grupos;
        ++partida.oleadaActual;
    }
}

namespace
{
bool generarEnemigo(Partida& partida, TipoEnemigo tipo, std::mt19937& generador)
{
    Enemigo enemigo = crearEnemigo(tipo, {});
    const float radio = enemigo.radio;
    if (partida.tamanoEscenario.x < 2.f * radio ||
        partida.tamanoEscenario.y < 2.f * radio)
        return false;

    std::uniform_real_distribution<float> elegirX(radio, partida.tamanoEscenario.x - radio);
    std::uniform_real_distribution<float> elegirY(radio, partida.tamanoEscenario.y - radio);
    const float distanciaMinima = Partida::distanciaMinimaGeneracion + radio;

    for (int intento = 0; intento < Partida::maxIntentosGeneracion; ++intento)
    {
        const Vector2 posicion{elegirX(generador), elegirY(generador)};
        if (longitudCuadrada(restarVectores(posicion, partida.jugador.posicion)) > distanciaMinima * distanciaMinima)
        {
            enemigo.posicion = posicion;
            partida.enemigos.push_back(enemigo);
            return true;
        }
    }

    return false;
}
}

void actualizarGeneracion(Partida& partida, float deltaTime, std::mt19937& generador)
{
    partida.tiempoHastaGeneracion -= deltaTime;
    if (partida.tiempoHastaGeneracion > 0.f)
        return;

    partida.tiempoHastaGeneracion = Partida::intervaloGeneracion;
    if (partida.enemigos.size() >= Partida::maxEnemigos)
        return;

    for (std::size_t oleada = 0; oleada < partida.oleadaActual; ++oleada)
    {
        for (GrupoOleada& grupo : partida.aparicionesPendientes[oleada])
        {
            if (grupo.cantidad <= 0)
                continue;

            if (generarEnemigo(partida, grupo.tipo, generador))
                --grupo.cantidad;
            return;
        }
    }
}
