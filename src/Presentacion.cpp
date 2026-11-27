#include "Presentacion.h"
#include "DatosPartida.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <algorithm>
#include <string>

namespace
{
struct OpcionMenu
{
    const char32_t* titulo;
    Pantalla destino;
};

constexpr OpcionMenu opcionesMenu[]{
    {U"Iniciar partida", Pantalla::Partida},
    {U"Ajustes", Pantalla::Ajustes},
    {U"Mejores partidas", Pantalla::MejoresPartidas},
    {U"Estadísticas por jugador", Pantalla::EstadisticasPorJugador}
};

sf::FloatRect areaBoton(const sf::RenderWindow& ventana, float desplazamiento)
{
    const auto centro = ventana.getDefaultView().getCenter();
    return {{centro.x - 270.f, centro.y + desplazamiento}, {540.f, 72.f}};
}

void dibujarTextoCentrado(sf::RenderWindow& ventana, const sf::Font& fuente,
                         const sf::String& contenido, unsigned int tamano, sf::Vector2f centro)
{
    sf::Text texto(fuente, contenido, tamano);
    const auto limites = texto.getLocalBounds();
    texto.setOrigin(limites.position + limites.size / 2.f);
    texto.setPosition(centro);
    ventana.draw(texto);
}

void dibujarBoton(sf::RenderWindow& ventana, const sf::Font& fuente,
                  const char32_t* titulo, const sf::FloatRect& area)
{
    sf::RectangleShape fondo(area.size);
    fondo.setPosition(area.position);
    fondo.setFillColor(sf::Color(64, 46, 84));
    fondo.setOutlineColor(sf::Color(151, 116, 185));
    fondo.setOutlineThickness(2.f);
    ventana.draw(fondo);
    dibujarTextoCentrado(ventana, fuente, titulo, 32, area.position + area.size / 2.f);
}

constexpr float alturaVolver = 230.f;

sf::Vector2f aVectorSFML(Vector2 vector)
{
    return {vector.x, vector.y};
}

sf::Color colorEnemigo(TipoEnemigo tipo)
{
    switch (tipo)
    {
        case TipoEnemigo::Basico:
            return sf::Color::Cyan;
        case TipoEnemigo::Rapido:
            return sf::Color(255, 140, 0);
        case TipoEnemigo::Tanque:
            return sf::Color(65, 105, 225);
        case TipoEnemigo::Minijefe:
            return sf::Color::Magenta;
        case TipoEnemigo::Jefe:
            return sf::Color::Red;
    }

    return sf::Color::White;
}

void dibujarIndicadores(sf::RenderWindow& ventana, const sf::Font& fuente, const Partida& partida)
{
    const std::string indicadores =
        "Vida: " + std::to_string(partida.jugador.vidaActual) +
        "\nTiempo: " + std::to_string(static_cast<int>(partida.tiempoTranscurrido)) + " s" +
        "\nOleada: " + std::to_string(partida.oleadaActual) +
        "\nDerrotados: " + std::to_string(partida.enemigosDerrotados);
    sf::Text texto(fuente, indicadores, 32);
    const auto limites = texto.getLocalBounds();
    texto.setOrigin(limites.position);
    texto.setPosition({24.f, 24.f});
    ventana.draw(texto);
}

void dibujarResultado(sf::RenderWindow& ventana, const sf::Font& fuente, ResultadoPartida resultado,
                     const std::string& nombreJugador, const std::string& mensajeRegistro)
{
    const sf::View& vista = ventana.getDefaultView();
    sf::RectangleShape fondo(vista.getSize());
    fondo.setPosition(vista.getCenter() - vista.getSize() / 2.f);
    fondo.setFillColor(sf::Color(14, 10, 21, 160));
    ventana.draw(fondo);

    const bool victoria = resultado == ResultadoPartida::Victoria;
    sf::Text texto(fuente, victoria ? "VICTORIA" : "DERROTA", 76);
    texto.setStyle(sf::Text::Bold);
    texto.setFillColor(victoria ? sf::Color(130, 240, 170) : sf::Color(255, 110, 120));
    const auto limites = texto.getLocalBounds();
    texto.setOrigin(limites.position + limites.size / 2.f);
    texto.setPosition(vista.getCenter());
    ventana.draw(texto);

    const std::string detalle = mensajeRegistro.empty()
        ? "Escribe tu nombre (sin tildes) y pulsa Enter\nNombre: " + nombreJugador + "_"
        : mensajeRegistro;
    sf::Text registro(fuente, detalle, 32);
    const auto limitesRegistro = registro.getLocalBounds();
    registro.setOrigin({limitesRegistro.position.x + limitesRegistro.size.x / 2.f,
                        limitesRegistro.position.y});
    registro.setPosition(vista.getCenter() + sf::Vector2f{0.f, 65.f});
    ventana.draw(registro);
    dibujarBoton(ventana, fuente, U"Volver al menú", areaBoton(ventana, alturaVolver));
}
}

