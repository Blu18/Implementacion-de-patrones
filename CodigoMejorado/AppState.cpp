// AppState.cpp

//Los metodos de esta clase estaban adjuntos en el main creando una "God Class por lo que se dividio en otra clase

//Cada pantalla es un estado diferente, por lo que la transicion entre estados es mas limpia y mantenible
//
#include "AppState.h"
#include "ReservaFactory.h"
#include <json.hpp>
#include <algorithm>
#include <string.h>

using json = nlohmann::json;


// FUNCIONES (Evita codigo duplicado)
void DrawInputField(const InputField& field, Font font) {
    Color bg = field.isActive ? Color{ 174,174,174,255 } : LIGHTGRAY;
    DrawRectangleRec(field.box, bg);
    DrawRectangleLinesEx(field.box, 1.0f, Color{ 112,112,112,255 });

    if (field.isPassword) {
        for (int i = 0; i < field.length; i++)
            DrawTextEx(font, "*", { field.box.x + 5 + i * 10, field.box.y + 5 },
                20, 1.0f, Color{ 112,112,112,255 });
    }
    else {
        DrawTextEx(font, field.buffer, { field.box.x + 5, field.box.y + 5 },
            20, 1.0f, Color{ 112,112,112,255 });
    }
}

void UpdateInput(InputField& field) {
    if (!field.isActive) return;

    int key = GetCharPressed();
    while (key > 0 && field.length < MAX_INPUT_CHARS) {
        if (key >= 32 && key <= 125) {
            field.buffer[field.length++] = (char)key;
            field.buffer[field.length] = '\0';
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && field.length > 0) {
        field.buffer[--field.length] = '\0';
    }
}

bool DrawButton(const Button& btn, Font font, Color base, Color hover, Color textColor) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), btn.box);
    DrawRectangleRounded(btn.box, 10, 5, hovered ? hover : base);
    DrawTextEx(font, btn.text.c_str(), { btn.box.x + 5, btn.box.y + 4 }, 20, 1.0f, textColor);
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

std::vector<Paquete> LoadPaquetes(const std::string& filename) {
    std::vector<Paquete> paquetes;
    std::ifstream archivo(filename);
    if (!archivo.is_open()) return paquetes;
    nlohmann::json j;
    archivo >> j;
    for (auto& p : j)
        paquetes.push_back(Paquete().from_json(p));
    return paquetes;
}

void GuardarReservaPaquete(const std::string& correoUsuario, const Paquete& paquete) {
    // Usar Factory para crear la reserva
    auto reserva = ReservaFactory::crearReservaPaquete(correoUsuario, paquete);

    // Usar Factory para guardarla
    ReservaFactory::guardarReserva(
        ReservaFactory::TipoReserva::PAQUETE,
        correoUsuario,
        reserva
    );
}

void GuardarReservaHotel(const std::string& correoUsuario, const Hotel& hotel,
    const std::string& fecha, int dias) {
    auto reserva = ReservaFactory::crearReservaHotel(correoUsuario, hotel, fecha, dias);
    ReservaFactory::guardarReserva(
        ReservaFactory::TipoReserva::HOTEL,
        correoUsuario,
        reserva
    );
}

void GuardarReservaVuelo(const std::string& correoUsuario, const Vuelo& vuelo) {
    auto reserva = ReservaFactory::crearReservaVuelo(correoUsuario, vuelo);
    ReservaFactory::guardarReserva(
        ReservaFactory::TipoReserva::VUELO,
        correoUsuario,
        reserva
    );
}

bool DrawPaqueteCard(const Paquete& p, const Rectangle& rect, Font font) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hovered ? GRAY : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 2, BLACK);
    std::string texto = TextFormat("Destino: %s | Hotel: %s | Total: $%.2f",
        p.getVuelo().getDestino().c_str(),
        p.getHotel().getNombre().c_str(),
        p.getPrecioTotal());
    DrawTextEx(font, texto.c_str(), { rect.x + 10, rect.y + 10 }, 18, 1.0f, BLACK);
    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void DrawConfirmacion(Font font, Texture2D fondo, int screenWidth, int screenHeight) {
    ClearBackground(WHITE);
    DrawTexture(fondo, 0, 0, WHITE);
    std::string msg = "Reserva realizada con exito!";
    DrawTextEx(font, msg.c_str(),
        { screenWidth / 2.0f - MeasureTextEx(font, msg.c_str(), 30, 1).x / 2,
         screenHeight / 2.0f - 15 },
        30, 1, GREEN);
}

std::vector<Hotel> LoadHoteles(const std::string& filename) {
    std::vector<Hotel> hoteles;
    std::ifstream archivo(filename);
    if (!archivo.is_open()) return hoteles;
    nlohmann::json j;
    archivo >> j;
    for (const auto& h : j)
        hoteles.push_back(Hotel().from_json(h.at("hotel")));
    return hoteles;
}

bool DrawHotelCard(const Hotel& h, const Rectangle& rect, Font font) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hovered ? GRAY : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 2, BLACK);
    std::string info = TextFormat("Hotel: %s | Ciudad: %s | Precio: $%.2f",
        h.getNombre().c_str(), h.getCiudad().c_str(), h.getPrecioPorNoche());
    DrawTextEx(font, info.c_str(), { rect.x + 10, rect.y + 10 }, 18, 1.0f, BLACK);
    return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

