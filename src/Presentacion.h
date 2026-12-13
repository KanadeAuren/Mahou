#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/View.hpp>
#include "Vector2.h"
#include <string>
#include <vector>

namespace sf { class RenderWindow; }
struct Jugador;
struct Partida;
struct RegistroPartida;
struct EstadisticasJugador;
struct Configuracion;
enum class Pantalla;

enum class OpcionPausa { Ninguna, Reanudar, Ajustes, Reiniciar, Menu };

struct Presentacion
{
    static constexpr std::size_t partidasPorPagina = 7;

    sf::CircleShape dibujoEnemigo;
    sf::CircleShape perimetroGeneracion;
    sf::CircleShape cuerpo;
    sf::CircleShape indicador;
    sf::CircleShape dibujoProyectil;
    sf::Font fuente;
    sf::View camara;
};

Presentacion prepararPresentacion(const sf::RenderWindow& ventana, const Partida& partida);
void actualizarCamara(Presentacion& presentacion, const Partida& partida);
Vector2 convertirCursorAlMundo(const sf::RenderWindow& ventana, const Presentacion& presentacion,
                              sf::Vector2i cursorPixel);
Pantalla seleccionarPantalla(const sf::RenderWindow& ventana, Pantalla pantalla, sf::Vector2i cursorPixel);
bool seleccionoSalirDelJuego(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel);
OpcionPausa seleccionarOpcionPausa(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel);
void dibujarMenuOPanel(sf::RenderWindow& ventana, const Presentacion& presentacion, Pantalla pantalla,
                       bool desdePausa);
bool seleccionarVolumen(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel, Configuracion& configuracion);
void dibujarAjustes(sf::RenderWindow& ventana, const Presentacion& presentacion, bool desdePausa,
                    const Configuracion& configuracion, bool errorGuardado);
void mostrarMejoresPartidas(sf::RenderWindow& ventana, const Presentacion& presentacion,
                            const std::vector<RegistroPartida>& registros, std::size_t pagina, bool historialValido);
void mostrarEstadisticas(sf::RenderWindow& ventana, const Presentacion& presentacion, const std::string& nombre,
                         const EstadisticasJugador* estadisticas, bool historialValido);
void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion,
                   const std::string& nombreJugador, const std::string& mensajeRegistro, bool enPausa);
