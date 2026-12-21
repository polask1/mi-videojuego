#include "Map.hpp"

Mapa::Mapa() : alternadorMejora(0) {
    Reiniciar();
}

void Mapa::Reiniciar() {
    int mapaInicial[FILAS][COLUMNAS] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,2,3,2,0,0,0,2,3,2,0,0,1},
        {1,0,1,2,1,2,1,0,1,2,1,2,1,0,1},
        {1,2,2,0,0,2,2,3,2,2,0,0,2,2,1},
        {1,3,1,0,1,0,1,2,1,0,1,0,1,3,1},
        {1,2,0,0,2,2,0,0,0,2,2,0,0,2,1},
        {1,3,1,0,1,0,1,2,1,0,1,0,1,3,1},
        {1,2,2,0,0,2,2,3,2,2,0,0,2,2,1},
        {1,0,1,2,1,2,1,0,1,2,1,2,1,0,1},
        {1,0,0,2,3,2,0,0,0,2,3,2,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    for (int fila = 0; fila < FILAS; fila++) {
        for (int columna = 0; columna < COLUMNAS; columna++) {
            cuadricula[fila][columna] = mapaInicial[fila][columna];
        }
    }

    mejorasDisponibles.clear();
    alternadorMejora = 0;
}

bool Mapa::EsTransitable(int fila, int columna) const {
    if (fila < 0 || fila >= FILAS || columna < 0 || columna >= COLUMNAS) return false;
    return cuadricula[fila][columna] == static_cast<int>(TipoCasilla::VACIA);
}

bool Mapa::EsParedSolida(int fila, int columna) const {
    if (fila < 0 || fila >= FILAS || columna < 0 || columna >= COLUMNAS) return true;
    return cuadricula[fila][columna] == static_cast<int>(TipoCasilla::PARED_SOLIDA);
}

bool Mapa::RomperCasilla(int fila, int columna) {
    if (fila < 0 || fila >= FILAS || columna < 0 || columna >= COLUMNAS) return false;

    int valorCasilla = cuadricula[fila][columna];
    if (valorCasilla == static_cast<int>(TipoCasilla::BLOQUE_HIELO)) {
        cuadricula[fila][columna] = static_cast<int>(TipoCasilla::VACIA);
        return true;
    }

    if (valorCasilla == static_cast<int>(TipoCasilla::HIELO_CON_MEJORA)) {
        cuadricula[fila][columna] = static_cast<int>(TipoCasilla::VACIA);
        TipoMejora tipo = (alternadorMejora % 2 == 0) ? TipoMejora::VELOCIDAD : TipoMejora::ALCANCE;
        alternadorMejora++;
        mejorasDisponibles.push_back({fila, columna, tipo, false});
        return true;
    }

    return false;
}

TipoMejora Mapa::RecogerMejoraEn(int fila, int columna) {
    for (auto& mejora : mejorasDisponibles) {
        if (!mejora.recogida && mejora.fila == fila && mejora.columna == columna) {
            mejora.recogida = true;
            return mejora.tipo;
        }
    }
    return TipoMejora::NINGUNA;
}

void Mapa::Dibujar() const {
    for (int fila = 0; fila < FILAS; fila++) {
        for (int columna = 0; columna < COLUMNAS; columna++) {
            int x = columna * TAMANO_CASILLA;
            int y = fila * TAMANO_CASILLA;

            if (cuadricula[fila][columna] == static_cast<int>(TipoCasilla::PARED_SOLIDA)) {
                DrawRectangle(x, y, TAMANO_CASILLA, TAMANO_CASILLA, DARKBROWN);
                DrawRectangleLines(x, y, TAMANO_CASILLA, TAMANO_CASILLA, BLACK);
            } else if (cuadricula[fila][columna] == static_cast<int>(TipoCasilla::BLOQUE_HIELO)) {
                DrawRectangle(x + 2, y + 2, TAMANO_CASILLA - 4, TAMANO_CASILLA - 4, SKYBLUE);
                DrawRectangleLines(x + 2, y + 2, TAMANO_CASILLA - 4, TAMANO_CASILLA - 4, BLUE);
            } else if (cuadricula[fila][columna] == static_cast<int>(TipoCasilla::HIELO_CON_MEJORA)) {
                DrawRectangle(x + 2, y + 2, TAMANO_CASILLA - 4, TAMANO_CASILLA - 4, SKYBLUE);
                DrawRectangleLines(x + 2, y + 2, TAMANO_CASILLA - 4, TAMANO_CASILLA - 4, BLUE);
                DrawCircle(x + TAMANO_CASILLA / 2, y + TAMANO_CASILLA / 2, 5, GOLD);
            } else {
                DrawRectangleLines(x, y, TAMANO_CASILLA, TAMANO_CASILLA, LIGHTGRAY);
            }
        }
    }

    for (const auto& mejora : mejorasDisponibles) {
        if (!mejora.recogida) {
            int centroX = mejora.columna * TAMANO_CASILLA + TAMANO_CASILLA / 2;
            int centroY = mejora.fila * TAMANO_CASILLA + TAMANO_CASILLA / 2;
            Color colorMejora = (mejora.tipo == TipoMejora::VELOCIDAD) ? LIME : ORANGE;
            DrawCircle(centroX, centroY, 12, colorMejora);
            DrawCircleLines(centroX, centroY, 12, BLACK);
        }
    }
}
