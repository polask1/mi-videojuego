#include "Game.hpp"

// Inicializa el jugador, la bomba y los estados de música, textura y sonido
Juego::Juego()
    : jugador(1, 1),
      hayMusica(false),
      texturaBomba{0},
      hayTexturaBomba(false),
      sonidoExplosion{0},
      haySonidoExplosion(false) {
    bomba = {0, 0, 0.0f, 2, false};
    musicaFondo = {0};
}

// Libera música, sonido de explosión, textura de bomba y dispositivo de audio
Juego::~Juego() {
    if (hayMusica) {
        StopMusicStream(musicaFondo);
        UnloadMusicStream(musicaFondo);
    }
    if (haySonidoExplosion) {
        UnloadSound(sonidoExplosion);
    }
    if (hayTexturaBomba) {
        UnloadTexture(texturaBomba);
    }
    if (IsAudioDeviceReady()) {
        CloseAudioDevice();
    }
}

// Configura la ventana y carga música, sonido de explosión, jugador y imagen de bomba
void Juego::Inicializar() {
    InitWindow(Mapa::COLUMNAS * Mapa::TAMANO_CASILLA, Mapa::FILAS * Mapa::TAMANO_CASILLA, "Bomberman de Helado");
    SetTargetFPS(60);

    InitAudioDevice();
    if (FileExists("assets/audio/audio.mp3")) {
        musicaFondo = LoadMusicStream("assets/audio/audio.mp3");
        musicaFondo.looping = true;
        hayMusica = (musicaFondo.stream.buffer != nullptr);
        if (hayMusica) PlayMusicStream(musicaFondo);
        SetMusicVolume(musicaFondo, 0.25f);
    }

    if (FileExists("assets/audio/debris-crash.mp3")) {
        sonidoExplosion = LoadSound("assets/audio/debris-crash.mp3");
        haySonidoExplosion = (sonidoExplosion.stream.buffer != nullptr);
    }

    mapa.Reiniciar();
    jugador = Jugador(1, 1);
    jugador.CargarTextura("assets/sprites/player.png");

    if (FileExists("assets/sprites/bomb.gif")) {
        texturaBomba = LoadTexture("assets/sprites/bomb.gif");
        hayTexturaBomba = (texturaBomba.id > 0);
    }

    bomba = {0, 0, 0.0f, 2, false};
    explosiones.clear();
}

// Detona la bomba en cruz y reproduce el sonido de explosión
void Juego::DetonarBomba() {
    if (haySonidoExplosion) {
        PlaySound(sonidoExplosion);
    }

    explosiones.push_back({bomba.fila, bomba.columna, 0.35f});
    int direcciones[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int indiceDireccion = 0; indiceDireccion < 4; indiceDireccion++) {
        for (int paso = 1; paso <= bomba.alcance; paso++) {
            int filaTemporal = bomba.fila + direcciones[indiceDireccion][0] * paso;
            int columnaTemporal = bomba.columna + direcciones[indiceDireccion][1] * paso;
            if (filaTemporal < 0 || filaTemporal >= Mapa::FILAS || columnaTemporal < 0 || columnaTemporal >= Mapa::COLUMNAS) break;
            if (mapa.EsParedSolida(filaTemporal, columnaTemporal)) break;
            explosiones.push_back({filaTemporal, columnaTemporal, 0.35f});
            if (mapa.RomperCasilla(filaTemporal, columnaTemporal)) break;
        }
    }
}

// Actualiza música, controles, jugador, temporizador de bomba y explosiones
void Juego::Actualizar(float tiempoTranscurrido) {
    if (hayMusica) {
        UpdateMusicStream(musicaFondo);
    }

    if (IsKeyPressed(KEY_SPACE) && !bomba.activa) {
        bomba = {jugador.fila, jugador.columna, 1.8f, jugador.alcanceExplosion, true};
    }

    bool bloqueaBomba = false;
    if (bomba.activa) {
        int filaTemporal = jugador.fila, columnaTemporal = jugador.columna;
        if (IsKeyDown(KEY_UP)) filaTemporal--;
        else if (IsKeyDown(KEY_DOWN)) filaTemporal++;
        else if (IsKeyDown(KEY_LEFT)) columnaTemporal--;
        else if (IsKeyDown(KEY_RIGHT)) columnaTemporal++;
        bloqueaBomba = (filaTemporal == bomba.fila && columnaTemporal == bomba.columna);
    }

    jugador.Actualizar(tiempoTranscurrido, mapa, bloqueaBomba);

    TipoMejora mejoraRecogida = mapa.RecogerMejoraEn(jugador.fila, jugador.columna);
    if (mejoraRecogida != TipoMejora::NINGUNA) {
        jugador.AplicarMejora(mejoraRecogida);
    }

    if (bomba.activa) {
        bomba.temporizador -= tiempoTranscurrido;
        if (bomba.temporizador <= 0.0f) {
            bomba.activa = false;
            DetonarBomba();
        }
    }

    for (int i = static_cast<int>(explosiones.size()) - 1; i >= 0; i--) {
        explosiones[i].temporizador -= tiempoTranscurrido;
        if (explosiones[i].temporizador <= 0.0f) {
            explosiones.erase(explosiones.begin() + i);
        }
    }
}

// Dibuja mapa, bomba (imagen o círculo), explosiones, jugador y texto informativo
void Juego::Dibujar() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    mapa.Dibujar();

    if (bomba.activa) {
        if (hayTexturaBomba) {
            float x = static_cast<float>(bomba.columna * Mapa::TAMANO_CASILLA);
            float y = static_cast<float>(bomba.fila * Mapa::TAMANO_CASILLA);
            float s = static_cast<float>(Mapa::TAMANO_CASILLA);
            Rectangle rectanguloOrigen = {0.0f, 0.0f, static_cast<float>(texturaBomba.width), static_cast<float>(texturaBomba.height)};
            Rectangle rectanguloDestino = {x + 4.0f, y + 4.0f, s - 8.0f, s - 8.0f};
            DrawTexturePro(texturaBomba, rectanguloOrigen, rectanguloDestino, {0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            int bombaX = bomba.columna * Mapa::TAMANO_CASILLA + Mapa::TAMANO_CASILLA / 2;
            int bombaY = bomba.fila * Mapa::TAMANO_CASILLA + Mapa::TAMANO_CASILLA / 2;
            DrawCircle(bombaX, bombaY, 16, PURPLE);
            DrawCircleLines(bombaX, bombaY, 16, BLACK);
        }
    }

    for (const auto& b : explosiones) {
        DrawRectangle(b.columna * Mapa::TAMANO_CASILLA + 4, b.fila * Mapa::TAMANO_CASILLA + 4,
                      Mapa::TAMANO_CASILLA - 8, Mapa::TAMANO_CASILLA - 8, YELLOW);
    }

    jugador.Dibujar(Mapa::TAMANO_CASILLA);
    DrawText(TextFormat("Flechas: Mover | ESPACIO: Bomba | Velocidad: %d | Alcance: %d",
             jugador.nivelVelocidad, jugador.alcanceExplosion), 10, 10, 15, BLACK);
    EndDrawing();
}

// Bucle principal del juego
void Juego::Ejecutar() {
    Inicializar();
    while (!WindowShouldClose()) {
        Actualizar(GetFrameTime());
        Dibujar();
    }
    CloseWindow();
}