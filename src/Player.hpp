#pragma once
#include "raylib.h"
#include "Map.hpp"

enum class Direccion { IZQUIERDA, DERECHA, ARRIBA, ABAJO };

class Jugador {
public:
    int fila, columna, nivelVelocidad, alcanceExplosion;
    Direccion direccion;
    bool miraDerecha;

    Jugador(int fila, int columna);
    ~Jugador();
    void CargarTextura(const char* ruta);
    void Actualizar(float tiempoTranscurrido, const Mapa& mapa, bool bloqueaBomba);
    void AplicarMejora(TipoMejora tipo);
    void Dibujar(int tamanoCasilla) const;

private:
    Texture2D texturaPersonaje;
    bool hayTextura;
    float esperaMovimiento;
};