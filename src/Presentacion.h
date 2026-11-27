#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include "Vector2.h"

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
};

Presentacion prepararPresentacion(const Jugador& jugador);
Vector2 obtenerTamanoEscena(const sf::RenderWindow& ventana);
Vector2 convertirCursorAlMundo(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel);
void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion);
