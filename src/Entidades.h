#pragma once

#include <SFML/System/Vector2.hpp>
#include <random>

struct Partida;

void actualizarJugador(Partida& partida, sf::Vector2f direccion, float deltaTime);
void actualizarBlancos(Partida& partida, float deltaTime);
void actualizarGeneracion(Partida& partida, float deltaTime, std::mt19937& generador);