float clampFloat(float value, float minVal, float maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

Rectangle MakeButtonRectCentered(float centerX, float y, Font font, const char* text,
    int fontSize = 20, float paddingX = 10.0f, float paddingY = 5.0f) {
    Vector2 m = MeasureTextEx(font, text, fontSize, 1.0f);
    return Rectangle{ centerX - (m.x / 2.0f) - paddingX, y, m.x + paddingX * 2.0f, m.y + paddingY };
}

// SINGLETON - AppContext
AppContext* AppContext::instance = nullptr;

AppContext::AppContext() : currentState(nullptr) {
    InitWindow(screenWidth, screenHeight, "Agencia de Viajes - FlyNow");
    font = LoadFontEx("assets/font/Roboto-Medium.ttf", 40, NULL, 0);
    fondos[0] = LoadTexture("assets/imagenes/fondoLogo.jpg");
    fondos[1] = LoadTexture("assets/imagenes/fondo.jpg");
    fondos[2] = LoadTexture("assets/imagenes/fondoSinLogo.jpg");
    fondos[3] = LoadTexture("assets/imagenes/fondoLogoAvion.jpg");
    SetTargetFPS(60);
}

AppContext* AppContext::getInstance() {
    if (instance == nullptr) {
        instance = new AppContext();
    }
    return instance;
}

void AppContext::destroy() {
    if (instance != nullptr) {
        delete instance;
        instance = nullptr;
    }
}

void AppContext::changeState(AppState* newState) {
    if (currentState != nullptr) {
        currentState->exit(this);
        delete currentState;
    }
    currentState = newState;
    if (currentState != nullptr) {
        currentState->enter(this);
    }
}

void AppContext::update() {
    if (currentState != nullptr) {
        AppState* nextState = currentState->update(this);
        if (nextState != currentState) {
            changeState(nextState);
        }
    }
}

void AppContext::render() {
    BeginDrawing();
    if (currentState != nullptr) {
        currentState->render(this);
    }
    EndDrawing();
}

AppContext::~AppContext() {
    if (currentState != nullptr) {
        delete currentState;
    }
    for (int i = 0; i < 4; i++) {
        UnloadTexture(fondos[i]);
    }
    UnloadFont(font);
    CloseWindow();
}

// ===============================================
// LoginState
// ===============================================
LoginState::LoginState() : initialized(false) {}

void LoginState::enter(AppContext* context) {
    if (!initialized) {
        const float boxWidth = 250;
        float centerX = context->screenWidth / 2.0f - boxWidth / 2.0f;

        emailField = { {centerX, 170, boxWidth, 30}, {}, 0, true, false };
        passField = { {centerX, 225, boxWidth, 30}, {}, 0, false, true };

        Font font = context->getFont();
        Vector2 loginSize = MeasureTextEx(font, "Iniciar sesion", 20, 1);
        Vector2 registerSize = MeasureTextEx(font, "Crear cuenta", 20, 1);

        loginBtn = {
            {centerX + boxWidth - loginSize.x - 10, 300, loginSize.x + 15, loginSize.y + 10},
            "Iniciar sesion"
        };
        registerBtn = {
            {centerX, 300, registerSize.x + 15, registerSize.y + 10},
            "Crear cuenta"
        };

        initialized = true;
    }
}

AppState* LoginState::update(AppContext* context) {
    if (IsKeyPressed(KEY_TAB)) {
        emailField.isActive = !emailField.isActive;
        passField.isActive = !passField.isActive;
    }

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, emailField.box)) {
            emailField.isActive = true;
            passField.isActive = false;
        }
        else if (CheckCollisionPointRec(mouse, passField.box)) {
            passField.isActive = true;
            emailField.isActive = false;
        }
    }

    UpdateInput(emailField);
    UpdateInput(passField);

    Usuario& usuario = context->getUsuario();

    if (IsKeyPressed(KEY_ENTER)) {
        if (usuario.verificarCredenciales(emailField.buffer, passField.buffer, usuario)) {
            if (usuario.getTipo() == "usuario")
                return new MenuUsuarioState();
            else
                return new MenuAdminState();
        }
    }

    Font font = context->getFont();
    if (DrawButton(loginBtn, font, AZUL, Color{ 15,36,137,255 }, WHITE)) {
        if (usuario.verificarCredenciales(emailField.buffer, passField.buffer, usuario)) {
            if (usuario.getTipo() == "usuario")
                return new MenuUsuarioState();
            else
                return new MenuAdminState();
        }
    }

    if (DrawButton(registerBtn, font, WHITE, LIGHTGRAY, AZUL)) {
        return new RegistroState();
    }

    return this;
}

void LoginState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(1);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    const float boxWidth = 250;
    float centerX = context->screenWidth / 2.0f - boxWidth / 2.0f;
    float frameHeight = 310; 

    DrawRectangleRounded({ centerX - 15, 30, boxWidth + 30, frameHeight }, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx({ centerX - 15, 30, boxWidth + 30, frameHeight }, 0.15f, 1, 2, AZUL);

    DrawTextEx(font, "Inicio de Sesion",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Inicio de Sesion", 40, 1).x / 2, 50 },
        40, 1, AZUL);

    DrawTextEx(font, "Correo:", { emailField.box.x, 150 }, 20, 1, Color{ 65,64,64,255 });
    DrawTextEx(font, "Contrasena:", { passField.box.x, 205 }, 20, 1, Color{ 65,64,64,255 });

    DrawInputField(emailField, font);
    DrawInputField(passField, font);

    bool hoverRegister = CheckCollisionPointRec(GetMousePosition(), registerBtn.box);
    DrawRectangleRounded(registerBtn.box, 10, 5, hoverRegister ? LIGHTGRAY : WHITE);
    DrawRectangleLinesEx(registerBtn.box, 2, AZUL);
    DrawTextEx(font, registerBtn.text.c_str(),
        { registerBtn.box.x + 5, registerBtn.box.y + 4 }, 20, 1.0f, AZUL);

    bool hoverLogin = CheckCollisionPointRec(GetMousePosition(), loginBtn.box);
    DrawRectangleRounded(loginBtn.box, 10, 5, hoverLogin ? Color{ 15,36,137,255 } : AZUL);
    DrawTextEx(font, loginBtn.text.c_str(),
        { loginBtn.box.x + 5, loginBtn.box.y + 4 }, 20, 1.0f, WHITE);
}

// ===============================================
// RegistroState
// ===============================================
RegistroState::RegistroState() : registroExitoso(false), initialized(false) {}

void RegistroState::enter(AppContext* context) {
    if (!initialized) {
        nombreField = { {context->screenWidth / 2 - 150, 140, 300, 30}, "", 0, true, false };
        correoField = { {context->screenWidth / 2 - 150, 195, 300, 30}, "", 0, false, false };
        passField = { {context->screenWidth / 2 - 150, 255, 300, 30}, "", 0, false, true };
        tipoField = { {context->screenWidth / 2 - 150, 310, 180, 30}, "usuario", 7, false, false };

        Font font = context->getFont();
        btnRegistrar = {
            { nombreField.box.x + nombreField.box.width - MeasureTextEx(font,"Crear cuenta",20,1).x - 20,
              tipoField.box.y + tipoField.box.height + 15,
              MeasureTextEx(font,"Crear cuenta",20,1).x + 20,
              MeasureTextEx(font,"Crear cuenta",20,1).y + 10 },
            "Crear cuenta"
        };
        btnRegresar = {
            { 10, context->screenHeight - 35,
              MeasureTextEx(font,"<- Regresar",20,1).x + 15,
              MeasureTextEx(font,"<- Regresar",20,1).y + 10 },
            "<- Regresar"
        };
        initialized = true;
    }
}

AppState* RegistroState::update(AppContext* context) {
    Font font = context->getFont();

    if (CheckCollisionPointRec(GetMousePosition(), tipoField.box) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (strcmp(tipoField.buffer, "usuario") == 0)
            strcpy_s(tipoField.buffer, "admin");
        else
            strcpy_s(tipoField.buffer, "usuario");
        tipoField.length = strlen(tipoField.buffer);
    }

    if (IsKeyPressed(KEY_TAB)) {
        if (nombreField.isActive) {
            nombreField.isActive = false;
            correoField.isActive = true;
        }
        else if (correoField.isActive) {
            correoField.isActive = false;
            passField.isActive = true;
        }
        else if (passField.isActive) {
            passField.isActive = false;
            nombreField.isActive = true;
        }
    }

    UpdateInput(nombreField);
    UpdateInput(correoField);
    UpdateInput(passField);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        nombreField.isActive = CheckCollisionPointRec(GetMousePosition(), nombreField.box);
        correoField.isActive = CheckCollisionPointRec(GetMousePosition(), correoField.box);
        passField.isActive = CheckCollisionPointRec(GetMousePosition(), passField.box);
    }

    if (DrawButton(btnRegresar, font, RED, Color{ 190,0,0,255 }, WHITE))
        return new LoginState();

    if (DrawButton(btnRegistrar, font, AZUL, Color{ 15,36,137,255 }, WHITE))
    {
        json nuevoUsuario = {
            {"nombre", nombreField.buffer},
            {"correo", correoField.buffer},
            {"contrasena", passField.buffer},
            {"tipo", tipoField.buffer}
        };
        json usuarios = json::array();
        std::ifstream in("datos/usuarios.json");
        if (in.is_open()) {
            in >> usuarios;
            in.close();
        }
        usuarios.push_back(nuevoUsuario);
        std::ofstream out("datos/usuarios.json");
        out << usuarios.dump(4);
        registroExitoso = true;
    }

    if (registroExitoso) {
        return new LoginState();
    }

    return this;
}

