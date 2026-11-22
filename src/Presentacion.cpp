#include "Presentacion.h"
#include "DatosPartida.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace
{
void dibujarVida(sf::RenderWindow& ventana, int vida)
{
    // Dígitos de siete segmentos para mostrar la vida sin depender de una fuente.
    constexpr unsigned digitos[] = {
        0b0111111, 0b0000110, 0b1011011, 0b1001111, 0b1100110,
        0b1101101, 0b1111101, 0b0000111, 0b1111111, 0b1101111
    };
    constexpr sf::Vector2f posiciones[] = {
        {4.f, 0.f}, {20.f, 4.f}, {20.f, 24.f}, {4.f, 40.f},
        {0.f, 24.f}, {0.f, 4.f}, {4.f, 20.f}
    };
    sf::Vector2f origen{24.f, 24.f};
    sf::RectangleShape segmento;

    for (const char caracter : std::to_string(vida))
    {
        const unsigned mascara = caracter == '-' ? 0b1000000 : digitos[caracter - '0'];
        for (int indice = 0; indice < 7; ++indice)
        {
            if ((mascara & (1u << indice)) == 0)
                continue;

            const bool horizontal = indice == 0 || indice == 3 || indice == 6;
            segmento.setSize(horizontal ? sf::Vector2f{16.f, 4.f} : sf::Vector2f{4.f, 16.f});
            segmento.setPosition(origen + posiciones[indice]);
            ventana.draw(segmento);
        }
        origen.x += 30.f;
    }
}

void dibujarDerrota(sf::RenderWindow& ventana)
{
    const sf::View& vista = ventana.getDefaultView();
    sf::RectangleShape fondo(vista.getSize());
    fondo.setPosition(vista.getCenter() - vista.getSize() / 2.f);
    fondo.setFillColor(sf::Color(14, 10, 21, 160));
    ventana.draw(fondo);

    // Cada fila define los cinco píxeles de una letra de DERROTA.
    constexpr unsigned letras[][7] = {
        {30, 17, 17, 17, 17, 17, 30}, // D
        {31, 16, 16, 30, 16, 16, 31}, // E
        {30, 17, 17, 30, 20, 18, 17}, // R
        {30, 17, 17, 30, 20, 18, 17}, // R
        {14, 17, 17, 17, 17, 17, 14}, // O
        {31, 4, 4, 4, 4, 4, 4},       // T
        {14, 17, 17, 31, 17, 17, 17}  // A
    };
    constexpr float lado = 8.f;
    sf::Vector2f origen = vista.getCenter() - sf::Vector2f{41.f * lado, 7.f * lado} / 2.f;
    sf::RectangleShape pixel({lado, lado});
    pixel.setFillColor(sf::Color(255, 110, 120));
    for (const auto& letra : letras)
    {
        for (int fila = 0; fila < 7; ++fila)
        {
            for (int columna = 0; columna < 5; ++columna)
            {
                if ((letra[fila] & (1u << (4 - columna))) == 0)
                    continue;

                pixel.setPosition(origen + sf::Vector2f{columna * lado, fila * lado});
                ventana.draw(pixel);
            }
        }
        origen.x += 6.f * lado;
    }
}
}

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

void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion)
{
    const Jugador& jugador = partida.jugador;
    const sf::Color colorJugador(220, 150, 240);
    const sf::Color colorInvulnerable(80, 220, 100);
    const float distanciaIndicador = jugador.radio * 0.6f;

    presentacion.cuerpo.setPosition(jugador.posicion);
    presentacion.cuerpo.setFillColor(jugador.tiempoInvulnerabilidad > 0.f ? colorInvulnerable : colorJugador);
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
    if (partida.resultado == ResultadoPartida::Derrota)
        dibujarDerrota(ventana);

    dibujarVida(ventana, jugador.vidaActual);
    ventana.display();
}
