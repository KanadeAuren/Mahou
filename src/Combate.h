#pragma once

#include "Vector2.h"

struct Partida;

void crearProyectil(Partida& partida, Vector2 direccionDisparo);
bool actualizarProyectiles(Partida& partida, float deltaTime);
bool colisionanCirculos(Vector2 centroA, float radioA, Vector2 centroB, float radioB);
void actualizarDanioContacto(Partida& partida, float deltaTime);