void RegistroState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(1);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawRectangleRounded(
        { context->screenWidth / 2.0f - 165, 30, 330, btnRegistrar.box.y + btnRegistrar.box.height + 15 },
        0.15f, 4, WHITE
    );
    DrawRectangleRoundedLinesEx(
        { context->screenWidth / 2.0f - 165, 30, 330, btnRegistrar.box.y + btnRegistrar.box.height + 15 },
        0.15f, 4, 2, AZUL
    );

    DrawTextEx(font, "Registro de Usuario",
        { context->screenWidth / 2.0f - MeasureTextEx(font,"Registro de Usuario",40,1).x / 2, 40 },
        40, 1, AZUL);

    DrawTextEx(font, "Nombre:", { nombreField.box.x, 120 }, 20, 1, DARKGRAY);
    DrawInputField(nombreField, font);

    DrawTextEx(font, "Correo:", { correoField.box.x, 175 }, 20, 1, DARKGRAY);
    DrawInputField(correoField, font);

    DrawTextEx(font, "Contrasena:", { passField.box.x, 230 }, 20, 1, DARKGRAY);
    DrawInputField(passField, font);

    DrawTextEx(font, "Tipo (usuario/admin):", { tipoField.box.x, 290 }, 20, 1, DARKGRAY);
    DrawInputField(tipoField, font);

    if (registroExitoso) {
        DrawText("Registro exitoso!", 300, 400, 20, GREEN);
    }

    bool hoverRegresar = CheckCollisionPointRec(GetMousePosition(), btnRegresar.box);
    DrawRectangleRounded(btnRegresar.box, 10, 5, hoverRegresar ? Color{ 190,0,0,255 } : RED);
    DrawTextEx(font, btnRegresar.text.c_str(),
        { btnRegresar.box.x + 5, btnRegresar.box.y + 5 },
        20, 1.0f, WHITE);

    bool hoverRegistrar = CheckCollisionPointRec(GetMousePosition(), btnRegistrar.box);
    DrawRectangleRounded(btnRegistrar.box, 10, 5,
        hoverRegistrar ? Color{ 15,36,137,255 } : AZUL);
    DrawTextEx(font, btnRegistrar.text.c_str(),
        { btnRegistrar.box.x + 5, btnRegistrar.box.y + 5 },
        20, 1.0f, WHITE);

    // Mensaje de éxito
    if (registroExitoso) {
        DrawText("Registro exitoso!", 300, 400, 20, GREEN);
    }
}

// ===============================================
// MenuUsuarioState
// ===============================================

AppState* MenuUsuarioState::update(AppContext* context) {
    Vector2 mousePos = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        float centerX = context->screenWidth / 2 - 100;

        // Verificar click en cada botón
        if (CheckCollisionPointRec(mousePos, { centerX, 120, 200, 50 }))
            return new VerPaquetesState(context->getUsuario().getCorreo());

        if (CheckCollisionPointRec(mousePos, { centerX, 190, 200, 50 }))
            return new VerHotelesState(context->getUsuario().getCorreo());

        if (CheckCollisionPointRec(mousePos, { centerX, 260, 200, 50 }))
            return new VerVuelosState(context->getUsuario().getCorreo());

        if (CheckCollisionPointRec(mousePos, { centerX, 330, 200, 50 }))
            return new VerReservasState(context->getUsuario().getCorreo());

        if (CheckCollisionPointRec(mousePos, { centerX, 400, 200, 50 }))
            return new LoginState();
    }

    return this;
}

void MenuUsuarioState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(3);
    Usuario& usuario = context->getUsuario();
    Vector2 mousePos = GetMousePosition();

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    // Título
    DrawTextEx(font, "Menu Principal",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Menu Principal", 40, 1).x / 2, 50 },
        40, 1, AZUL);

    // Mensaje de bienvenida
    DrawTextEx(font, ("Bienvenido, " + usuario.getNombre()).c_str(),
        { 20, 10 }, 20, 1, DARKBLUE);

    // Coordenadas base
    float centerX = context->screenWidth / 2 - 100;
    const float btnWidth = 200;
    const float btnHeight = 50;

    // BOTÓN 1: Ver Paquetes
    {
        Rectangle box = { centerX, 120, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        DrawRectangleRounded(box, 0.15f, 5, hovered ? LIGHTGRAY : WHITE);
        DrawRectangleRoundedLinesEx(box, 0.15f, 5, 2, AZUL);

        const char* text = "Ver Paquetes";
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text, { box.x + box.width / 2 - textWidth / 2, box.y + 15 }, 20, 1, AZUL);
    }

    // BOTÓN 2: Ver Hoteles
    {
        Rectangle box = { centerX, 190, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        DrawRectangleRounded(box, 0.15f, 5, hovered ? LIGHTGRAY : WHITE);
        DrawRectangleRoundedLinesEx(box, 0.15f, 5, 2, AZUL);

        const char* text = "Ver Hoteles";
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text, { box.x + box.width / 2 - textWidth / 2, box.y + 15 }, 20, 1, AZUL);
    }

    // BOTÓN 3: Ver Vuelos
    {
        Rectangle box = { centerX, 260, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        DrawRectangleRounded(box, 0.15f, 5, hovered ? LIGHTGRAY : WHITE);
        DrawRectangleRoundedLinesEx(box, 0.15f, 5, 2, AZUL);

        const char* text = "Ver Vuelos";
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text, { box.x + box.width / 2 - textWidth / 2, box.y + 15 }, 20, 1, AZUL);
    }

    // BOTÓN 4: Mis Reservas
    {
        Rectangle box = { centerX, 330, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        DrawRectangleRounded(box, 0.15f, 5, hovered ? LIGHTGRAY : WHITE);
        DrawRectangleRoundedLinesEx(box, 0.15f, 5, 2, AZUL);

        const char* text = "Mis Reservas";
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text, { box.x + box.width / 2 - textWidth / 2, box.y + 15 }, 20, 1, AZUL);
    }

    // BOTÓN 5: Cerrar Sesión (ROJO)
    {
        Rectangle box = { centerX, 400, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        DrawRectangleRounded(box, 0.15f, 5, hovered ? LIGHTGRAY : WHITE);
        DrawRectangleRoundedLinesEx(box, 0.15f, 5, 2, ROJO);

        const char* text = "Cerrar sesión";
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text, { box.x + box.width / 2 - textWidth / 2, box.y + 15 }, 20, 1, ROJO);
    }
}

