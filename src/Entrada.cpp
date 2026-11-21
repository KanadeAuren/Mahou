#include "Entrada.h"
#include "DatosPartida.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Keyboard.hpp>

sf::Vector2f obtenerApuntado(const sf::RenderWindow& ventana, const Jugador& jugador,
                            sf::Vector2i cursorPixel)
{
    const sf::Vector2f cursor = ventana.mapPixelToCoords(cursorPixel);
    const sf::Vector2f diferencia = cursor - jugador.posicion;
    if (diferencia == sf::Vector2f{})
        return jugador.direccionApuntado;

    return diferencia.normalized();
}

sf::Vector2f obtenerDireccionMovimiento()
{
    using Tecla = sf::Keyboard::Key;
    sf::Vector2f direccion{};

    if (sf::Keyboard::isKeyPressed(Tecla::W))
        direccion.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::S))
        direccion.y += 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::A))
        direccion.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(Tecla::D))
        direccion.x += 1.f;

    if (direccion != sf::Vector2f{})
        direccion = direccion.normalized();

    return direccion;
}
