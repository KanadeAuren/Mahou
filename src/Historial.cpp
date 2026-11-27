#include "Historial.h"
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
