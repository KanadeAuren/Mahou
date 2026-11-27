#include "Combate.h"
#include "DatosPartida.h"
#include <algorithm>
#include <cmath>

namespace
{
bool tocaPared(Vector2 posicion, Vector2 tamanoEscena)
{
    const float radio = Proyectil::radioColision;
    return posicion.x <= radio || posicion.x >= tamanoEscena.x - radio ||
           posicion.y <= radio || posicion.y >= tamanoEscena.y - radio;
}

float avanceHastaImpacto(Vector2 inicio, Vector2 tramo, const Enemigo& enemigo)
{
    const Vector2 distancia = restarVectores(inicio, enemigo.posicion);
    const float sumaRadios = Proyectil::radioColision + enemigo.radio;
    const float separacion = longitudCuadrada(distancia) - sumaRadios * sumaRadios;
    if (separacion <= 0.f)
        return 0.f;

    const float longitudTramoCuadrada = longitudCuadrada(tramo);
    const float proyeccion = productoEscalar(distancia, tramo);
    const float discriminante = proyeccion * proyeccion - longitudTramoCuadrada * separacion;
    // Un avance mayor que 1 queda fuera del tramo de este fotograma.
    if (longitudTramoCuadrada == 0.f || proyeccion >= 0.f || discriminante < 0.f)
        return 2.f;

    return (-proyeccion - std::sqrt(discriminante)) / longitudTramoCuadrada;
}
}

void crearProyectil(Partida& partida, Vector2 direccionDisparo)
{
    const Jugador& jugador = partida.jugador;
    const Vector2 separacion = escalarVector(direccionDisparo, jugador.radio);
    const Vector2 posicion = sumarVectores(jugador.posicion, separacion);
    const Vector2 velocidad = escalarVector(direccionDisparo, Proyectil::rapidezInicial);
    partida.proyectiles.push_back({posicion, velocidad});
}

bool colisionanCirculos(Vector2 centroA, float radioA, Vector2 centroB, float radioB)
{
    const Vector2 separacion = restarVectores(centroA, centroB);
    const float sumaRadios = radioA + radioB;
    return longitudCuadrada(separacion) <= sumaRadios * sumaRadios;
}

void actualizarDanioContacto(Partida& partida, float deltaTime)
{
    Jugador& jugador = partida.jugador;
    jugador.tiempoInvulnerabilidad = std::max(0.f, jugador.tiempoInvulnerabilidad - deltaTime);
    if (jugador.tiempoInvulnerabilidad > 0.f)
        return;

    for (const Enemigo& enemigo : partida.enemigos)
    {
        if (colisionanCirculos(jugador.posicion, jugador.radio, enemigo.posicion, enemigo.radio))
        {
            jugador.vidaActual = std::max(0, jugador.vidaActual - enemigo.danoContacto);
            if (jugador.vidaActual > 0)
                jugador.tiempoInvulnerabilidad = Jugador::duracionInvulnerabilidad;
            return;
        }
    }
}

bool actualizarProyectiles(Partida& partida, float deltaTime)
{
    bool jefeDerrotado = false;
    auto& proyectiles = partida.proyectiles;
    for (Proyectil& proyectil : proyectiles)
    {
        if (!proyectil.activo)
            continue;

        proyectil.tiempoRestante = std::max(0.f, proyectil.tiempoRestante - deltaTime);
        if (proyectil.tiempoRestante == 0.f || tocaPared(proyectil.posicion, partida.tamanoEscenario))
        {
            proyectil.activo = false;
            continue;
        }

        const Vector2 tramo = escalarVector(proyectil.velocidad, deltaTime);
        auto enemigoImpactado = partida.enemigos.end();
        float primerAvance = 2.f;
        for (auto enemigo = partida.enemigos.begin(); enemigo != partida.enemigos.end(); ++enemigo)
        {
            const float avance = avanceHastaImpacto(proyectil.posicion, tramo, *enemigo);
            if (avance <= 1.f && avance < primerAvance)
            {
                primerAvance = avance;
                enemigoImpactado = enemigo;
            }
        }

        if (enemigoImpactado != partida.enemigos.end())
        {
            enemigoImpactado->vidaActual = std::max(0, enemigoImpactado->vidaActual - Proyectil::danio);
            if (enemigoImpactado->vidaActual == 0)
            {
                jefeDerrotado = enemigoImpactado->tipo == TipoEnemigo::Jefe;
                partida.enemigos.erase(enemigoImpactado);
                ++partida.enemigosDerrotados;
            }

            proyectil.activo = false;
            if (jefeDerrotado)
                break;
            continue;
        }

        proyectil.posicion = sumarVectores(proyectil.posicion, tramo);
        proyectil.activo = !tocaPared(proyectil.posicion, partida.tamanoEscenario);
    }

    const auto primerInactivo = std::remove_if(proyectiles.begin(), proyectiles.end(),
        [](const Proyectil& proyectil) { return !proyectil.activo; });
    proyectiles.erase(primerInactivo, proyectiles.end());
    return jefeDerrotado;
}
