#include "Entrada.h"
#include "DatosPartida.h"
#include "Historial.h"
#include <SFML/Window/Keyboard.hpp>

void actualizarNombreJugador(std::string& nombre, char32_t caracter)
{
    if (caracter == U'\b' && !nombre.empty())
        nombre.pop_back();
    else if (caracter >= U' ' && caracter <= U'~' &&
             nombre.size() < RegistroPartida::capacidadNombre - 1)
        nombre += static_cast<char>(caracter);
}

Vector2 obtenerApuntado(const Jugador& jugador, Vector2 cursor)
{
    const Vector2 diferencia = restarVectores(cursor, jugador.posicion);
    const float distancia = longitud(diferencia);
    if (distancia == 0.f)
        return jugador.direccionApuntado;

    return dividirVector(diferencia, distancia);
}

Vector2 obtenerDireccionMovimiento()
{
    using Tecla = sf::Keyboard::Key;
    Vector2 direccion{};

    if (sf::Keyboard::isKeyPressed(Tecla::W))
        direccion.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::S))
        direccion.y += 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::A))
        direccion.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::D))
        direccion.x += 1.f;

    const float magnitud = longitud(direccion);
    return magnitud > 0.f ? dividirVector(direccion, magnitud) : direccion;
}
