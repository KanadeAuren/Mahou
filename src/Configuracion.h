#pragma once

#include <string>

struct Configuracion
{
    int volumenMusica = 70;
    int volumenEfectos = 70;
};

bool volumenValido(int volumen);
Configuracion leerConfiguracion(const std::string& ruta);
bool guardarConfiguracion(const std::string& ruta, const Configuracion& configuracion);