// MenuAdminState
AppState* MenuAdminState::update(AppContext* context) {
    Vector2 mousePos = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        const float btnWidth = 200;
        const float btnHeight = 50;
        const float xCenter = context->screenWidth / 2.0f - btnWidth / 2;

        // Verificar click en cada botón
        if (CheckCollisionPointRec(mousePos, { xCenter, 130, btnWidth, btnHeight }))
            return new VerPaquetesState(context->getUsuario().getCorreo());

        if (CheckCollisionPointRec(mousePos, { xCenter, 200, btnWidth, btnHeight }))
            return new AgregarPaqueteState();

        if (CheckCollisionPointRec(mousePos, { xCenter, 270, btnWidth, btnHeight }))
            return new AgregarHotelState();

        if (CheckCollisionPointRec(mousePos, { xCenter, 340, btnWidth, btnHeight }))
            return new AgregarVueloState();

        if (CheckCollisionPointRec(mousePos, { xCenter, 410, btnWidth, btnHeight }))
            return new LoginState();
    }

    return this;
}

void MenuAdminState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(3);
    Usuario& admin = context->getUsuario();
    Vector2 mousePos = GetMousePosition();

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    // Mensaje de bienvenida
    DrawTextEx(font, TextFormat("Bienvenido, %s (ADMIN)", admin.getNombre().c_str()),
        { 20, 20 }, 20, 1.0f, DARKBLUE);

    // Título
    DrawTextEx(font, "Menu del Administrador",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Menu del Administrador", 40, 1).x / 2, 80 },
        40, 1.0f, AZUL);

    // Función helper local para dibujar botones
    auto DrawAdminButton = [&](float y, const char* text, Color bgColor, Color textColor) {
        const float btnWidth = 200;
        const float btnHeight = 50;
        const float xCenter = context->screenWidth / 2.0f - btnWidth / 2;

        Rectangle box = { xCenter, y, btnWidth, btnHeight };
        bool hovered = CheckCollisionPointRec(mousePos, box);

        // Botones azules tienen fondo blanco con borde
        if (bgColor.r == WHITE.r && bgColor.g == WHITE.g && bgColor.b == WHITE.b) {
            DrawRectangleRounded(box, 0.2f, 5, hovered ? LIGHTGRAY : WHITE);
            DrawRectangleRoundedLinesEx(box, 0.2f, 5, 2, textColor);
        }
        // Botón rojo tiene fondo sólido
        else {
            DrawRectangleRounded(box, 0.2f, 5, hovered ? Color{ 190,0,0,255 } : bgColor);
        }

        // Texto centrado
        float textWidth = MeasureTextEx(font, text, 20, 1).x;
        DrawTextEx(font, text,
            { box.x + box.width / 2 - textWidth / 2, box.y + (box.height - 20) / 2 },
            20, 1, textColor);
        };

    // Dibujar todos los botones
    DrawAdminButton(130, "Ver paquetes", WHITE, AZUL);
    DrawAdminButton(200, "Agregar paquete", WHITE, AZUL);
    DrawAdminButton(270, "Agregar hotel", WHITE, AZUL);
    DrawAdminButton(340, "Agregar vuelo", WHITE, AZUL);
    DrawAdminButton(410, "Cerrar sesion", ROJO, WHITE);
}

// VerPaquetesState
VerPaquetesState::VerPaquetesState(const std::string& correo)
    : correoUsuario(correo), offsetY(0.0f), scrollSpeed(10.0f),
    mostrarConfirmacion(false), confirmFrames(120), initialized(false) {
}

void VerPaquetesState::enter(AppContext* context) {
    if (!initialized) {
        paquetes = LoadPaquetes("datos/paquetes.json");
        Font font = context->getFont();
        regresarBtn = {
            10,
            context->screenHeight - 40,
            MeasureTextEx(font, "<- Regresar", 20, 1).x + 15,
            30
        };
        cuadroFondo = { 80, 70, 640, 350 };
        initialized = true;
    }
}

AppState* VerPaquetesState::update(AppContext* context) {
    Font font = context->getFont();

    float maxOffset = std::max(0.0f, paquetes.size() * 100.0f - cuadroFondo.height);
    offsetY -= GetMouseWheelMove() * scrollSpeed;
    if (IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
    if (IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
    if (offsetY < 0) offsetY = 0;
    if (offsetY > maxOffset) offsetY = maxOffset;

    if (mostrarConfirmacion) {
        confirmFrames--;
        if (confirmFrames <= 0) {
            mostrarConfirmacion = false;
            confirmFrames = 120;
        }
        return this;
    }

    float yBase = cuadroFondo.y + 30;
    for (int i = 0; i < paquetes.size(); i++) {
        Rectangle card = {
            cuadroFondo.x + 15,
            yBase + i * 100 - offsetY,
            cuadroFondo.width - 30,
            80
        };

        if (card.y + card.height < cuadroFondo.y || card.y > cuadroFondo.y + cuadroFondo.height)
            continue;

        if (DrawPaqueteCard(paquetes[i], card, font)) {
            GuardarReservaPaquete(correoUsuario, paquetes[i]);

            mostrarConfirmacion = true;
            confirmFrames = 120;
        }
    }

    bool hoverRegresar = CheckCollisionPointRec(GetMousePosition(), regresarBtn);
    if (hoverRegresar && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Usuario& user = context->getUsuario();
        if (user.getTipo() == "usuario")
            return new MenuUsuarioState();
        else
            return new MenuAdminState();
    }

    return this;
}

void VerPaquetesState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);

    if (mostrarConfirmacion) {
        DrawConfirmacion(font, fondo, context->screenWidth, context->screenHeight);
        return;
    }

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawTextEx(font, "Selecciona un paquete para reservar",
        { context->screenWidth / 2.0f - MeasureTextEx(font,
          "Selecciona un paquete para reservar", 30, 1).x / 2, 20 },
        30, 1, DARKGRAY);

    DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);

    BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
    float yBase = cuadroFondo.y + 30;
    for (int i = 0; i < paquetes.size(); i++) {
        Rectangle card = {
            cuadroFondo.x + 15,
            yBase + i * 100 - offsetY,
            cuadroFondo.width - 30,
            80
        };
        if (card.y + card.height < cuadroFondo.y || card.y > cuadroFondo.y + cuadroFondo.height)
            continue;
        DrawPaqueteCard(paquetes[i], card, font);
    }
    EndScissorMode();

    bool hoverRegresar = CheckCollisionPointRec(GetMousePosition(), regresarBtn);
    DrawRectangleRounded(regresarBtn, 10, 5, hoverRegresar ? Color{ 190,0,0,255 } : RED);
    DrawTextEx(font, "<- Regresar", { regresarBtn.x + 5, regresarBtn.y + 5 }, 20, 1.0f,
        hoverRegresar ? GRAY : WHITE);
}

