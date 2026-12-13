#include "Configuracion.h"
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>

bool volumenValido(int volumen)
{
    return volumen >= 0 && volumen <= 100;
}

Configuracion leerConfiguracion(const std::string& ruta)
{
    Configuracion configuracion;
    std::ifstream archivo(ruta, std::ios::binary);
    std::int32_t volumen = 0;
    if (archivo.read(reinterpret_cast<char*>(&volumen), sizeof(volumen)) && volumenValido(volumen))
        configuracion.volumenMusica = volumen;
    if (archivo.read(reinterpret_cast<char*>(&volumen), sizeof(volumen)) && volumenValido(volumen))
        configuracion.volumenEfectos = volumen;
    return configuracion;
}

bool guardarConfiguracion(const std::string& ruta, const Configuracion& configuracion)
{
    if (!volumenValido(configuracion.volumenMusica) || !volumenValido(configuracion.volumenEfectos))
        return false;

    const std::array<std::int32_t, 2> volumenes{configuracion.volumenMusica, configuracion.volumenEfectos};
    const std::string rutaTemporal = ruta + ".tmp";
    std::ofstream archivo(rutaTemporal, std::ios::binary | std::ios::trunc);
    if (!archivo)
        return false;

    archivo.write(reinterpret_cast<const char*>(volumenes.data()), sizeof(std::int32_t) * volumenes.size());
    archivo.close();
    std::error_code error;
    if (!archivo.fail())
    {
        std::filesystem::rename(rutaTemporal, ruta, error);
        if (!error)
            return true;
    }
    std::filesystem::remove(rutaTemporal, error);
    return false;
}
