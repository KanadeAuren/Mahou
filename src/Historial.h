#pragma once

#include "DatosPartida.h"
#include <cstdint>
#include <string>
#include <vector>

struct RegistroPartida
{
    static constexpr std::size_t capacidadNombre = 32;

    char nombreJugador[capacidadNombre]{};
    ResultadoPartida resultado;
    float tiempoSupervivencia;
    std::int32_t oleadaAlcanzada;
    std::int32_t enemigosDerrotados;
};

struct EstadisticasJugador
{
    int partidasJugadas = 0;
    float porcentajeVictorias = 0.f;
    float tiempoPromedio = 0.f;
};

RegistroPartida construirRegistroPartida(const std::string& nombre, const Partida& partida);
bool registrarPartida(const std::string& ruta, const RegistroPartida& registro);
bool leerHistorial(const std::string& ruta, std::vector<RegistroPartida>& registros);
std::vector<RegistroPartida> ordenarMejoresPartidas(std::vector<RegistroPartida> registros);
EstadisticasJugador calcularEstadisticas(const std::vector<RegistroPartida>& registros, const std::string& nombre);