// VerHotelesState
VerHotelesState::VerHotelesState(const std::string& correo)
    : correoUsuario(correo), offsetY(0.0f), cardHeight(100.0f),
    scrollSpeed(10.0f), initialized(false) {
}

void VerHotelesState::enter(AppContext* context) {
    if (!initialized) {
        hoteles = LoadHoteles("datos/hoteles.json");
        cuadroFondo = { 80, 70, 640, 350 };
        Font font = context->getFont();
        regresar = {
            10,
            context->screenHeight - 35,
            MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
            MeasureTextEx(font, "<- Regresar", 20, 1).y + 5
        };
        initialized = true;
    }
}

AppState* VerHotelesState::update(AppContext* context) {
    Font font = context->getFont();

    float maxOffset = std::max(0.0f, (float)hoteles.size() * cardHeight - cuadroFondo.height);
    if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
    if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
    if (offsetY < 0.0f) offsetY = 0.0f;
    else if (offsetY > maxOffset) offsetY = maxOffset;

    BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
    for (int i = 0; i < hoteles.size(); ++i) {
        Rectangle tarjeta = { 100, 100 + i * cardHeight - offsetY, 600, 80 };

        if (DrawHotelCard(hoteles[i], tarjeta, font)) {
            // Usar Factory para crear y guardar reserva de hotel
            GuardarReservaHotel(correoUsuario, hoteles[i], "2024-01-01", 1);

     
        }
    }
    EndScissorMode();

    bool hoverRegresar = CheckCollisionPointRec(GetMousePosition(), regresar);
    if (hoverRegresar && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Usuario& user = context->getUsuario();
        if (user.getTipo() == "usuario")
            return new MenuUsuarioState();
        else
            return new MenuAdminState();
    }

    return this;
}

void VerHotelesState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);

    const char* titulo = "Selecciona un hotel para reservar";
    float textX = context->screenWidth / 2.0f - MeasureTextEx(font, titulo, 30, 1).x / 2;
    DrawTextEx(font, titulo, { textX, 20 }, 30, 1.0f, DARKGRAY);

    BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
    for (int i = 0; i < hoteles.size(); ++i) {
        Rectangle tarjeta = { 100, 100 + i * cardHeight - offsetY, 600, 80 };
        DrawHotelCard(hoteles[i], tarjeta, font);
    }
    EndScissorMode();

    bool hovered = CheckCollisionPointRec(GetMousePosition(), regresar);
    Color base = hovered ? Color{ 190, 0, 0, 255 } : Color{ 255, 0, 0, 255 };
    Color text = hovered ? GRAY : WHITE;
    DrawRectangleRounded(regresar, 10.0f, 5, base);
    DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, text);
}

// VerVuelosState
VerVuelosState::VerVuelosState(const std::string& correo)
    : correoUsuario(correo), mostrarConfirmacion(false), framesConfirmacion(0),
    offsetY(0.0f), scrollSpeed(10.0f), initialized(false) {
}

void VerVuelosState::enter(AppContext* context) {
    if (!initialized) {
        std::ifstream archivo("datos/vuelos.json");
        if (archivo.is_open()) {
            nlohmann::json j;
            archivo >> j;
            for (const auto& h : j)
                vuelos.push_back(Vuelo().from_json(h.at("vuelo")));
        }
        cuadroFondo = { 80, 70, 640, 350 };
        Font font = context->getFont();
        btnRegresar = {
            Rectangle{ 10, context->screenHeight - 35,
            MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
            MeasureTextEx(font, "<- Regresar", 20, 1).y + 5 },
            "<- Regresar"
        };
        initialized = true;
    }
}

AppState* VerVuelosState::update(AppContext* context) {
    float maxOffset = std::max(0.0f, static_cast<float>(vuelos.size() * 100 - cuadroFondo.height));
    if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
    if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
    if (offsetY < 0.0f) offsetY = 0.0f;
    else if (offsetY > maxOffset) offsetY = maxOffset;

    if (mostrarConfirmacion && framesConfirmacion > 0) {
        framesConfirmacion--;
        if (framesConfirmacion <= 0)
            mostrarConfirmacion = false;
        return this;
    }

    Vector2 mousePos = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        for (int i = 0; i < vuelos.size(); ++i) {
            Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };

            if (CheckCollisionPointRec(mousePos, rect)) {
                const Vuelo& v = vuelos[i];
                GuardarReservaVuelo(correoUsuario, v);
                mostrarConfirmacion = true;
                framesConfirmacion = 120;
                break;
            }
        }

        if (CheckCollisionPointRec(mousePos, btnRegresar.box)) {
            Usuario& user = context->getUsuario();
            if (user.getTipo() == "usuario")
                return new MenuUsuarioState();
            else
                return new MenuAdminState();
        }
    }

    return this;
}

void VerVuelosState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);
    Vector2 mousePos = GetMousePosition();

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    if (mostrarConfirmacion && framesConfirmacion > 0) {
        std::string msg = "Reserva realizada con exito!";
        DrawTextEx(font, msg.c_str(),
            { context->screenWidth / 2.0f - MeasureTextEx(font, msg.c_str(), 30, 1).x / 2,
              context->screenHeight / 2.0f - 15 },
            30, 1, GREEN);
        return;
    }

    DrawTextEx(font, "Selecciona un vuelo para reservar",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Selecciona un vuelo para reservar", 30, 1).x / 2, 20 },
        30, 1, DARKGRAY);

    DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);

    BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
    for (int i = 0; i < vuelos.size(); ++i) {
        Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };
        const Vuelo& v = vuelos[i];

        Color color = CheckCollisionPointRec(mousePos, rect) ? GRAY : LIGHTGRAY;

        DrawRectangleRec(rect, color);
        DrawRectangleLinesEx(rect, 2, BLACK);

        DrawTextEx(font, TextFormat("Origen: %s | Destino: %s | Fecha: %s | Hora: %s | Precio: %.2f",
            v.getOrigen().c_str(), v.getDestino().c_str(), v.getFecha().c_str(),
            v.getHora().c_str(), v.getPrecio()),
            { 110, rect.y + 10 }, 18, 1, BLACK);
    }
    EndScissorMode();

    bool hoverRegresar = CheckCollisionPointRec(mousePos, btnRegresar.box);

    DrawRectangleRounded(btnRegresar.box, 10, 5,
        hoverRegresar ? Color{ 190,0,0,255 } : Color{ 255,0,0,255 });

    DrawTextEx(font, btnRegresar.text.c_str(),
        { btnRegresar.box.x + 5, btnRegresar.box.y + 2.5f },
        20, 1.0f, WHITE);
}


// VerReservasState
VerReservasState::VerReservasState(const std::string& correo)
    : correoUsuario(correo), offsetPaquetes(0), offsetHoteles(0), offsetVuelos(0),
    altoReserva(100.0f), scrollSpeed(12.0f), initialized(false) {
}

