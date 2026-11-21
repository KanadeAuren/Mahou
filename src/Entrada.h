#pragma once

#include <SFML/System/Vector2.hpp>

namespace sf { class RenderWindow; }
struct Jugador;

sf::Vector2f obtenerDireccionMovimiento();
sf::Vector2f obtenerApuntado(const sf::RenderWindow& ventana, const Jugador& jugador,
                            sf::Vector2i cursorPixel);
