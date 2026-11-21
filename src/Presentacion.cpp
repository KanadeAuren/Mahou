#include "Presentacion.h"
#include "DatosPartida.h"
#include <SFML/Graphics/RenderWindow.hpp>

Presentacion prepararPresentacion(const Jugador& jugador)
{
    constexpr float radioGeneracion = Partida::distanciaMinimaGeneracion;
    const float radioIndicador = jugador.radio * 0.3f;
    Presentacion presentacion{
        sf::CircleShape(Blanco::radio),
        sf::CircleShape(radioGeneracion, 96),
        sf::CircleShape(jugador.radio),
        sf::CircleShape(radioIndicador),
        sf::CircleShape(Proyectil::radioVisual)
    };

    presentacion.dibujoBlanco.setOrigin({Blanco::radio, Blanco::radio});
    presentacion.dibujoBlanco.setFillColor(sf::Color::Cyan);
    presentacion.perimetroGeneracion.setOrigin({radioGeneracion, radioGeneracion});
    presentacion.perimetroGeneracion.setFillColor(sf::Color::Transparent);
    presentacion.perimetroGeneracion.setOutlineColor(sf::Color::Red);
    presentacion.perimetroGeneracion.setOutlineThickness(2.f);
    presentacion.cuerpo.setOrigin({jugador.radio, jugador.radio});
    presentacion.indicador.setFillColor(sf::Color::Red);
    presentacion.indicador.setOrigin({radioIndicador, radioIndicador});
    presentacion.dibujoProyectil.setOrigin({Proyectil::radioVisual, Proyectil::radioVisual});
    presentacion.dibujoProyectil.setFillColor(sf::Color::Yellow);
    return presentacion;
}

void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion,
                   bool jugadorEnContacto)
{
    const Jugador& jugador = partida.jugador;
    const sf::Color colorJugador(220, 150, 240);
    const sf::Color colorContacto(255, 170, 40);
    const float distanciaIndicador = jugador.radio * 0.6f;

    presentacion.cuerpo.setPosition(jugador.posicion);
    presentacion.cuerpo.setFillColor(jugadorEnContacto ? colorContacto : colorJugador);
    presentacion.indicador.setPosition(jugador.posicion + jugador.direccionApuntado * distanciaIndicador);
    ventana.clear(sf::Color(25, 20, 35));
    presentacion.perimetroGeneracion.setPosition(jugador.posicion);
    ventana.draw(presentacion.perimetroGeneracion);

    for (const Blanco& blanco : partida.blancos)
    {
        presentacion.dibujoBlanco.setPosition(blanco.posicion);
        ventana.draw(presentacion.dibujoBlanco);
    }

    ventana.draw(presentacion.cuerpo);
    ventana.draw(presentacion.indicador);
    for (const Proyectil& proyectil : partida.proyectiles)
    {
        presentacion.dibujoProyectil.setPosition(proyectil.posicion);
        ventana.draw(presentacion.dibujoProyectil);
    }
    ventana.display();
}