void VerReservasState::enter(AppContext* context) {
    if (!initialized) {
        // Cargar paquetes
        std::ifstream archivoPaq("datos/reservas_" + correoUsuario + ".json");
        if (archivoPaq.is_open()) {
            nlohmann::json j;
            archivoPaq >> j;
            for (auto& r : j) paquetes.push_back(ReservaPaquete().from_json(r));
        }

        // Cargar hoteles
        std::ifstream archivoHot("datos/reservasHotel_" + correoUsuario + ".json");
        if (archivoHot.is_open()) {
            nlohmann::json j;
            archivoHot >> j;
            for (auto& r : j) hoteles.push_back(ReservaHotel().from_json(r));
        }

        // Cargar vuelos
        std::ifstream archivoVue("datos/reservasVuelo_" + correoUsuario + ".json");
        if (archivoVue.is_open()) {
            nlohmann::json j;
            archivoVue >> j;
            for (auto& r : j) vuelos.push_back(ReservaVuelo().from_json(r));
        }

        Font font = context->getFont();
        regresar = { 10, context->screenHeight - 35,
            MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
            MeasureTextEx(font, "<- Regresar", 20, 1).y + 5 };
        cuadroPaquetes = { 80, 105, 200, 350 };
        cuadroHoteles = { 300, 105, 200, 350 };
        cuadroVuelos = { 520, 105, 200, 350 };
        initialized = true;
    }
}

AppState* VerReservasState::update(AppContext* context) {
    Vector2 mouse = GetMousePosition();
    float wheel = GetMouseWheelMove();

    auto limiteScroll = [&](int cantidad, float altoCaja) {
        return std::max(0.0f, cantidad * altoReserva - altoCaja);
        };

    if (CheckCollisionPointRec(mouse, cuadroPaquetes)) {
        offsetPaquetes -= wheel * scrollSpeed;
        offsetPaquetes = clampFloat(offsetPaquetes, 0.0f,
            limiteScroll(paquetes.size(), cuadroPaquetes.height));
    }

    if (CheckCollisionPointRec(mouse, cuadroHoteles)) {
        offsetHoteles -= wheel * scrollSpeed;
        offsetHoteles = clampFloat(offsetHoteles, 0.0f,
            limiteScroll(hoteles.size(), cuadroHoteles.height));
    }

    if (CheckCollisionPointRec(mouse, cuadroVuelos)) {
        offsetVuelos -= wheel * scrollSpeed;
        offsetVuelos = clampFloat(offsetVuelos, 0.0f,
            limiteScroll(vuelos.size(), cuadroVuelos.height));
    }

    if (CheckCollisionPointRec(mouse, regresar) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Usuario& user = context->getUsuario();
        if (user.getTipo() == "usuario")
            return new MenuUsuarioState();
        else
            return new MenuAdminState();
    }

    return this;
}

void VerReservasState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(2);
    Vector2 mouse = GetMousePosition();

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawTextEx(font, "Tus Reservas",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Tus Reservas", 30, 1).x / 2, 20 },
        30, 1, BLACK);

    DrawTextEx(font, "Paquetes:", { 80, 80 }, 25, 1, BLACK);
    DrawRectangleRounded(cuadroPaquetes, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroPaquetes, 0.15f, 1, 2, AZUL);

    DrawTextEx(font, "Hoteles:", { 300, 80 }, 25, 1, BLACK);
    DrawRectangleRounded(cuadroHoteles, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroHoteles, 0.15f, 1, 2, AZUL);

    DrawTextEx(font, "Vuelos:", { 520, 80 }, 25, 1, BLACK);
    DrawRectangleRounded(cuadroVuelos, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(cuadroVuelos, 0.15f, 1, 2, AZUL);

    if (paquetes.empty() && hoteles.empty() && vuelos.empty()) {
        DrawText("No tienes reservas registradas.", 250, 150, 20, GRAY);
    }

    // LISTA PAQUETES
    BeginScissorMode(cuadroPaquetes.x, cuadroPaquetes.y, cuadroPaquetes.width, cuadroPaquetes.height);
    for (size_t i = 0; i < paquetes.size(); i++) {
        float y = cuadroPaquetes.y + i * altoReserva + 5 - offsetPaquetes;
        Rectangle card = { cuadroPaquetes.x + 5, y, cuadroPaquetes.width - 10, 80 };
        DrawRectangleRec(card, LIGHTGRAY);
        DrawRectangleLinesEx(card, 2, BLACK);
        const auto& r = paquetes[i].getPaquete();
        DrawTextEx(font, TextFormat("Destino: %s\nHotel: %s\nFecha: %s\nTotal: $%.2f",
            r.getVuelo().getDestino().c_str(), r.getHotel().getNombre().c_str(),
            r.getVuelo().getFecha().c_str(), r.getPrecioTotal()),
            { card.x + 5, card.y + 5 }, 16, 1, BLACK);
    }
    EndScissorMode();

    // LISTA HOTELES
    BeginScissorMode(cuadroHoteles.x, cuadroHoteles.y, cuadroHoteles.width, cuadroHoteles.height);
    for (size_t i = 0; i < hoteles.size(); i++) {
        float y = cuadroHoteles.y + i * altoReserva + 5 - offsetHoteles;
        Rectangle card = { cuadroHoteles.x + 5, y, cuadroHoteles.width - 10, 80 };
        DrawRectangleRec(card, LIGHTGRAY);
        DrawRectangleLinesEx(card, 2, BLACK);
        const auto& r = hoteles[i];
        const auto& h = r.getHotel();
        DrawTextEx(font, TextFormat("Hotel: %s\nCiudad: %s\nDias: %d\nPrecio: $%.2f",
            h.getNombre().c_str(), h.getCiudad().c_str(), r.getDias(),
            h.getPrecioPorNoche() * r.getDias()),
            { card.x + 5, card.y + 5 }, 16, 1, BLACK);
    }
    EndScissorMode();

    // LISTA VUELOS
    BeginScissorMode(cuadroVuelos.x, cuadroVuelos.y, cuadroVuelos.width, cuadroVuelos.height);
    for (size_t i = 0; i < vuelos.size(); i++) {
        float y = cuadroVuelos.y + i * altoReserva + 5 - offsetVuelos;
        Rectangle card = { cuadroVuelos.x + 5, y, cuadroVuelos.width - 10, 95 };
        DrawRectangleRec(card, LIGHTGRAY);
        DrawRectangleLinesEx(card, 2, BLACK);
        const auto& v = vuelos[i].getVuelo();
        DrawTextEx(font, TextFormat("Origen: %s\nDestino: %s\nFecha: %s\nHora: %s\nPrecio: $%.2f",
            v.getOrigen().c_str(), v.getDestino().c_str(), v.getFecha().c_str(),
            v.getHora().c_str(), v.getPrecio()),
            { card.x + 5, card.y + 5 }, 16, 1, BLACK);
    }
    EndScissorMode();

    // BOTÓN REGRESAR
    if (CheckCollisionPointRec(mouse, regresar)) {
        DrawRectangleRounded(regresar, 10, 5, { 190,0,0,255 });
        DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2 }, 20, 1, GRAY);
    }
    else {
        DrawRectangleRounded(regresar, 10, 5, { 255,0,0,255 });
        DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2 }, 20, 1, WHITE);
    }
}

// AgregarPaqueteState
AgregarPaqueteState::AgregarPaqueteState() : guardado(false), focus(0), initialized(false) {}