Pantalla seleccionarPantalla(const sf::RenderWindow& ventana, Pantalla pantalla, sf::Vector2i cursorPixel)
{
    const auto cursor = ventana.mapPixelToCoords(cursorPixel, ventana.getDefaultView());
    if (pantalla == Pantalla::Menu)
    {
        float desplazamiento = -110.f;
        for (const auto& opcion : opcionesMenu)
        {
            if (areaBoton(ventana, desplazamiento).contains(cursor))
                return opcion.destino;
            desplazamiento += 94.f;
        }
    }
    else if (pantalla != Pantalla::Partida && areaBoton(ventana, alturaVolver).contains(cursor))
    {
        return Pantalla::Menu;
    }
    return pantalla;
}

void dibujarMenuOPanel(sf::RenderWindow& ventana, const Presentacion& presentacion, Pantalla pantalla)
{
    ventana.setView(ventana.getDefaultView());
    ventana.clear(sf::Color(25, 20, 35));
    const auto centro = ventana.getDefaultView().getCenter();
    const char32_t* titulo = U"Mahou";
    for (const auto& opcion : opcionesMenu)
    {
        if (pantalla == opcion.destino)
            titulo = opcion.titulo;
    }
    dibujarTextoCentrado(ventana, presentacion.fuente, titulo, 72, centro + sf::Vector2f{0.f, -245.f});
    if (pantalla == Pantalla::Menu)
    {
        float desplazamiento = -110.f;
        for (const auto& opcion : opcionesMenu)
        {
            dibujarBoton(ventana, presentacion.fuente, opcion.titulo, areaBoton(ventana, desplazamiento));
            desplazamiento += 94.f;
        }
    }
    else
    {
        dibujarBoton(ventana, presentacion.fuente, U"Volver al menú", areaBoton(ventana, alturaVolver));
    }
    ventana.display();
}

void actualizarCamara(Presentacion& presentacion, const Partida& partida)
{
    const sf::Vector2f mitadVista = presentacion.camara.getSize() / 2.f;
    const Vector2 posicion = partida.jugador.posicion;
    presentacion.camara.setCenter({
        std::clamp(posicion.x, mitadVista.x, partida.tamanoEscenario.x - mitadVista.x),
        std::clamp(posicion.y, mitadVista.y, partida.tamanoEscenario.y - mitadVista.y)
    });
}

Vector2 convertirCursorAlMundo(const sf::RenderWindow& ventana, const Presentacion& presentacion,
                              sf::Vector2i cursorPixel)
{
    const auto cursor = ventana.mapPixelToCoords(cursorPixel, presentacion.camara);
    return {cursor.x, cursor.y};
}

