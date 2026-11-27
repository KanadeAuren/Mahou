#include "ControlJuego.h"
#include "Combate.h"
#include "DatosPartida.h"
#include "Entidades.h"
#include "Entrada.h"
#include "Historial.h"
#include "Presentacion.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <random>

void ejecutarJuego()
{
    sf::RenderWindow ventana(sf::VideoMode({1980, 1080}), "Mahou");
    ventana.setVerticalSyncEnabled(true);

    Partida partida{};
    partida.tamanoEscenario = {26400.f, 14000.f};
    Jugador& jugador = partida.jugador;
    jugador.posicion = dividirVector(partida.tamanoEscenario, 2.f);
    std::mt19937 generador(std::random_device{}());
    Presentacion presentacion = prepararPresentacion(ventana, partida);
    sf::Clock relojFotograma;
    std::string nombreJugador;
    std::string mensajeRegistro;
    Pantalla pantalla = Pantalla::Menu;

    while (ventana.isOpen())
    {
        while (const auto evento = ventana.pollEvent())
        {
            if (evento->is<sf::Event::Closed>())
            {
                ventana.close();
                break;
            }

            if (pantalla == Pantalla::Resultados && mensajeRegistro.empty())
            {
                if (const auto* texto = evento->getIf<sf::Event::TextEntered>())
                    actualizarNombreJugador(nombreJugador, texto->unicode);

                const auto* tecla = evento->getIf<sf::Event::KeyPressed>();
                if (tecla && tecla->code == sf::Keyboard::Key::Enter &&
                    nombreJugador.find_first_not_of(' ') != std::string::npos)
                {
                    const RegistroPartida registro = construirRegistroPartida(nombreJugador, partida);
                    mensajeRegistro = registrarPartida("historial.dat", registro)
                        ? "Partida guardada en historial.dat"
                        : "Error al guardar historial.dat";
                }
            }

            const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>();
            if (!clic || clic->button != sf::Mouse::Button::Left || !ventana.hasFocus())
                continue;

            if (pantalla == Pantalla::Partida)
            {
                const Vector2 cursor = convertirCursorAlMundo(ventana, presentacion, clic->position);
                const Vector2 direccion = obtenerApuntado(jugador, cursor);
                crearProyectil(partida, direccion);
            }
            else
            {
                pantalla = seleccionarPantalla(ventana, pantalla, clic->position);
                if (pantalla == Pantalla::Partida)
                {
                    const Vector2 tamanoEscenario = partida.tamanoEscenario;
                    partida = Partida{};
                    partida.tamanoEscenario = tamanoEscenario;
                    jugador.posicion = dividirVector(tamanoEscenario, 2.f);
                    actualizarCamara(presentacion, partida);
                    nombreJugador.clear();
                    mensajeRegistro.clear();
                    relojFotograma.restart();
                }
            }
        }

        if (!ventana.isOpen())
            break;

        const float deltaTime = relojFotograma.restart().asSeconds();
        if (pantalla == Pantalla::Partida && ventana.hasFocus())
        {
            actualizarOleadas(partida, deltaTime);
            actualizarJugador(partida, obtenerDireccionMovimiento(), deltaTime);
            actualizarCamara(presentacion, partida);
            const Vector2 cursor = convertirCursorAlMundo(ventana, presentacion, sf::Mouse::getPosition(ventana));
            jugador.direccionApuntado = obtenerApuntado(jugador, cursor);
            actualizarEnemigos(partida, deltaTime);
            if (actualizarProyectiles(partida, deltaTime))
            {
                partida.resultado = ResultadoPartida::Victoria;
            }
            else
            {
                actualizarDanioContacto(partida, deltaTime);
                if (jugador.vidaActual == 0)
                    partida.resultado = ResultadoPartida::Derrota;
                else
                    actualizarGeneracion(partida, deltaTime, generador);
            }
            if (partida.resultado != ResultadoPartida::EnCurso)
                pantalla = Pantalla::Resultados;
        }

        if (pantalla == Pantalla::Partida || pantalla == Pantalla::Resultados)
            dibujarPartida(ventana, partida, presentacion, nombreJugador, mensajeRegistro);
        else
            dibujarMenuOPanel(ventana, presentacion, pantalla);
    }
}