void AgregarPaqueteState::enter(AppContext* context) {
    if (!initialized) {
        const float recX = 200.0f;
        const float recY = 80.0f;
        const float recW = 400.0f;
        const float recH = 500.0f;
        recFondo = { recX, recY, recW, recH };

        fields.resize(8);
        for (int i = 0; i < 8; ++i) {
            fields[i].box = { recFondo.x + 10, recFondo.y + 40 + i * 55, recFondo.width - 20, 30 };
            fields[i].isActive = false;
            fields[i].length = 0;
            fields[i].isPassword = false;
        }
        fields[0].isActive = true;

        Font font = context->getFont();
        Vector2 agregarSize = MeasureTextEx(font, "Agregar", 20, 1.0f);
        btnGuardar = { recFondo.x + recFondo.width - agregarSize.x - 30,
                      recFondo.y + recFondo.height - 40, agregarSize.x + 20, agregarSize.y + 10 };
        regresar = { 10, context->screenHeight - 35,
                    MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10,
                    MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
        initialized = true;
    }
}

AppState* AgregarPaqueteState::update(AppContext* context) {
    const int limits[8] = { 29, 29, 19, 9, 14, 29, 29, 14 };

    if (IsKeyPressed(KEY_TAB)) {
        fields[focus].isActive = false;
        focus = (focus + 1) % (int)fields.size();
        fields[focus].isActive = true;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 m = GetMousePosition();
        for (int i = 0; i < (int)fields.size(); ++i) {
            if (CheckCollisionPointRec(m, fields[i].box)) {
                fields[focus].isActive = false;
                focus = i;
                fields[focus].isActive = true;
                break;
            }
        }
    }

    InputField& f = fields[focus];
    if (f.isActive) {
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125 && f.length < limits[focus] && f.length < MAX_INPUT_CHARS) {
                f.buffer[f.length++] = (char)key;
                f.buffer[f.length] = '\0';
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && f.length > 0) {
            f.buffer[--f.length] = '\0';
        }
    }

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar);
    if (guardarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (strlen(fields[0].buffer) > 0 && strlen(fields[1].buffer) > 0) {
            nlohmann::json paquete = {
                {"vuelo", {
                    {"origen", std::string(fields[0].buffer)},
                    {"destino", std::string(fields[1].buffer)},
                    {"fecha", std::string(fields[2].buffer)},
                    {"hora",  std::string(fields[3].buffer)},
                    {"precio", atof(fields[4].buffer)}
                }},
                {"hotel", {
                    {"nombre", std::string(fields[5].buffer)},
                    {"ciudad", std::string(fields[6].buffer)},
                    {"precioPorNoche", atof(fields[7].buffer)}
                }},
                {"precioTotal", atof(fields[4].buffer) + atof(fields[7].buffer)}
            };
            std::ifstream in("datos/paquetes.json");
            nlohmann::json jArray = nlohmann::json::array();
            if (in.is_open()) {
                in >> jArray;
                in.close();
            }
            jArray.push_back(paquete);
            std::ofstream out("datos/paquetes.json");
            out << jArray.dump(4);
            out.close();
            guardado = true;
        }
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), regresar);
    if (regresarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return new MenuAdminState();

    return this;
}

void AgregarPaqueteState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    const char* titulo = "Agregar nuevo paquete";
    Vector2 tSize = MeasureTextEx(font, titulo, 28, 1.0f);
    DrawTextEx(font, titulo, { context->screenWidth / 2.0f - tSize.x / 2.0f, 30 }, 28, 1.0f, AZUL);

    DrawRectangleRounded(recFondo, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(recFondo, 0.15f, 1, 2, AZUL);

    const char* labels[8] = {
        "Origen:", "Destino:", "Fecha (YYYY-MM-DD):", "Hora (HH:MM):",
        "Precio vuelo:", "Hotel:", "Ciudad hotel:", "Precio por noche:"
    };

    for (int i = 0; i < 8; ++i) {
        float labelY = recFondo.y + 40 + i * 55 - 25;
        DrawTextEx(font, labels[i], { recFondo.x + 10, labelY }, 20, 1.0f, GRAY);
        DrawInputField(fields[i], font);
    }

    if (guardado) {
        DrawText("Paquete guardado!", recFondo.x + 30, recFondo.y + recFondo.height - 90, 20, GREEN);
    }

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar);
    if (guardarHover) {
        DrawRectangleRounded(btnGuardar, 10, 5, DARKGREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1.0f, LIGHTGRAY);
    }
    else {
        DrawRectangleRounded(btnGuardar, 10, 5, GREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1.0f, WHITE);
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), regresar);
    if (regresarHover) {
        DrawRectangleRounded(regresar, 10.0f, 5, Color{ 190,0,0,255 });
        DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, GRAY);
    }
    else {
        DrawRectangleRounded(regresar, 10.0f, 5, Color{ 255,0,0,255 });
        DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, WHITE);
    }
}

// AgregarHotelState
AgregarHotelState::AgregarHotelState() : guardado(false), initialized(false) {}

void AgregarHotelState::enter(AppContext* context) {
    if (!initialized) {
        nombreField = { { 210, 120, 380, 30 } };
        ciudadField = { { 210, 175, 380, 30 } };
        precioField = { { 210, 230, 380, 30 } };
        nombreField.isActive = true;

        marco = { 200, 80, 400, 220 };
        Font font = context->getFont();
        btnRegresar = { 10, context->screenHeight - 35,
            MeasureTextEx(font, "<- Regresar", 20, 1).x + 15, 30 };
        Vector2 agregarSize = MeasureTextEx(font, "Agregar", 20, 1.0f);
        btnGuardar = { marco.x + marco.width - agregarSize.x - 30, 
                       marco.y + marco.height - 40, agregarSize.x + 20, agregarSize.y + 10};
        initialized = true;
    }
}

AppState* AgregarHotelState::update(AppContext* context) {
    Font font = context->getFont();

    UpdateInput(nombreField);
    UpdateInput(ciudadField);
    UpdateInput(precioField);

    if (IsKeyPressed(KEY_TAB)) {
        if (nombreField.isActive) {
            nombreField.isActive = false;
            ciudadField.isActive = true;
        }
        else if (ciudadField.isActive) {
            ciudadField.isActive = false;
            precioField.isActive = true;
        }
        else {
            precioField.isActive = false;
            nombreField.isActive = true;
        }
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mp = GetMousePosition();
        nombreField.isActive = CheckCollisionPointRec(mp, nombreField.box);
        ciudadField.isActive = CheckCollisionPointRec(mp, ciudadField.box);
        precioField.isActive = CheckCollisionPointRec(mp, precioField.box);
    }

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar.box);
    if (guardarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        float precio = atof(precioField.buffer);
        nlohmann::json nuevoHotel = {
            {"hotel", {
                {"nombre", nombreField.buffer},
                {"ciudad", ciudadField.buffer},
                {"precioPorNoche", precio}
            }}
        };
        nlohmann::json arr = nlohmann::json::array();
        std::ifstream in("datos/hoteles.json");
        if (in.is_open()) {
            in >> arr;
            in.close();
        }
        arr.push_back(nuevoHotel);
        std::ofstream out("datos/hoteles.json");
        out << arr.dump(4);
        guardado = true;
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), btnRegresar);
    if (regresarHover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return new MenuAdminState();

    return this;
}

