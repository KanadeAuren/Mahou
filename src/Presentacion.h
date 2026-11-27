#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/View.hpp>
#include "Vector2.h"
#include <string>

namespace sf { class RenderWindow; }
struct Jugador;
struct Partida;

struct Presentacion
{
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
void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion,
                   const std::string& nombreJugador, const std::string& mensajeRegistro);
