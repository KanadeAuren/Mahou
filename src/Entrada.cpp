#include "Entrada.h"
#include "DatosPartida.h"
#include <SFML/Window/Keyboard.hpp>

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
