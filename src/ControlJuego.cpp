#include "ControlJuego.h"
#include "Audio.h"
#include "Configuracion.h"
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
#include <optional>
#include <random>

namespace
{
constexpr char rutaHistorial[] = "historial.dat";
constexpr char rutaConfiguracion[] = "configuracion.dat";

void cambiarPausa(bool& enPausa, bool nuevoEstado, sf::Clock& relojFotograma)
{
    enPausa = nuevoEstado;
    relojFotograma.restart();
}

void reiniciarPartida(Partida& partida)
{
    const Vector2 tamanoEscenario = partida.tamanoEscenario;
    partida = Partida{};
    partida.tamanoEscenario = tamanoEscenario;
    partida.jugador.posicion = dividirVector(tamanoEscenario, 2.f);
}
}

void ejecutarJuego()
{
    sf::RenderWindow ventana(sf::VideoMode({1980, 1080}), "Mahou");
    ventana.setVerticalSyncEnabled(true);

    Partida partida{};
    partida.tamanoEscenario = {26400.f, 14000.f};
    Jugador& jugador = partida.jugador;
    reiniciarPartida(partida);
    std::mt19937 generador(std::random_device{}());
    Presentacion presentacion = prepararPresentacion(ventana, partida);
    Configuracion configuracion = leerConfiguracion(rutaConfiguracion);
    Audio audio;
    iniciarAudio(audio, configuracion);
    bool errorGuardado = false;
    sf::Clock relojFotograma;
    std::string nombreJugador;
    std::string mensajeRegistro;
    Pantalla pantalla = Pantalla::Menu;
    bool enPausa = false;
    std::vector<RegistroPartida> registros;
    bool historialValido = true;
    std::size_t paginaHistorial = 0;
    std::string nombreConsulta;
    std::optional<EstadisticasJugador> estadisticas;

    while (ventana.isOpen())
    {
        while (const auto evento = ventana.pollEvent())
        {
            const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>();
            const bool clicIzquierdo = clic && clic->button == sf::Mouse::Button::Left && ventana.hasFocus();
            if (evento->is<sf::Event::Closed>() ||
                (pantalla == Pantalla::Menu && clicIzquierdo && seleccionoSalirDelJuego(ventana, clic->position)))
            {
                ventana.close();
                break;
            }

            const auto* teclaLiberada = evento->getIf<sf::Event::KeyReleased>();
            if (pantalla == Pantalla::Partida && ventana.hasFocus() &&
                teclaLiberada && teclaLiberada->code == sf::Keyboard::Key::Escape)
            {
                cambiarPausa(enPausa, !enPausa, relojFotograma);
                continue;
            }

            const auto* tecla = evento->getIf<sf::Event::KeyPressed>();
            if (pantalla == Pantalla::Resultados && mensajeRegistro.empty())
            {
                if (const auto* texto = evento->getIf<sf::Event::TextEntered>())
                    actualizarNombreJugador(nombreJugador, texto->unicode);

                if (tecla && tecla->code == sf::Keyboard::Key::Enter &&
                    nombreJugador.find_first_not_of(' ') != std::string::npos)
                {
                    const RegistroPartida registro = construirRegistroPartida(nombreJugador, partida);
                    mensajeRegistro = registrarPartida(rutaHistorial, registro)
                        ? "Partida guardada en historial.dat"
                        : "Error al guardar historial.dat";
                }
            }
            else if (pantalla == Pantalla::EstadisticasPorJugador && historialValido)
            {
                if (const auto* texto = evento->getIf<sf::Event::TextEntered>())
                {
                    const auto longitudAnterior = nombreConsulta.size();
                    actualizarNombreJugador(nombreConsulta, texto->unicode);
                    if (nombreConsulta.size() != longitudAnterior)
                        estadisticas.reset();
                }
                if (tecla && tecla->code == sf::Keyboard::Key::Enter &&
                    nombreConsulta.find_first_not_of(' ') != std::string::npos)
                    estadisticas = calcularEstadisticas(registros, nombreConsulta);
            }
            else if (pantalla == Pantalla::MejoresPartidas && tecla)
            {
                if (tecla->code == sf::Keyboard::Key::PageUp && paginaHistorial > 0)
                    --paginaHistorial;
                if (tecla->code == sf::Keyboard::Key::PageDown &&
                    (paginaHistorial + 1) * Presentacion::partidasPorPagina < registros.size())
                    ++paginaHistorial;
            }

            if (!clicIzquierdo)
                continue;

            if (pantalla == Pantalla::Ajustes && seleccionarVolumen(ventana, clic->position, configuracion))
            {
                aplicarVolumenes(audio, configuracion);
                errorGuardado = !guardarConfiguracion(rutaConfiguracion, configuracion);
                continue;
            }

            if (pantalla == Pantalla::Partida)
            {
                if (enPausa)
                {
                    switch (seleccionarOpcionPausa(ventana, clic->position))
                    {
                        case OpcionPausa::Reanudar:
                            cambiarPausa(enPausa, false, relojFotograma);
                            break;
                        case OpcionPausa::Ajustes:
                            pantalla = Pantalla::Ajustes;
                            break;
                        case OpcionPausa::Reiniciar:
                            reiniciarPartida(partida);
                            actualizarCamara(presentacion, partida);
                            cambiarPausa(enPausa, false, relojFotograma);
                            break;
                        case OpcionPausa::Menu:
                            enPausa = false;
                            pantalla = Pantalla::Menu;
                            break;
                        case OpcionPausa::Ninguna:
                            break;
                    }
                    continue;
                }
                const Vector2 cursor = convertirCursorAlMundo(ventana, presentacion, clic->position);
                const Vector2 direccion = obtenerApuntado(jugador, cursor);
                crearProyectil(partida, direccion);
                reproducirDisparo(audio);
            }
            else
            {
                const Pantalla anterior = pantalla;
                pantalla = seleccionarPantalla(ventana, pantalla, clic->position);
                if (pantalla == Pantalla::Menu && enPausa)
                {
                    pantalla = Pantalla::Partida;
                    continue;
                }
                if (pantalla == Pantalla::Partida)
                {
                    reiniciarPartida(partida);
                    actualizarCamara(presentacion, partida);
                    nombreJugador.clear();
                    mensajeRegistro.clear();
                    relojFotograma.restart();
                }
                else if (pantalla != anterior && pantalla == Pantalla::MejoresPartidas)
                {
                    historialValido = leerHistorial(rutaHistorial, registros);
                    if (historialValido)
                        registros = ordenarMejoresPartidas(registros);
                    paginaHistorial = 0;
                }
                else if (pantalla != anterior && pantalla == Pantalla::EstadisticasPorJugador)
                {
                    historialValido = leerHistorial(rutaHistorial, registros);
                    nombreConsulta.clear();
                    estadisticas.reset();
                }
            }
        }

        if (!ventana.isOpen())
            break;

        const float deltaTime = relojFotograma.restart().asSeconds();
        if (pantalla == Pantalla::Partida && !enPausa && ventana.hasFocus())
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
            dibujarPartida(ventana, partida, presentacion, nombreJugador, mensajeRegistro, enPausa);
        else if (pantalla == Pantalla::MejoresPartidas)
            mostrarMejoresPartidas(ventana, presentacion, registros, paginaHistorial, historialValido);
        else if (pantalla == Pantalla::EstadisticasPorJugador)
            mostrarEstadisticas(ventana, presentacion, nombreConsulta, estadisticas ? &*estadisticas : nullptr,
                                historialValido);
        else if (pantalla == Pantalla::Ajustes)
            dibujarAjustes(ventana, presentacion, enPausa, configuracion, errorGuardado);
        else
            dibujarMenuOPanel(ventana, presentacion, pantalla, enPausa);
    }
}
