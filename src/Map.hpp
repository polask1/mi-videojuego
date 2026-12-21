#pragma once
#include "raylib.h"
#include <vector>

enum class TipoCasilla {
    VACIA = 0,
    PARED_SOLIDA = 1,
    BLOQUE_HIELO = 2,
    HIELO_CON_MEJORA = 3
};
enum class TipoMejora {
    NINGUNA = 0,
    VELOCIDAD = 1,
    ALCANCE = 2
};
struct MejoraDisponible {
    int fila;
    int columna;
    TipoMejora tipo;
    bool recogida;
};
class Mapa {
public:
    static const int FILAS = 11;
    static const int COLUMNAS = 15;
    static const int TAMANO_CASILLA = 48;

    Mapa();

    void Reiniciar();
    bool EsTransitable(int fila, int columna) const;
    bool EsParedSolida(int fila, int columna) const;
    bool RomperCasilla(int fila, int columna);
    TipoMejora RecogerMejoraEn(int fila, int columna);
    void Dibujar() const;

private:
    int cuadricula[FILAS][COLUMNAS];
    std::vector<MejoraDisponible> mejorasDisponibles;
    int alternadorMejora;
};