#include "ControlJuego.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <vector>

namespace
{
struct Jugador
{
    sf::Vector2f posicion;
    sf::Vector2f direccionApuntado{1.f, 0.f};
    float radio = 25.f;
    float velocidad = 1000.f;
};

struct Proyectil
{
    static constexpr float rapidezInicial = 1800.f;
    static constexpr float duracionInicial = 1.5f;
    static constexpr float radioVisual = 8.f;
    static constexpr float radioColision = 8.f;
    static constexpr int danio = 20;

    sf::Vector2f posicion;
    sf::Vector2f velocidad;
    float tiempoRestante = duracionInicial;
    bool activo = true;
};

struct Blanco
{
    sf::Vector2f posicion;
    float radio = 35.f;
    int vidaActual = 50;
};

struct Partida
{
    sf::Vector2f tamanoEscena;
    Jugador jugador;
    Blanco blanco;
    std::vector<Proyectil> proyectiles;
};

bool tocaPared(sf::Vector2f posicion, sf::Vector2f tamanoEscena)
{
    const float radio = Proyectil::radioColision;
    return posicion.x <= radio || posicion.x >= tamanoEscena.x - radio ||
           posicion.y <= radio || posicion.y >= tamanoEscena.y - radio;
}

bool impactaBlanco(sf::Vector2f inicio, sf::Vector2f fin, const Blanco& blanco)
{
    const sf::Vector2f tramo = fin - inicio;
    const float longitudCuadrada = tramo.lengthSquared();
    sf::Vector2f puntoMasCercano = inicio;

    if (longitudCuadrada > 0.f)
    {
        const float avance = (blanco.posicion - inicio).dot(tramo) / longitudCuadrada;
        puntoMasCercano += tramo * std::clamp(avance, 0.f, 1.f);
    }

    const float sumaRadios = Proyectil::radioColision + blanco.radio;
    return (blanco.posicion - puntoMasCercano).lengthSquared() <= sumaRadios * sumaRadios;
}

void actualizarProyectiles(Partida& partida, float deltaTime)
{
    auto& proyectiles = partida.proyectiles;
    for (Proyectil& proyectil : proyectiles)
    {
        if (!proyectil.activo)
            continue;

        proyectil.tiempoRestante = std::max(0.f, proyectil.tiempoRestante - deltaTime);
        if (proyectil.tiempoRestante == 0.f || tocaPared(proyectil.posicion, partida.tamanoEscena))
        {
            proyectil.activo = false;
            continue;
        }

        const sf::Vector2f destino = proyectil.posicion + proyectil.velocidad * deltaTime;
        if (partida.blanco.vidaActual > 0 && impactaBlanco(proyectil.posicion, destino, partida.blanco))
        {
            partida.blanco.vidaActual = std::max(0, partida.blanco.vidaActual - Proyectil::danio);
            proyectil.activo = false;
            continue;
        }

        proyectil.posicion = destino;
        proyectil.activo = !tocaPared(destino, partida.tamanoEscena);
    }

    const auto primerInactivo = std::remove_if(proyectiles.begin(), proyectiles.end(),
        [](const Proyectil& proyectil) { return !proyectil.activo; });
    proyectiles.erase(primerInactivo, proyectiles.end());
}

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
}

void ejecutarJuego()
{
    sf::RenderWindow window(
        sf::VideoMode({1980, 1080}),
        "Mahou"
    );

    window.setVerticalSyncEnabled(true);

    Partida partida{};
    partida.tamanoEscena = window.getDefaultView().getSize();
    Jugador& jugador = partida.jugador;
    jugador.posicion = partida.tamanoEscena / 2.f;
    partida.blanco.posicion = {partida.tamanoEscena.x * 0.75f, jugador.posicion.y};

    sf::CircleShape dibujoBlanco(partida.blanco.radio);
    dibujoBlanco.setOrigin({partida.blanco.radio, partida.blanco.radio});
    dibujoBlanco.setPosition(partida.blanco.posicion);
    dibujoBlanco.setFillColor(sf::Color::Cyan);

    sf::CircleShape cuerpo(jugador.radio);
    cuerpo.setFillColor(sf::Color(220, 150, 240));
    cuerpo.setOrigin({jugador.radio, jugador.radio});

    const float radioIndicador = jugador.radio * 0.3f;
    const float distanciaIndicador = jugador.radio * 0.6f;
    sf::CircleShape indicador(radioIndicador);
    indicador.setFillColor(sf::Color::Red);
    indicador.setOrigin({radioIndicador, radioIndicador});

    sf::CircleShape dibujoProyectil(Proyectil::radioVisual);
    dibujoProyectil.setOrigin({Proyectil::radioVisual, Proyectil::radioVisual});
    dibujoProyectil.setFillColor(sf::Color::Yellow);

    sf::Clock relojFotograma;

    while (window.isOpen())
    {
        // Procesar eventos de la ventana
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                break;
            }

            const auto* clic = event->getIf<sf::Event::MouseButtonPressed>();
            if (clic && clic->button == sf::Mouse::Button::Left && window.hasFocus())
            {
                const sf::Vector2f direccionDisparo = obtenerApuntado(window, jugador, clic->position);
                partida.proyectiles.push_back({jugador.posicion + direccionDisparo * jugador.radio,
                                               direccionDisparo * Proyectil::rapidezInicial});
            }
        }

        if (!window.isOpen())
            break;

        const float deltaTime = relojFotograma.restart().asSeconds();
        if (window.hasFocus())
        {
            const sf::Vector2f direccion = obtenerDireccionMovimiento();
            jugador.posicion += direccion * jugador.velocidad * deltaTime;
            jugador.posicion.x = std::clamp(jugador.posicion.x, jugador.radio,
                                           partida.tamanoEscena.x - jugador.radio);
            jugador.posicion.y = std::clamp(jugador.posicion.y, jugador.radio,
                                           partida.tamanoEscena.y - jugador.radio);
            jugador.direccionApuntado = obtenerApuntado(window, jugador, sf::Mouse::getPosition(window));

            actualizarProyectiles(partida, deltaTime);
        }

        cuerpo.setPosition(jugador.posicion);
        indicador.setPosition(jugador.posicion + jugador.direccionApuntado * distanciaIndicador);
        window.clear(sf::Color(25, 20, 35));
        if (partida.blanco.vidaActual > 0)
            window.draw(dibujoBlanco);
        window.draw(cuerpo);
        window.draw(indicador);
        for (const Proyectil& proyectil : partida.proyectiles)
        {
            dibujoProyectil.setPosition(proyectil.posicion);
            window.draw(dibujoProyectil);
        }
        window.display();
    }
}
