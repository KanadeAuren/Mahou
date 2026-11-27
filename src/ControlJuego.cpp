#include "ControlJuego.h"
#include "Combate.h"
#include "DatosPartida.h"
#include "Entidades.h"
#include "Entrada.h"
#include "Presentacion.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <random>

void ejecutarJuego()
{
    sf::RenderWindow ventana(sf::VideoMode({1980, 1080}), "Mahou");
    ventana.setVerticalSyncEnabled(true);

    Partida partida{};
    partida.tamanoEscena = obtenerTamanoEscena(ventana);
    Jugador& jugador = partida.jugador;
    jugador.posicion = dividirVector(partida.tamanoEscena, 2.f);
    std::mt19937 generador(std::random_device{}());
    Presentacion presentacion = prepararPresentacion(jugador);
    sf::Clock relojFotograma;

    while (ventana.isOpen())
    {
        while (const auto evento = ventana.pollEvent())
        {
            if (evento->is<sf::Event::Closed>())
            {
                ventana.close();
                break;
            }

            const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>();
            if (partida.resultado == ResultadoPartida::EnCurso &&
                clic && clic->button == sf::Mouse::Button::Left && ventana.hasFocus())
            {
                const Vector2 cursor = convertirCursorAlMundo(ventana, clic->position);
                const Vector2 direccion = obtenerApuntado(jugador, cursor);
                crearProyectil(partida, direccion);
            }
        }

        if (!ventana.isOpen())
            break;

        const float deltaTime = relojFotograma.restart().asSeconds();
        if (partida.resultado == ResultadoPartida::EnCurso && ventana.hasFocus())
        {
            actualizarOleadas(partida, deltaTime);
            actualizarJugador(partida, obtenerDireccionMovimiento(), deltaTime);
            const Vector2 cursor = convertirCursorAlMundo(ventana, sf::Mouse::getPosition(ventana));
            jugador.direccionApuntado = obtenerApuntado(jugador, cursor);
            actualizarEnemigos(partida, deltaTime);
            actualizarProyectiles(partida, deltaTime);
            actualizarDanioContacto(partida, deltaTime);
            if (jugador.vidaActual == 0)
                partida.resultado = ResultadoPartida::Derrota;
            else
                actualizarGeneracion(partida, deltaTime, generador);
        }

        dibujarPartida(ventana, partida, presentacion);
    }
}
