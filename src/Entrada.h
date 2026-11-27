#pragma once

#include "Vector2.h"

struct Jugador;

Vector2 obtenerDireccionMovimiento();
Vector2 obtenerApuntado(const Jugador& jugador, Vector2 cursor);
