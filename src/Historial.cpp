#include "Historial.h"
#include <cmath>
#include <filesystem>
#include <fstream>

static_assert(sizeof(RegistroPartida) == 48,
              "El registro debe ocupar 48 bytes para mantener el formato del historial");

RegistroPartida construirRegistroPartida(const std::string& nombre, const Partida& partida)
{
    RegistroPartida registro{};
    nombre.copy(registro.nombreJugador, RegistroPartida::capacidadNombre - 1);
    registro.resultado = partida.resultado;
    registro.tiempoSupervivencia = partida.tiempoTranscurrido;
    registro.oleadaAlcanzada = partida.oleadaActual;
    registro.enemigosDerrotados = partida.enemigosDerrotados;
    return registro;
}

bool registrarPartida(const std::string& ruta, const RegistroPartida& registro)
{
    std::ofstream archivo(ruta, std::ios::binary | std::ios::app);
    if (!archivo)
        return false;

    archivo.write((const char*)&registro, sizeof(RegistroPartida));
    archivo.close();
    return !archivo.fail();
}

bool leerHistorial(const std::string& ruta, std::vector<RegistroPartida>& registros)
{
    registros.clear();
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo)
    {
        std::error_code error;
        return !std::filesystem::exists(ruta, error) && !error;
    }

    RegistroPartida registro{};
    while (archivo.read((char*)&registro, sizeof(RegistroPartida)))
    {
        if (registro.nombreJugador[RegistroPartida::capacidadNombre - 1] != '\0' ||
            (registro.resultado != ResultadoPartida::Victoria && registro.resultado != ResultadoPartida::Derrota) ||
            !std::isfinite(registro.tiempoSupervivencia) || registro.tiempoSupervivencia < 0.f)
        {
            registros.clear();
            return false;
        }
        registros.push_back(registro);
    }

    if (archivo.bad() || !archivo.eof() || archivo.gcount() != 0)
    {
        registros.clear();
        return false;
    }
    return true;
}

std::vector<RegistroPartida> ordenarMejoresPartidas(std::vector<RegistroPartida> registros)
{
    for (std::size_t i = 1; i < registros.size(); ++i)
    {
        const RegistroPartida partida = registros[i];
        std::size_t posicion = i;
        while (posicion > 0 && registros[posicion - 1].tiempoSupervivencia < partida.tiempoSupervivencia)
        {
            registros[posicion] = registros[posicion - 1];
            --posicion;
        }
        registros[posicion] = partida;
    }
    return registros;
}

EstadisticasJugador calcularEstadisticas(const std::vector<RegistroPartida>& registros, const std::string& nombre)
{
    EstadisticasJugador estadisticas;
    int victorias = 0;
    double sumaTiempos = 0.0;
    for (const RegistroPartida& registro : registros)
    {
        if (nombre != registro.nombreJugador)
            continue;

        ++estadisticas.partidasJugadas;
        sumaTiempos += registro.tiempoSupervivencia;
        if (registro.resultado == ResultadoPartida::Victoria)
            ++victorias;
    }

    if (estadisticas.partidasJugadas > 0)
    {
        estadisticas.porcentajeVictorias = 100.f * victorias / estadisticas.partidasJugadas;
        estadisticas.tiempoPromedio = sumaTiempos / estadisticas.partidasJugadas;
    }
    return estadisticas;
}
