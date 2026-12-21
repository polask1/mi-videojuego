#pragma once
#include "raylib.h"
#include "Map.hpp"
#include "Player.hpp"
#include <vector>

struct EstadoBomba { int fila, columna; float temporizador; int alcance; bool activa; };
struct CasillaExplosion { int fila, columna; float temporizador; };

class Juego {
public:
    Juego();
    ~Juego();
    void Inicializar();
    void Ejecutar();

private:
    Mapa mapa;
    Jugador jugador;
    EstadoBomba bomba;
    std::vector<CasillaExplosion> explosiones;
    Music musicaFondo;
    bool hayMusica;

    Texture2D texturaBomba;
    bool hayTexturaBomba;
    
    Sound sonidoExplosion;
    bool haySonidoExplosion;

    void Actualizar(float tiempoTranscurrido);
    void DetonarBomba();
    void Dibujar();
};