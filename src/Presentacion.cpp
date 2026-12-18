#include "Presentacion.h"
#include "Configuracion.h"
#include "DatosPartida.h"
#include "Historial.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <algorithm>
#include <iomanip>
#include <sstream>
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

struct BotonPausa
{
    const char32_t* titulo;
    OpcionPausa opcion;
    float desplazamiento;
};

constexpr BotonPausa opcionesPausa[]{
    {U"Reanudar", OpcionPausa::Reanudar, -110.f},
    {U"Configuración", OpcionPausa::Ajustes, -16.f},
    {U"Reiniciar", OpcionPausa::Reiniciar, 78.f},
    {U"Salir al menú", OpcionPausa::Menu, 172.f}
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
constexpr float alturaSalirDelJuego = 266.f;

struct ControlVolumen
{
    const char32_t* titulo;
    float altura;
    int Configuracion::*valor;
};

constexpr ControlVolumen controlesVolumen[]{
    {U"Música", -90.f, &Configuracion::volumenMusica},
    {U"Efectos", 65.f, &Configuracion::volumenEfectos}
};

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

void oscurecerEscena(sf::RenderWindow& ventana)
{
    const sf::View& vista = ventana.getDefaultView();
    sf::RectangleShape fondo(vista.getSize());
    fondo.setPosition(vista.getCenter() - vista.getSize() / 2.f);
    fondo.setFillColor(sf::Color(14, 10, 21, 160));
    ventana.draw(fondo);
}

void dibujarPausa(sf::RenderWindow& ventana, const sf::Font& fuente)
{
    oscurecerEscena(ventana);
    const auto centro = ventana.getDefaultView().getCenter();
    dibujarTextoCentrado(ventana, fuente, U"Pausa", 72, centro + sf::Vector2f{0.f, -245.f});
    for (const auto& boton : opcionesPausa)
        dibujarBoton(ventana, fuente, boton.titulo, areaBoton(ventana, boton.desplazamiento));
}

void dibujarResultado(sf::RenderWindow& ventana, const sf::Font& fuente, ResultadoPartida resultado,
                     const std::string& nombreJugador, const std::string& mensajeRegistro)
{
    oscurecerEscena(ventana);
    const sf::View& vista = ventana.getDefaultView();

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

bool seleccionoSalirDelJuego(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel)
{
    const auto cursor = ventana.mapPixelToCoords(cursorPixel, ventana.getDefaultView());
    return areaBoton(ventana, alturaSalirDelJuego).contains(cursor);
}

OpcionPausa seleccionarOpcionPausa(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel)
{
    const auto cursor = ventana.mapPixelToCoords(cursorPixel, ventana.getDefaultView());
    for (const auto& boton : opcionesPausa)
    {
        if (areaBoton(ventana, boton.desplazamiento).contains(cursor))
            return boton.opcion;
    }
    return OpcionPausa::Ninguna;
}

namespace
{
void dibujarMarcoMenu(sf::RenderWindow& ventana, const Presentacion& presentacion, Pantalla pantalla,
                      bool desdePausa)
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
        dibujarBoton(ventana, presentacion.fuente, U"Salir del juego", areaBoton(ventana, alturaSalirDelJuego));
    }
    else
    {
        const char32_t* volver = desdePausa ? U"Volver a la pausa" : U"Volver al menú";
        dibujarBoton(ventana, presentacion.fuente, volver, areaBoton(ventana, alturaVolver));
    }
}

std::string formatearDecimal(float valor)
{
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(2) << valor;
    return texto.str();
}
}

void dibujarMenuOPanel(sf::RenderWindow& ventana, const Presentacion& presentacion, Pantalla pantalla,
                      bool desdePausa)
{
    dibujarMarcoMenu(ventana, presentacion, pantalla, desdePausa);
    ventana.display();
}

bool seleccionarVolumen(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel, Configuracion& configuracion)
{
    const auto cursor = ventana.mapPixelToCoords(cursorPixel, ventana.getDefaultView());
    for (const auto& control : controlesVolumen)
    {
        const auto area = areaBoton(ventana, control.altura);
        if (area.contains(cursor))
        {
            const float proporcion = (cursor.x - area.position.x) / area.size.x;
            configuracion.*control.valor = static_cast<int>(proporcion * 100.f + 0.5f);
            return true;
        }
    }
    return false;
}

void dibujarAjustes(sf::RenderWindow& ventana, const Presentacion& presentacion, bool desdePausa,
                    const Configuracion& configuracion, bool errorGuardado)
{
    dibujarMarcoMenu(ventana, presentacion, Pantalla::Ajustes, desdePausa);
    for (const auto& control : controlesVolumen)
    {
        const auto area = areaBoton(ventana, control.altura);
        const int volumen = configuracion.*control.valor;
        const auto centro = area.position + area.size / 2.f;
        dibujarBoton(ventana, presentacion.fuente, U"", area);
        sf::RectangleShape nivel({area.size.x * volumen / 100.f, area.size.y});
        nivel.setPosition(area.position);
        nivel.setFillColor(sf::Color(116, 72, 155));
        ventana.draw(nivel);
        dibujarTextoCentrado(ventana, presentacion.fuente, control.titulo, 30,
                             {centro.x, area.position.y - 24.f});
        dibujarTextoCentrado(ventana, presentacion.fuente, std::to_string(volumen) + " %", 32, centro);
    }
    if (errorGuardado)
        dibujarTextoCentrado(ventana, presentacion.fuente, U"No se pudo guardar configuracion.dat", 26,
                             ventana.getDefaultView().getCenter() + sf::Vector2f{0.f, 183.f});
    ventana.display();
}

