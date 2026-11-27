#pragma once

#include "Vector2.h"
#include <string>

struct Jugador;

Vector2 obtenerDireccionMovimiento();
Vector2 obtenerApuntado(const Jugador& jugador, Vector2 cursor);
void actualizarNombreJugador(std::string& nombre, char32_t caracter);