Presentacion prepararPresentacion(const sf::RenderWindow& ventana, const Partida& partida)
{
    const Jugador& jugador = partida.jugador;
    constexpr float radioGeneracion = Partida::distanciaMinimaGeneracion;
    const float radioIndicador = jugador.radio * 0.3f;
    Presentacion presentacion{
        sf::CircleShape{},
        sf::CircleShape(radioGeneracion, 96),
        sf::CircleShape(jugador.radio),
        sf::CircleShape(radioIndicador),
        sf::CircleShape(Proyectil::radioVisual),
        sf::Font("assets/fonts/Roboto.ttf"),
        ventana.getDefaultView()
    };

    presentacion.perimetroGeneracion.setOrigin({radioGeneracion, radioGeneracion});
    presentacion.perimetroGeneracion.setFillColor(sf::Color::Transparent);
    presentacion.perimetroGeneracion.setOutlineColor(sf::Color::Red);
    presentacion.perimetroGeneracion.setOutlineThickness(2.f);
    presentacion.cuerpo.setOrigin({jugador.radio, jugador.radio});
    presentacion.indicador.setFillColor(sf::Color::Red);
    presentacion.indicador.setOrigin({radioIndicador, radioIndicador});
    presentacion.dibujoProyectil.setOrigin({Proyectil::radioVisual, Proyectil::radioVisual});
    presentacion.dibujoProyectil.setFillColor(sf::Color::Yellow);

    
    const sf::Vector2f tamanoVista = presentacion.camara.getSize();
    const float zoomDeseado = 1.8f;
    const float zoomMaximo = std::min(
    partida.tamanoEscenario.x / tamanoVista.x,
    partida.tamanoEscenario.y / tamanoVista.y
    );

presentacion.camara.zoom(std::min(zoomDeseado, zoomMaximo));
actualizarCamara(presentacion, partida);
return presentacion;
}

void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion,
                   const std::string& nombreJugador, const std::string& mensajeRegistro)
{
    const Jugador& jugador = partida.jugador;
    const sf::Color colorJugador(220, 150, 240);
    const sf::Color colorInvulnerable(80, 220, 100);
    const float distanciaIndicador = jugador.radio * 0.6f;

    presentacion.cuerpo.setPosition(aVectorSFML(jugador.posicion));
    presentacion.cuerpo.setFillColor(jugador.tiempoInvulnerabilidad > 0.f ? colorInvulnerable : colorJugador);
    const Vector2 desplazamientoIndicador = escalarVector(jugador.direccionApuntado, distanciaIndicador);
    const Vector2 posicionIndicador = sumarVectores(jugador.posicion, desplazamientoIndicador);
    presentacion.indicador.setPosition(aVectorSFML(posicionIndicador));
    ventana.clear(sf::Color(25, 20, 35));
    ventana.setView(presentacion.camara);

    sf::RectangleShape borde(aVectorSFML(partida.tamanoEscenario));
    borde.setFillColor(sf::Color::Transparent);
    borde.setOutlineColor(sf::Color(145, 130, 170));
    borde.setOutlineThickness(-4.f);
    ventana.draw(borde);
    presentacion.perimetroGeneracion.setPosition(aVectorSFML(jugador.posicion));
    ventana.draw(presentacion.perimetroGeneracion);

    for (const Enemigo& enemigo : partida.enemigos)
    {
        presentacion.dibujoEnemigo.setFillColor(colorEnemigo(enemigo.tipo));
        presentacion.dibujoEnemigo.setRadius(enemigo.radio);
        presentacion.dibujoEnemigo.setOrigin({enemigo.radio, enemigo.radio});
        presentacion.dibujoEnemigo.setPosition(aVectorSFML(enemigo.posicion));
        ventana.draw(presentacion.dibujoEnemigo);
    }

    ventana.draw(presentacion.cuerpo);
    ventana.draw(presentacion.indicador);
    for (const Proyectil& proyectil : partida.proyectiles)
    {
        presentacion.dibujoProyectil.setPosition(aVectorSFML(proyectil.posicion));
        ventana.draw(presentacion.dibujoProyectil);
    }
    ventana.setView(ventana.getDefaultView());
    if (partida.resultado != ResultadoPartida::EnCurso)
        dibujarResultado(ventana, presentacion.fuente, partida.resultado, nombreJugador, mensajeRegistro);

    dibujarIndicadores(ventana, presentacion.fuente, partida);
    ventana.display();
}
