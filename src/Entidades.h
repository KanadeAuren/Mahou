#pragma once

#include "Vector2.h"
#include <random>

struct Partida;
struct Enemigo;
enum class TipoEnemigo;

Enemigo crearEnemigo(TipoEnemigo tipo, Vector2 posicion);

void actualizarJugador(Partida& partida, Vector2 direccion, float deltaTime);
void actualizarEnemigos(Partida& partida, float deltaTime);
void actualizarOleadas(Partida& partida, float deltaTime);
void actualizarGeneracion(Partida& partida, float deltaTime, std::mt19937& generador);
