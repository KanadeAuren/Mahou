#pragma once

#include <SFML/Graphics/CircleShape.hpp>

namespace sf { class RenderWindow; }
struct Jugador;
struct Partida;

struct Presentacion
{
    sf::CircleShape dibujoBlanco;
    sf::CircleShape perimetroGeneracion;
    sf::CircleShape cuerpo;
    sf::CircleShape indicador;
    sf::CircleShape dibujoProyectil;
};

Presentacion prepararPresentacion(const Jugador& jugador);
void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion,
                   bool jugadorEnContacto);
