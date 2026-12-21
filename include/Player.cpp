#include "Player.hpp"

Jugador::Jugador(int fila, int columna)
    : fila(fila), columna(columna), nivelVelocidad(0), alcanceExplosion(2),
      direccion(Direccion::DERECHA), miraDerecha(true), hayTextura(false), esperaMovimiento(0.0f) {
    texturaPersonaje = {0};
}

Jugador::~Jugador() {
    if (hayTextura) UnloadTexture(texturaPersonaje);
}

void Jugador::CargarTextura(const char* ruta) {
    if (hayTextura) { UnloadTexture(texturaPersonaje); hayTextura = false; }
    if (FileExists(ruta)) {
        texturaPersonaje = LoadTexture(ruta);
        hayTextura = (texturaPersonaje.id > 0);
    }
}

void Jugador::Actualizar(float tiempoTranscurrido, const Mapa& mapa, bool bloqueaBomba) {
    if (esperaMovimiento > 0.0f) esperaMovimiento -= tiempoTranscurrido;
    int nuevaFila = fila, nuevaColumna = columna;
    bool mover = false;

    if (IsKeyDown(KEY_UP)) { direccion = Direccion::ARRIBA; nuevaFila--; mover = true; }
    else if (IsKeyDown(KEY_DOWN)) { direccion = Direccion::ABAJO; nuevaFila++; mover = true; }
    else if (IsKeyDown(KEY_LEFT)) { direccion = Direccion::IZQUIERDA; miraDerecha = false; nuevaColumna--; mover = true; }
    else if (IsKeyDown(KEY_RIGHT)) { direccion = Direccion::DERECHA; miraDerecha = true; nuevaColumna++; mover = true; }

    float retrasoMovimiento = 0.16f - (nivelVelocidad * 0.03f);
    if (retrasoMovimiento < 0.06f) retrasoMovimiento = 0.06f;

    bool movimientoBloqueado = (bloqueaBomba && (nuevaFila != fila || nuevaColumna != columna));
    if (mover && esperaMovimiento <= 0.0f && !movimientoBloqueado && mapa.EsTransitable(nuevaFila, nuevaColumna)) {
        fila = nuevaFila; columna = nuevaColumna; esperaMovimiento = retrasoMovimiento;
    }
}

void Jugador::AplicarMejora(TipoMejora tipo) {
    if (tipo == TipoMejora::VELOCIDAD) nivelVelocidad++;
    else if (tipo == TipoMejora::ALCANCE) alcanceExplosion++;
}

void Jugador::Dibujar(int tamanoCasilla) const {
    float x = static_cast<float>(columna * tamanoCasilla);
    float y = static_cast<float>(fila * tamanoCasilla);
    float s = static_cast<float>(tamanoCasilla);

    if (hayTextura) {
        float ancho = miraDerecha ? static_cast<float>(texturaPersonaje.width) : -static_cast<float>(texturaPersonaje.width);
        Rectangle rectanguloOrigen = {0.0f, 0.0f, ancho, static_cast<float>(texturaPersonaje.height)};
        Rectangle rectanguloDestino = {x + 4.0f, y + 4.0f, s - 8.0f, s - 8.0f};
        DrawTexturePro(texturaPersonaje, rectanguloOrigen, rectanguloDestino, {0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        float centroX = x + s * 0.5f, centroY = y + s * 0.5f;
        DrawCircle(static_cast<int>(centroX), static_cast<int>(centroY), s * 0.36f, PINK);
        DrawCircleLines(static_cast<int>(centroX), static_cast<int>(centroY), s * 0.36f, MAROON);
        float desplazamientoX = miraDerecha ? 7.0f : -7.0f;
        DrawCircle(static_cast<int>(centroX + desplazamientoX), static_cast<int>(centroY - 3.0f), 4.0f, BLACK);
    }
}