void AgregarHotelState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawTextEx(font, "Agregar nuevo hotel",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Agregar nuevo hotel", 28, 1).x / 2, 30 },
        28, 1, AZUL);

    DrawRectangleRounded(marco, 0.15f, 1, WHITE);
    DrawRectangleRoundedLinesEx(marco, 0.15f, 1, 2, AZUL);

    DrawTextEx(font, "Hotel:", { 210, 100 }, 20, 1, DARKGRAY);
    DrawInputField(nombreField, font);

    DrawTextEx(font, "Ciudad:", { 210, 155 }, 20, 1, DARKGRAY);
    DrawInputField(ciudadField, font);

    DrawTextEx(font, "Precio por noche:", { 210, 210 }, 20, 1, DARKGRAY);
    DrawInputField(precioField, font);

    if (guardado)
        DrawTextEx(font, "Hotel guardado!", { 300, 440 }, 20, 1, GREEN);

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar.box);
    if (guardarHover) {
        DrawRectangleRounded(btnGuardar.box, 10, 5, DARKGREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.box.x + 5, btnGuardar.box.y + 2.5f }, 20, 1.0f, LIGHTGRAY);
    }
    else {
        DrawRectangleRounded(btnGuardar.box, 10, 5, GREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.box.x + 5, btnGuardar.box.y + 2.5f }, 20, 1.0f, WHITE);
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), btnRegresar);
    if (regresarHover) {
        DrawRectangleRounded(btnRegresar, 10.0f, 5, Color{ 190, 0, 0, 255 });
        DrawTextEx(font, "<- Regresar", { btnRegresar.x + 5, btnRegresar.y + 2.5f }, 20, 1.0f, GRAY);
    }
    else {
        DrawRectangleRounded(btnRegresar, 10.0f, 5, Color{ 255, 0, 0, 255 });
        DrawTextEx(font, "<- Regresar", { btnRegresar.x + 5, btnRegresar.y + 2.5f }, 20, 1.0f, WHITE);
    }
}

// AgregarVueloState
AgregarVueloState::AgregarVueloState() : campoActivo(0), guardado(false), initialized(false) {}

void AgregarVueloState::enter(AppContext* context) {
    if (!initialized) {
        panel = { 200, 80, 400, 360 };
        float x = panel.x + 10;
        float w = panel.width - 20;
        const float h = 30;

        origen = { { x, 130, w, h } };
        destino = { { x, 180, w, h } };
        fecha = { { x, 230, w, h } };
        hora = { { x, 280, w, h } };
        precio = { { x, 330, w, h } };

        campos = { &origen, &destino, &fecha, &hora, &precio };
        campos[campoActivo]->isActive = true;

        Font font = context->getFont();
        btnGuardar = { MakeButtonRectCentered(panel.x + panel.width / 2, 380, font, "Agregar"), "Agregar" };
        btnRegresar = { { 10, context->screenHeight - 35, 130, 30 }, "<- Regresar" };
        initialized = true;
    }
}

AppState* AgregarVueloState::update(AppContext* context) {
    Font font = context->getFont();

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        for (int i = 0; i < campos.size(); i++) {
            if (CheckCollisionPointRec(GetMousePosition(), campos[i]->box)) {
                campos[campoActivo]->isActive = false;
                campoActivo = i;
                campos[campoActivo]->isActive = true;
            }
        }
    }

    if (IsKeyPressed(KEY_TAB)) {
        campos[campoActivo]->isActive = false;
        campoActivo = (campoActivo + 1) % campos.size();
        campos[campoActivo]->isActive = true;
    }

    for (auto* c : campos) UpdateInput(*c);

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar.box);
    if (guardarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        bool vacio = false;
        for (auto* c : campos)
            if (c->length == 0) vacio = true;

        if (!vacio) {
            nlohmann::json vuelo = {
                { "vuelo", {
                    { "origen", origen.buffer },
                    { "destino", destino.buffer },
                    { "fecha", fecha.buffer },
                    { "hora", hora.buffer },
                    { "precio", atof(precio.buffer) }
                }}
            };
            std::ifstream in("datos/vuelos.json");
            nlohmann::json arr = nlohmann::json::array();
            if (in.is_open()) in >> arr;
            arr.push_back(vuelo);
            std::ofstream("datos/vuelos.json") << arr.dump(4);
            guardado = true;
        }
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), btnRegresar.box);
    if (regresarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return new MenuAdminState();

    return this;
}

void AgregarVueloState::render(AppContext* context) {
    Font font = context->getFont();
    Texture2D fondo = context->getFondo(0);

    ClearBackground(RAYWHITE);
    DrawTexture(fondo, 0, 0, WHITE);

    DrawRectangleRounded(panel, 0.15f, 4, WHITE);
    DrawRectangleRoundedLinesEx(panel, 0.15f, 4, 2, AZUL);

    DrawTextEx(font, "Agregar nuevo vuelo",
        { context->screenWidth / 2.0f - MeasureTextEx(font, "Agregar nuevo vuelo", 26, 1).x / 2, 40 },
        26, 1, AZUL);

    const char* labels[] = { "Origen:", "Destino:", "Fecha (YYYY-MM-DD):", "Hora (HH:MM):", "Precio:" };
    float x = panel.x + 10;
    for (int i = 0; i < campos.size(); i++) {
        float labelY = 105 + i * 50;
        DrawTextEx(font, labels[i], { x, labelY }, 20, 1, DARKGRAY);
        DrawInputField(*campos[i], font);
    }

    if (guardado)
        DrawText("Vuelo guardado!", 280, 440, 20, GREEN);

    bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar.box);
    if (guardarHover) {
        DrawRectangleRounded(btnGuardar.box, 10, 5, DARKGREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.box.x + 5, btnGuardar.box.y + 2.5f }, 20, 1.0f, LIGHTGRAY);
    }
    else {
        DrawRectangleRounded(btnGuardar.box, 10, 5, GREEN);
        DrawTextEx(font, "Agregar", { btnGuardar.box.x + 5, btnGuardar.box.y + 2.5f }, 20, 1.0f, WHITE);
    }

    bool regresarHover = CheckCollisionPointRec(GetMousePosition(), btnRegresar.box);
    if (regresarHover) {
        DrawRectangleRounded(btnRegresar.box, 10.0f, 5, Color{ 190, 0, 0, 255 });
        DrawTextEx(font, "<- Regresar", { btnRegresar.box.x + 5, btnRegresar.box.y + 2.5f }, 20, 1.0f, GRAY);
    }
    else {
        DrawRectangleRounded(btnRegresar.box, 10.0f, 5, Color{ 255, 0, 0, 255 });
        DrawTextEx(font, "<- Regresar", { btnRegresar.box.x + 5, btnRegresar.box.y + 2.5f }, 20, 1.0f, WHITE);
    }
}