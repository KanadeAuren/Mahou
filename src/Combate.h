#pragma once

#include <SFML/System/Vector2.hpp>

struct Partida;

void crearProyectil(Partida& partida, sf::Vector2f direccionDisparo);
void actualizarProyectiles(Partida& partida, float deltaTime);
bool jugadorTocaBlanco(const Partida& partida);
