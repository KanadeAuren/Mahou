#pragma once

#include "DatosPartida.h"
#include <cstdint>
#include <string>

struct RegistroPartida
{
    static constexpr std::size_t capacidadNombre = 32;

    char nombreJugador[capacidadNombre]{};
    ResultadoPartida resultado;
    float tiempoSupervivencia;
    std::int32_t oleadaAlcanzada;
    std::int32_t enemigosDerrotados;
};

RegistroPartida construirRegistroPartida(const std::string& nombre, const Partida& partida);
bool registrarPartida(const std::string& ruta, const RegistroPartida& registro);
