#include "ControlJuego.h"
#include <SFML/Graphics.hpp>

void ejecutarJuego()
{
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Mahou"
    );

    window.setVerticalSyncEnabled(true);

    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color(220, 150, 240));
    circle.setPosition({590.f, 310.f});

    while (window.isOpen())
    {
        // Procesar eventos de la ventana
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Dibujar un fotograma
        window.clear(sf::Color(25, 20, 35));
        window.draw(circle);
        window.display();
    }
}