void mostrarMejoresPartidas(sf::RenderWindow& ventana, const Presentacion& presentacion,
                            const std::vector<RegistroPartida>& registros, std::size_t pagina, bool historialValido)
{
    dibujarMarcoMenu(ventana, presentacion, Pantalla::MejoresPartidas, false);
    const auto centro = ventana.getDefaultView().getCenter();
    const auto& fuente = presentacion.fuente;
    if (!historialValido || registros.empty())
    {
        dibujarTextoCentrado(ventana, fuente,
                             historialValido ? U"Todavía no hay partidas guardadas." : U"No se pudo leer historial.dat.",
                             32, centro);
    }
    else
    {
        dibujarTextoCentrado(ventana, fuente, U"Posición", 26, centro + sf::Vector2f{-700.f, -165.f});
        dibujarTextoCentrado(ventana, fuente, U"Jugador", 26, centro + sf::Vector2f{-330.f, -165.f});
        dibujarTextoCentrado(ventana, fuente, U"Resultado", 26, centro + sf::Vector2f{230.f, -165.f});
        dibujarTextoCentrado(ventana, fuente, U"Tiempo", 26, centro + sf::Vector2f{580.f, -165.f});
        const std::size_t inicio = pagina * Presentacion::partidasPorPagina;
        const std::size_t fin = std::min(inicio + Presentacion::partidasPorPagina, registros.size());
        float fila = -120.f;
        for (std::size_t i = inicio; i < fin; ++i)
        {
            const auto& registro = registros[i];
            dibujarTextoCentrado(ventana, fuente, std::to_string(i + 1), 25, centro + sf::Vector2f{-700.f, fila});
            dibujarTextoCentrado(ventana, fuente, registro.nombreJugador, 25, centro + sf::Vector2f{-330.f, fila});
            dibujarTextoCentrado(ventana, fuente, registro.resultado == ResultadoPartida::Victoria ? U"Victoria" : U"Derrota",
                                 25, centro + sf::Vector2f{230.f, fila});
            dibujarTextoCentrado(ventana, fuente, formatearDecimal(registro.tiempoSupervivencia) + " s",
                                 25, centro + sf::Vector2f{580.f, fila});
            fila += 40.f;
        }
        if (registros.size() > Presentacion::partidasPorPagina)
        {
            const auto totalPaginas = (registros.size() - 1) / Presentacion::partidasPorPagina + 1;
            const std::string indicador = std::to_string(pagina + 1) + "/" + std::to_string(totalPaginas) +
                                          "  |  Re Pag / Av Pag";
            dibujarTextoCentrado(ventana, fuente, indicador, 24, centro + sf::Vector2f{0.f, 170.f});
        }
    }
    ventana.display();
}

void mostrarEstadisticas(sf::RenderWindow& ventana, const Presentacion& presentacion, const std::string& nombre,
                         const EstadisticasJugador* estadisticas, bool historialValido)
{
    dibujarMarcoMenu(ventana, presentacion, Pantalla::EstadisticasPorJugador, false);
    const auto centro = ventana.getDefaultView().getCenter();
    const auto& fuente = presentacion.fuente;
    if (!historialValido)
    {
        dibujarTextoCentrado(ventana, fuente, U"No se pudo leer historial.dat.", 32, centro);
    }
    else
    {
        dibujarTextoCentrado(ventana, fuente, U"Escribe el nombre registrado y pulsa Enter", 30,
                             centro + sf::Vector2f{0.f, -145.f});
        dibujarTextoCentrado(ventana, fuente, "Nombre: " + nombre + "_", 34, centro + sf::Vector2f{0.f, -90.f});
        if (estadisticas)
        {
            const std::string resumen =
                "Partidas jugadas: " + std::to_string(estadisticas->partidasJugadas) +
                "\nVictorias: " + formatearDecimal(estadisticas->porcentajeVictorias) + " %" +
                "\nTiempo promedio: " + formatearDecimal(estadisticas->tiempoPromedio) + " s";
            dibujarTextoCentrado(ventana, fuente, resumen, 32, centro + sf::Vector2f{0.f, 60.f});
        }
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
    presentacion.perimetroGeneracion.setOutlineColor(sf::Color::Transparent);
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
                   const std::string& nombreJugador, const std::string& mensajeRegistro, bool enPausa)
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
    else if (enPausa)
        dibujarPausa(ventana, presentacion.fuente);

    dibujarIndicadores(ventana, presentacion.fuente, partida);
    ventana.display();
}
