#pragma once

#include "Vector2.h"

struct Partida;

void crearProyectil(Partida& partida, Vector2 direccionDisparo);
bool actualizarProyectiles(Partida& partida, float deltaTime);
void actualizarDanioContacto(Partida& partida, float deltaTime);
