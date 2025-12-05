//// main.c
//#include "raylib.h"
//#include <string.h>
//#include "usuario.h"
//#include <nlohmann/json.hpp>
//#include "paquete.h"
//#include "ReservaPaquete.h"
//#include "ReservaHotel.h"
//#include "ReservaVuelo.h"
//#include <vector>
//#include <fstream>
//#include <algorithm>
//
//#define MAX_INPUT_CHARS 30
//#define AZUL Color({ 28, 66, 255, 255 })
//#define ROJO Color({255, 0, 0, 255})
//
//
//
//enum Estado {
//    LOGIN,
//    REGISTRO,
//    MENU,
//    VER_PAQUETES,
//    VER_HOTELES,
//    VER_VUELOS,
//    VER_RESERVAS,
//    RESERVAR_HOTEL,
//    AGREGAR_PAQUETE,
//    AGREGAR_HOTEL,
//    AGREGAR_VUELO
//};
//
//const int screenWidth = 800;
//const int screenHeight = 600;
//
//using json = nlohmann::json;
//
//Estado MostrarLogin(Usuario& usuarioActual, Font font, Texture2D fondo);
//Estado MostrarMenuUsuario(const Usuario& usuario, Texture2D fondo, Font font);
//Estado MostrarMenuAdmin(const Usuario& admin, Texture2D fondo, Font font);
//Estado MostrarPaquetesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo);
//Estado MostrarHotelesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo);
//Estado MostrarVuelosDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo);
//Estado MostrarReservasUsuario(const std::string& correoUsuario, Font font, Texture2D fondo);
//Estado MostrarReservarHotel(Hotel hotel, Font font, const std::string& correoUsuario, Texture2D fondo);
//Estado MostrarRegistro(Font font, Texture2D fondo);
//Estado MostrarAgregarPaquete(Font font, Texture2D fondo);
//Estado MostrarAgregarHotel(Font font, Texture2D fondo);
//Estado MostrarAgregarVuelo(Font font, Texture2D fondo);
//
//// ---------------------------------------------------------------
//// Helpers y Componentes UI
//// ---------------------------------------------------------------
//struct InputField {
//    Rectangle box;
//    char buffer[MAX_INPUT_CHARS + 1] = { 0 };
//    int length = 0;
//    bool isActive = false;
//    bool isPassword = false;
//};
//
//struct Button {
//    Rectangle box;
//    std::string text;
//};
//
//// Dibujar campo de texto
//void DrawInputField(const InputField& field, Font font) {
//    Color bg = field.isActive ? Color{ 174,174,174,255 } : LIGHTGRAY;
//    DrawRectangleRec(field.box, bg);
//    DrawRectangleLinesEx(field.box, 1.0f, Color{ 112,112,112,255 });
//
//    if (field.isPassword) {
//        for (int i = 0; i < field.length; i++)
//            DrawTextEx(font, "*", { field.box.x + 5 + i * 10, field.box.y + 5 },
//                20, 1.0f, Color{ 112,112,112,255 });
//    }
//    else {
//        DrawTextEx(font, field.buffer, { field.box.x + 5, field.box.y + 5 },
//            20, 1.0f, Color{ 112,112,112,255 });
//    }
//}
//
//// Lógica de escritura
//void UpdateInput(InputField& field) {
//    if (!field.isActive) return;
//
//    int key = GetCharPressed();
//    while (key > 0 && field.length < MAX_INPUT_CHARS) {
//        if (key >= 32 && key <= 125) {
//            field.buffer[field.length++] = (char)key;
//            field.buffer[field.length] = '\0';
//        }
//        key = GetCharPressed();
//    }
//
//    if (IsKeyPressed(KEY_BACKSPACE) && field.length > 0) {
//        field.buffer[--field.length] = '\0';
//    }
//}
//
//// Botón
//bool DrawButton(const Button& btn, Font font, Color base, Color hover, Color textColor) {
//    bool hovered = CheckCollisionPointRec(GetMousePosition(), btn.box);
//    DrawRectangleRounded(btn.box, 10, 5, hovered ? hover : base);
//    DrawTextEx(font, btn.text.c_str(), { btn.box.x + 5, btn.box.y + 4 }, 20, 1.0f, textColor);
//    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
//}
//
//// Cargar paquetes desde JSON
//std::vector<Paquete> LoadPaquetes(const std::string& filename) {
//    std::vector<Paquete> paquetes;
//    std::ifstream archivo(filename);
//    if (!archivo.is_open()) return paquetes;
//
//    nlohmann::json j;
//    archivo >> j;
//
//    for (auto& p : j)
//        paquetes.push_back(Paquete().from_json(p));
//
//    return paquetes;
//}
//
//// Guardar reserva en archivo
//void GuardarReserva(const std::string& correoUsuario, const Paquete& paquete) {
//    ReservaPaquete reserva(correoUsuario, paquete);
//
//    std::string filename = "datos/reservas_" + correoUsuario + ".json";
//
//    nlohmann::json jArr = nlohmann::json::array();
//    std::ifstream rIn(filename);
//
//    if (rIn.is_open()) {
//        rIn >> jArr;
//        rIn.close();
//    }
//
//    jArr.push_back(reserva.to_json());
//
//    std::ofstream rOut(filename);
//    rOut << jArr.dump(4);
//}
//
//// Dibuja un paquete dentro del recuadro (con hover)
//bool DrawPaqueteCard(const Paquete& p, const Rectangle& rect, Font font) {
//    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
//
//    DrawRectangleRec(rect, hovered ? GRAY : LIGHTGRAY);
//    DrawRectangleLinesEx(rect, 2, BLACK);
//
//    std::string texto = TextFormat("Destino: %s | Hotel: %s | Total: $%.2f",
//        p.getVuelo().getDestino().c_str(),
//        p.getHotel().getNombre().c_str(),
//        p.getPrecioTotal());
//
//    DrawTextEx(font, texto.c_str(), { rect.x + 10, rect.y + 10 },
//        18, 1.0f, BLACK);
//
//    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
//}
//
//
//// Pantalla de confirmación
//void DrawConfirmacion(Font font, Texture2D fondo) {
//    ClearBackground(WHITE);
//    DrawTexture(fondo, 0, 0, WHITE);
//
//    std::string msg = "Reserva realizada con exito!";
//    DrawTextEx(
//        font,
//        msg.c_str(),
//        { screenWidth / 2 - MeasureTextEx(font, msg.c_str(), 30, 1).x / 2,
//         screenHeight / 2 - 15 },
//        30,
//        1,
//        GREEN
//    );
//}
//
//// Cargar hoteles desde archivo JSON
//static std::vector<Hotel> LoadHoteles(const std::string& filename) {
//    std::vector<Hotel> hoteles;
//    std::ifstream archivo(filename);
//
//    if (!archivo.is_open()) return hoteles;
//
//    nlohmann::json j;
//    archivo >> j;
//
//    for (const auto& h : j)
//        hoteles.push_back(Hotel().from_json(h.at("hotel")));
//
//    return hoteles;
//}
//
//// Dibujar una tarjeta de hotel
//static bool DrawHotelCard(const Hotel& h, const Rectangle& rect, Font font) {
//    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
//
//    DrawRectangleRec(rect, hovered ? GRAY : LIGHTGRAY);
//    DrawRectangleLinesEx(rect, 2, BLACK);
//
//    std::string info = TextFormat(
//        "Hotel: %s | Ciudad: %s | Precio: $%.2f",
//        h.getNombre().c_str(),
//        h.getCiudad().c_str(),
//        h.getPrecioPorNoche()
//    );
//
//    DrawTextEx(font, info.c_str(), { rect.x + 10, rect.y + 10 }, 18, 1.0f, BLACK);
//
//    return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
//}
//
//// Dibujar encabezado y marco del recuadro
//static void DrawMarcoHoteles(Font font, Texture2D fondo, const Rectangle& cuadroFondo) {
//    ClearBackground(RAYWHITE);
//    DrawTexture(fondo, 0, 0, WHITE);
//
//    DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//    DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//
//    const char* titulo = "Selecciona un hotel para reservar";
//    float textX = screenWidth / 2 - MeasureTextEx(font, titulo, 30, 1).x / 2;
//
//    DrawTextEx(font, titulo, { textX, 20 }, 30, 1.0f, DARKGRAY);
//}
//
//// Manejo del botón regresar
//static bool DrawBotonRegresar(Font font, const Rectangle& regresar) {
//    bool hovered = CheckCollisionPointRec(GetMousePosition(), regresar);
//
//    Color base = hovered ? Color{ 190, 0, 0, 255 } : Color{ 255, 0, 0, 255 };
//    Color text = hovered ? GRAY : WHITE;
//
//    DrawRectangleRounded(regresar, 10.0f, 5, base);
//    DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, text);
//
//    return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
//}
//
//float clampFloat(float value, float minVal, float maxVal) {
//    if (value < minVal) return minVal;
//    if (value > maxVal) return maxVal;
//    return value;
//}
//
//static Rectangle MakeButtonRectCentered(float centerX, float y, Font font, const char* text, int fontSize = 20, float paddingX = 10.0f, float paddingY = 5.0f) {
//    Vector2 m = MeasureTextEx(font, text, fontSize, 1.0f);
//    return Rectangle{ centerX - (m.x / 2.0f) - paddingX, y, m.x + paddingX * 2.0f, m.y + paddingY };
//}
//
//
//Estado MostrarLogin(Usuario& usuarioActual, Font font, Texture2D fondo)
//{
//    const float boxWidth = 250;
//    float centerX = screenWidth / 2.0f - boxWidth / 2.0f;
//
//    InputField emailField = { {centerX, 170, boxWidth, 30}, {}, 0, true, false };
//    InputField passField = { {centerX, 225, boxWidth, 30}, {}, 0, false, true };
//
//    // Precalcular medidas
//    Vector2 loginSize = MeasureTextEx(font, "Iniciar sesion", 20, 1);
//    Vector2 registerSize = MeasureTextEx(font, "Crear cuenta", 20, 1);
//
//    Button loginBtn = {
//        {centerX + boxWidth - loginSize.x - 10, 300, loginSize.x + 15, loginSize.y + 10},
//        "Iniciar sesion"
//    };
//
//    Button registerBtn = {
//        {centerX, 300, registerSize.x + 15, registerSize.y + 10},
//        "Crear cuenta"
//    };
//
//    while (!WindowShouldClose()) {
//
//        // -----------------------------------------------------------
//        // INPUT
//        // -----------------------------------------------------------
//        if (IsKeyPressed(KEY_TAB)) {
//            emailField.isActive = !emailField.isActive;
//            passField.isActive = !passField.isActive;
//        }
//
//        // Activar campos por click
//        if (CheckCollisionPointRec(GetMousePosition(), emailField.box) &&
//            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
//        {
//            emailField.isActive = true;
//            passField.isActive = false;
//        }
//        else if (CheckCollisionPointRec(GetMousePosition(), passField.box) &&
//            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
//        {
//            passField.isActive = true;
//            emailField.isActive = false;
//        }
//
//        // Actualizar campos
//        UpdateInput(emailField);
//        UpdateInput(passField);
//
//        // Enter para login
//        if (IsKeyPressed(KEY_ENTER)) {
//            if (usuarioActual.verificarCredenciales(emailField.buffer, passField.buffer, usuarioActual))
//                return MENU;
//        }
//
//        // -----------------------------------------------------------
//        // DRAW
//        // -----------------------------------------------------------
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Marco general
//        float frameHeight = loginBtn.box.y + 50;
//        DrawRectangleRounded({ centerX - 15, 30, boxWidth + 30, frameHeight }, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx({ centerX - 15, 30, boxWidth + 30, frameHeight }, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Inicio de Sesion",
//            { screenWidth / 2.0f - MeasureTextEx(font, "Inicio de Sesion", 40, 1).x / 2, 50 },
//            40, 1, AZUL);
//
//        // Labels
//        DrawTextEx(font, "Correo:", { emailField.box.x, 150 }, 20, 1, Color{ 65,64,64,255 });
//        DrawTextEx(font, "Contrasena:", { passField.box.x, 205 }, 20, 1, Color{ 65,64,64,255 });
//
//        // Campos
//        DrawInputField(emailField, font);
//        DrawInputField(passField, font);
//
//        // Botón Login
//        if (DrawButton(loginBtn, font, AZUL, Color{ 15,36,137,255 }, WHITE)) {
//            if (usuarioActual.verificarCredenciales(emailField.buffer, passField.buffer, usuarioActual))
//                return MENU;
//        }
//
//        // Botón Registro
//        if (DrawButton(registerBtn, font, WHITE, LIGHTGRAY, AZUL))
//            return REGISTRO;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//
//Estado MostrarRegistro(Font font, Texture2D fondo)
//{
//    // ==== Crear campos usando InputField reusable ====
//    InputField nombreField = { {screenWidth / 2 - 150, 140, 300, 30}, "", 0, true,  false };
//    InputField correoField = { {screenWidth / 2 - 150, 195, 300, 30}, "", 0, false, false };
//    InputField passField = { {screenWidth / 2 - 150, 255, 300, 30}, "", 0, false, true };
//    InputField tipoField = { {screenWidth / 2 - 150, 310, 180, 30}, "usuario", 7, false, false };
//
//    // Botón registrar reutilizando el componente
//    Button btnRegistrar = {
//        { nombreField.box.x + nombreField.box.width - MeasureTextEx(font,"Crear cuenta",20,1).x,
//          tipoField.box.y + tipoField.box.height + 15,
//          MeasureTextEx(font,"Crear cuenta",20,1).x + 20,
//          MeasureTextEx(font,"Crear cuenta",20,1).y + 10 },
//        "Crear cuenta"
//    };
//
//    Button btnRegresar = {
//        { 10, screenHeight - 35,
//          MeasureTextEx(font,"<- Regresar",20,1).x + 15,
//          MeasureTextEx(font,"<- Regresar",20,1).y + 10 },
//        "<- Regresar"
//    };
//
//    bool registroExitoso = false;
//
//    // ==== LOOP PRINCIPAL ====
//    while (!WindowShouldClose())
//    {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Contenedor de registro
//        DrawRectangleRounded(
//            { screenWidth / 2 - 165, 30, 330, btnRegistrar.box.y + btnRegistrar.box.height + 15 },
//            0.15f, 4, WHITE
//        );
//        DrawRectangleRoundedLinesEx(
//            { screenWidth / 2 - 165, 30, 330, btnRegistrar.box.y + btnRegistrar.box.height + 15 },
//            0.15f, 4, 2, AZUL
//        );
//
//        DrawTextEx(font, "Registro de Usuario",
//            { screenWidth / 2 - MeasureTextEx(font,"Registro de Usuario",40,1).x / 2, 40 },
//            40, 1, AZUL);
//
//        // ==== DIBUJAR CAMPOS ====
//        DrawTextEx(font, "Nombre:", { nombreField.box.x, 120 }, 20, 1, DARKGRAY);
//        DrawInputField(nombreField, font);
//
//        DrawTextEx(font, "Correo:", { correoField.box.x, 175 }, 20, 1, DARKGRAY);
//        DrawInputField(correoField, font);
//
//        DrawTextEx(font, "Contrasena:", { passField.box.x,   230 }, 20, 1, DARKGRAY);
//        DrawInputField(passField, font);
//
//        DrawTextEx(font, "Tipo (usuario/admin):", { tipoField.box.x, 290 }, 20, 1, DARKGRAY);
//        DrawInputField(tipoField, font);
//
//        // ==== Cambio tipo usuario/admin ====
//        if (CheckCollisionPointRec(GetMousePosition(), tipoField.box) &&
//            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
//        {
//            if (strcmp(tipoField.buffer, "usuario") == 0)
//                strcpy_s(tipoField.buffer, "admin");
//            else
//                strcpy_s(tipoField.buffer, "usuario");
//
//            tipoField.length = strlen(tipoField.buffer);
//        }
//
//        // ==== CAMBIO DE FOCUS CON TAB ====
//        if (IsKeyPressed(KEY_TAB)) {
//            if (nombreField.isActive) {
//                nombreField.isActive = false;
//                correoField.isActive = true;
//            }
//            else if (correoField.isActive) {
//                correoField.isActive = false;
//                passField.isActive = true;
//            }
//            else if (passField.isActive) {
//                passField.isActive = false;
//                nombreField.isActive = true;
//            }
//        }
//
//        // ==== INPUT GENERAL ====
//        UpdateInput(nombreField);
//        UpdateInput(correoField);
//        UpdateInput(passField);
//
//        // ==== Cambiar focus con click ====
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            nombreField.isActive = CheckCollisionPointRec(GetMousePosition(), nombreField.box);
//            correoField.isActive = CheckCollisionPointRec(GetMousePosition(), correoField.box);
//            passField.isActive = CheckCollisionPointRec(GetMousePosition(), passField.box);
//        }
//
//        // ==== Botón regresar ====
//        if (DrawButton(btnRegresar, font, RED, Color{ 190,0,0,255 }, WHITE))
//            return LOGIN;
//
//        // ==== Botón registrar ====
//        if (DrawButton(btnRegistrar, font, AZUL, Color{ 15,36,137,255 }, WHITE))
//        {
//            json nuevoUsuario = {
//                {"nombre",     nombreField.buffer},
//                {"correo",     correoField.buffer},
//                {"contrasena", passField.buffer},
//                {"tipo",       tipoField.buffer}
//            };
//
//            json usuarios = json::array();
//            std::ifstream in("datos/usuarios.json");
//            if (in.is_open()) {
//                in >> usuarios;
//                in.close();
//            }
//
//            usuarios.push_back(nuevoUsuario);
//
//            std::ofstream out("datos/usuarios.json");
//            out << usuarios.dump(4);
//
//            registroExitoso = true;
//        }
//
//        if (registroExitoso) {
//            DrawText("Registro exitoso!", 300, 400, 20, GREEN);
//            EndDrawing();
//            return LOGIN;
//        }
//
//        EndDrawing();
//    }
//
//    return LOGIN;
//}
//
//
//Estado MostrarMenuUsuario(const Usuario& usuario, Texture2D fondo, Font font) {
//
//    // === Estilos de botones (Strategy Pattern) ===
//    struct ButtonStyle {
//        Color base;
//        Color hover;
//        Color border;
//        Color text;
//    };
//
//    ButtonStyle blueStyle = { WHITE, LIGHTGRAY, AZUL, AZUL };
//    ButtonStyle redStyle = { WHITE, LIGHTGRAY, ROJO, ROJO };
//
//    // === Configuración de botones de menú ===
//    Button btnPaquetes = { { screenWidth / 2 - 100, 120, 200, 50 }, "Ver Paquetes" };
//    Button btnHoteles = { { screenWidth / 2 - 100, 190, 200, 50 }, "Ver Hoteles" };
//    Button btnVuelos = { { screenWidth / 2 - 100, 260, 200, 50 }, "Ver Vuelos" };
//    Button btnReservas = { { screenWidth / 2 - 100, 330, 200, 50 }, "Mis Reservas" };
//    Button btnSalir = { { screenWidth / 2 - 100, 400, 200, 50 }, "Cerrar sesión" };
//
//    auto DrawStyledButton = [&](const Button& btn, const ButtonStyle& style) {
//        bool hovered = CheckCollisionPointRec(GetMousePosition(), btn.box);
//
//        DrawRectangleRounded(btn.box, 5, 5, hovered ? style.hover : style.base);
//        DrawRectangleRoundedLinesEx(btn.box, 5, 5, 2, style.border);
//
//        float textWidth = MeasureTextEx(font, btn.text.c_str(), 20, 1).x;
//        DrawTextEx(font, btn.text.c_str(),
//            { btn.box.x + btn.box.width / 2 - textWidth / 2, btn.box.y + 15 },
//            20, 1.0f, style.text);
//
//        return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
//        };
//
//    while (!WindowShouldClose()) {
//
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Título
//        DrawTextEx(font, "Menu Principal",
//            { screenWidth / 2.0f - MeasureTextEx(font, "Menu Principal", 40, 1).x / 2, 50 },
//            40, 1, AZUL);
//
//        // Bienvenida
//        DrawTextEx(font, ("Bienvenido, " + usuario.getNombre()).c_str(),
//            { 20, 10 }, 20, 1, DARKBLUE);
//
//
//        // === BOTONES ===
//
//        if (DrawStyledButton(btnPaquetes, blueStyle))
//            return VER_PAQUETES;
//
//        if (DrawStyledButton(btnHoteles, blueStyle))
//            return VER_HOTELES;
//
//        if (DrawStyledButton(btnVuelos, blueStyle))
//            return VER_VUELOS;
//
//        if (DrawStyledButton(btnReservas, blueStyle))
//            return VER_RESERVAS;
//
//        if (DrawStyledButton(btnSalir, redStyle))
//            return LOGIN;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//Estado MostrarMenuAdmin(const Usuario& admin, Texture2D fondo, Font font) {
//
//    // ---- Configuración de botones ----
//    const float btnWidth = 200;
//    const float btnHeight = 50;
//    const float xCenter = screenWidth / 2.0f - btnWidth / 2;
//
//    Button btnVerPaquetes = { {xCenter, 130, btnWidth, btnHeight}, "Ver paquetes" };
//    Button btnAgregar = { {xCenter, 200, btnWidth, btnHeight}, "Agregar paquete" };
//    Button btnAgregarHotel = { {xCenter, 270, btnWidth, btnHeight}, "Agregar hotel" };
//    Button btnAgregarVuelo = { {xCenter, 340, btnWidth, btnHeight}, "Agregar vuelo" };
//    Button btnSalir = { {xCenter, 410, btnWidth, btnHeight}, "Cerrar sesion" };
//
//    // Colores del menú admin
//    const Color baseColor = WHITE;
//    const Color hoverColor = LIGHTGRAY;
//    const Color borderColor = AZUL;
//    const Color salirBase = Color{ 255, 0, 0, 255 };
//    const Color salirHover = Color{ 190, 0, 0, 255 };
//
//    while (!WindowShouldClose()) {
//
//        Vector2 mouse = GetMousePosition();
//
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // ---- Encabezado ----
//        DrawTextEx(
//            font,
//            TextFormat("Bienvenido, %s (ADMIN)", admin.getNombre().c_str()),
//            { 20, 20 }, 20, 1.0f, DARKBLUE
//        );
//
//        DrawTextEx(
//            font,
//            "Menu del Administrador",
//            {
//                screenWidth / 2 - MeasureTextEx(font, "Menu del Administrador", 40, 1).x / 2,
//                80
//            },
//            40, 1.0f, AZUL
//        );
//
//        // ---- BOTONES ----
//        // (Cada botón usa el componente DrawButton)
//
//        if (DrawButton(btnVerPaquetes, font, baseColor, hoverColor, AZUL))
//            return VER_PAQUETES;
//
//        if (DrawButton(btnAgregar, font, baseColor, hoverColor, AZUL))
//            return AGREGAR_PAQUETE;
//
//        if (DrawButton(btnAgregarHotel, font, baseColor, hoverColor, AZUL))
//            return AGREGAR_HOTEL;
//
//        if (DrawButton(btnAgregarVuelo, font, baseColor, hoverColor, AZUL))
//            return AGREGAR_VUELO;
//
//        // Botón especial rojo para salir
//        if (DrawButton(btnSalir, font, salirBase, salirHover, WHITE))
//            return LOGIN;
//
//        EndDrawing();
//    }
//
//    return LOGIN;
//}
//
//
//Estado MostrarPaquetesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo) {
//
//    std::vector<Paquete> paquetes = LoadPaquetes("datos/paquetes.json");
//
//    Rectangle regresarBtn = {
//        10,
//        screenHeight - 40,
//        MeasureTextEx(font, "<- Regresar", 20, 1).x + 15,
//        30
//    };
//
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//
//    float offsetY = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    bool mostrarConfirmacion = false;
//    int confirmFrames = 120;
//
//    while (!WindowShouldClose()) {
//
//        // ---------------- SCROLL ----------------
//        float maxOffset = std::max(0.0f, paquetes.size() * 100.0f - cuadroFondo.height);
//        offsetY -= GetMouseWheelMove() * scrollSpeed;
//        if (IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
//        if (IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//
//        if (offsetY < 0) offsetY = 0;
//        if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // --------------- CONFIRMACIÓN ---------------
//        if (mostrarConfirmacion) {
//            BeginDrawing();
//            DrawConfirmacion(font, fondo);
//            confirmFrames--;
//            if (confirmFrames <= 0) mostrarConfirmacion = false;
//            EndDrawing();
//            continue;
//        }
//
//        // ---------------- DRAW MAIN UI ----------------
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(
//            font,
//            "Selecciona un paquete para reservar",
//            {
//                screenWidth / 2 - MeasureTextEx(font,
//                "Selecciona un paquete para reservar", 30, 1).x / 2,
//                20
//            },
//            30,
//            1,
//            DARKGRAY
//        );
//
//        DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//
//
//        // ---------------- LISTA DE PAQUETES ----------------
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        float yBase = cuadroFondo.y + 30;
//
//        for (int i = 0; i < paquetes.size(); i++) {
//
//            Rectangle card = {
//                cuadroFondo.x + 15,
//                yBase + i * 100 - offsetY,
//                cuadroFondo.width - 30,
//                80
//            };
//
//            if (card.y + card.height < cuadroFondo.y || card.y > cuadroFondo.y + cuadroFondo.height)
//                continue;
//
//            if (DrawPaqueteCard(paquetes[i], card, font)) {
//                GuardarReserva(correoUsuario, paquetes[i]);
//                mostrarConfirmacion = true;
//                confirmFrames = 120;
//            }
//        }
//
//        EndScissorMode();
//
//
//        // ---------------- BOTÓN REGRESAR ----------------
//        bool hoverRegresar = CheckCollisionPointRec(GetMousePosition(), regresarBtn);
//
//        DrawRectangleRounded(regresarBtn, 10, 5, hoverRegresar ? Color{ 190,0,0,255 } : RED);
//        DrawTextEx(font, "<- Regresar", { regresarBtn.x + 5, regresarBtn.y + 5 }, 20, 1.0f,
//            hoverRegresar ? GRAY : WHITE);
//
//        if (hoverRegresar && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
//            return MENU;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//Estado MostrarHotelesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo)
//{
//    // --- Cargar hoteles ---
//    std::vector<Hotel> hoteles = LoadHoteles("datos/hoteles.json");
//
//    // --- Layout básico ---
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//    Rectangle regresar = {
//        10,
//        screenHeight - 35,
//        MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
//        MeasureTextEx(font, "<- Regresar", 20, 1).y + 5
//    };
//
//    // --- Scroll ---
//    float offsetY = 0.0f;
//    const float cardHeight = 100.0f;
//    const float scrollSpeed = 10.0f;
//
//    while (!WindowShouldClose())
//    {
//        BeginDrawing();
//
//        // =============================
//        // Render del marco general
//        // =============================
//        DrawMarcoHoteles(font, fondo, cuadroFondo);
//
//        // =============================
//        // Control de scroll
//        // =============================
//        float maxOffset = std::max(0.0f, (float)hoteles.size() * cardHeight - cuadroFondo.height);
//
//        if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//        if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP))   offsetY -= scrollSpeed;
//
//        if (offsetY < 0.0f) offsetY = 0.0f;
//        else if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // =============================
//        // SCISSOR: dibujar solo dentro del cuadro
//        // =============================
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        for (int i = 0; i < hoteles.size(); ++i) {
//            Rectangle tarjeta = { 100, 100 + i * cardHeight - offsetY, 600, 80 };
//
//            if (DrawHotelCard(hoteles[i], tarjeta, font)) {
//                EndScissorMode();
//                MostrarReservarHotel(hoteles[i], font, correoUsuario, fondo);
//                break;
//            }
//        }
//
//        EndScissorMode();
//
//        // =============================
//        // Botón regresar
//        // =============================
//        if (DrawBotonRegresar(font, regresar))
//            return MENU;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//Estado MostrarReservarHotel(Hotel hotel, Font font, const std::string& correoUsuario, Texture2D fondo)
//{
//    // --- Componentes UI ---
//    InputField fechaField{
//        { 260, 145, 200, 30 }, {}, 0, true, false
//    };
//    InputField diasField{
//        { 530, 145, 80, 30 }, {}, 0, false, false
//    };
//    strcpy_s(diasField.buffer, "1");
//    diasField.length = 1;
//
//    Button btnConfirmar{
//        { 520, 190, 150, 40 },
//        "Confirmar"
//    };
//
//    Button btnRegresar{
//        { 10, screenHeight - 40, 150, 32 },
//        "<- Regresar"
//    };
//
//    bool mostrarConfirmacion = false;
//    int framesConfirmacion = 120;
//
//    while (!WindowShouldClose())
//    {
//        BeginDrawing();
//        ClearBackground(WHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // --- TÍTULO ---
//        DrawTextEx(font, "Reservar Hotel",
//            { screenWidth / 2 - MeasureTextEx(font, "Reservar Hotel", 40, 1).x / 2, 20 },
//            40, 1, BLACK);
//
//        // --- TARJETA HOTEL ---
//        Rectangle card = { 100, 80, 600, 80 };
//        DrawRectangleRec(card, LIGHTGRAY);
//        DrawRectangleLinesEx(card, 2, BLACK);
//
//        std::string info = TextFormat(
//            "Hotel: %s | Ciudad: %s | Precio: $%.2f",
//            hotel.getNombre().c_str(),
//            hotel.getCiudad().c_str(),
//            hotel.getPrecioPorNoche()
//        );
//
//        DrawTextEx(font, info.c_str(), { 110, 110 }, 18, 1, BLACK);
//
//        // --- CAMPOS ---
//        DrawTextEx(font, "Fecha:", { 200, 150 }, 18, 1, BLACK);
//        DrawInputField(fechaField, font);
//
//        DrawTextEx(font, "Días:", { 480, 150 }, 18, 1, BLACK);
//        DrawInputField(diasField, font);
//
//        // --- TOTAL ---
//        float total = atoi(diasField.buffer) * hotel.getPrecioPorNoche();
//        DrawTextEx(font, TextFormat("Total: %.2f", total), { 110, 170 }, 20, 1, BLACK);
//
//        // --- FOCUS POR TAB ---
//        if (IsKeyPressed(KEY_TAB)) {
//            fechaField.isActive = !fechaField.isActive;
//            diasField.isActive = !diasField.isActive;
//        }
//
//        // --- FOCUS POR CLIC ---
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
//        {
//            Vector2 mp = GetMousePosition();
//            fechaField.isActive = CheckCollisionPointRec(mp, fechaField.box);
//            diasField.isActive = CheckCollisionPointRec(mp, diasField.box);
//        }
//
//        // --- INPUT ---
//        UpdateInput(fechaField);
//        UpdateInput(diasField);
//
//        // --- BOTÓN CONFIRMAR ---
//        if (DrawButton(btnConfirmar, font, GREEN, DARKGREEN, WHITE))
//        {
//            ReservaHotel reserva(correoUsuario, hotel, fechaField.buffer, atoi(diasField.buffer));
//
//            std::string archivo = "datos/reservasHotel_" + correoUsuario + ".json";
//            nlohmann::json jArr = nlohmann::json::array();
//
//            std::ifstream rIn(archivo);
//            if (rIn.is_open()) { rIn >> jArr; }
//            rIn.close();
//
//            jArr.push_back(reserva.to_json());
//
//            std::ofstream rOut(archivo);
//            rOut << jArr.dump(4);
//            rOut.close();
//
//            mostrarConfirmacion = true;
//            framesConfirmacion = 120;
//        }
//
//        // --- BOTÓN REGRESAR ---
//        if (DrawButton(btnRegresar, font, RED, Color{ 190,0,0,255 }, WHITE)) {
//            return MENU;
//        }
//
//        // --- PANTALLA DE CONFIRMACIÓN ---
//        if (mostrarConfirmacion)
//        {
//            if (framesConfirmacion <= 0) { mostrarConfirmacion = false; }
//            else framesConfirmacion--;
//
//            DrawConfirmacion(font, fondo);
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//Estado MostrarVuelosDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo) {
//
//    // -----------------------------
//    // CARGA DE VUELOS
//    // -----------------------------
//    std::vector<Vuelo> vuelos;
//    {
//        std::ifstream archivo("datos/vuelos.json");
//        if (archivo.is_open()) {
//            nlohmann::json j;
//            archivo >> j;
//            for (const auto& h : j)
//                vuelos.push_back(Vuelo().from_json(h.at("vuelo")));
//        }
//    }
//
//    // -----------------------------
//    // UI CONFIG
//    // -----------------------------
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//
//    Button btnRegresar{
//        Rectangle{ 10, screenHeight - 35,
//        MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
//        MeasureTextEx(font, "<- Regresar", 20, 1).y + 5 },
//        "<- Regresar"
//    };
//
//    // Confirmación
//    bool mostrarConfirmacion = false;
//    int framesConfirmacion = 0;
//
//    // Scroll
//    float offsetY = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    // -----------------------------
//    // LOOP PRINCIPAL
//    // -----------------------------
//    while (!WindowShouldClose()) {
//
//        // ================================
//        // UPDATE
//        // ================================
//        float maxOffset = std::max(
//            0.0f,
//            static_cast<float>(vuelos.size() * 100 - cuadroFondo.height)
//        );
//
//        // Scroll
//        if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//        if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
//
//        if (offsetY < 0.0f) offsetY = 0.0f;
//        else if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // ================================
//        // DRAW
//        // ================================
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Marco principal
//        DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(
//            font,
//            "Selecciona un vuelo para reservar",
//            { screenWidth / 2 - MeasureTextEx(font, "Selecciona un vuelo para reservar", 30, 1).x / 2, 20 },
//            30, 1, DARKGRAY
//        );
//
//        // -----------------------------
//        // MOSTRAR CONFIRMACIÓN (overlay)
//        // -----------------------------
//        if (mostrarConfirmacion && framesConfirmacion > 0) {
//            ClearBackground(WHITE);
//            DrawTexture(fondo, 0, 0, WHITE);
//
//            std::string msg = "Reserva realizada con exito!";
//            DrawTextEx(
//                font,
//                msg.c_str(),
//                { screenWidth / 2 - MeasureTextEx(font, msg.c_str(), 30, 1).x / 2,
//                  screenHeight / 2 - 15 },
//                30, 1, GREEN
//            );
//
//            framesConfirmacion--;
//            EndDrawing();
//            continue;
//        }
//
//        // -----------------------------
//        // LISTA SCROLLEABLE
//        // -----------------------------
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        for (int i = 0; i < vuelos.size(); ++i) {
//
//            Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };
//            const Vuelo& v = vuelos[i];
//
//            // Hover
//            Color color = CheckCollisionPointRec(GetMousePosition(), rect) ? GRAY : LIGHTGRAY;
//
//            DrawRectangleRec(rect, color);
//            DrawRectangleLinesEx(rect, 2, BLACK);
//
//            DrawTextEx(
//                font,
//                TextFormat("Origen: %s | Destino: %s | Fecha: %s | Hora: %s | Precio: %.2f",
//                    v.getOrigen().c_str(),
//                    v.getDestino().c_str(),
//                    v.getFecha().c_str(),
//                    v.getHora().c_str(),
//                    v.getPrecio()),
//                { 110, rect.y + 10 },
//                18, 1, BLACK
//            );
//
//            // CLICK – RESERVAR
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rect)) {
//
//                // -----------------------------
//                // GUARDAR RESERVA
//                // -----------------------------
//                ReservaVuelo reserva(correoUsuario, v);
//
//                std::string filename = "datos/reservasVuelo_" + correoUsuario + ".json";
//                nlohmann::json jArr = nlohmann::json::array();
//
//                std::ifstream rIn(filename);
//                if (rIn.is_open())
//                    rIn >> jArr;
//
//                jArr.push_back(reserva.to_json());
//
//                std::ofstream rOut(filename);
//                rOut << jArr.dump(4);
//
//                mostrarConfirmacion = true;
//                framesConfirmacion = 120;
//            }
//        }
//
//        EndScissorMode();
//
//        // -----------------------------
//        // BOTÓN REGRESAR
//        // -----------------------------
//        if (DrawButton(
//            btnRegresar, font,
//            Color{ 255,0,0,255 },      // base
//            Color{ 190,0,0,255 },      // hover
//            WHITE                      // text
//        )) {
//            return MENU;
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//Estado MostrarReservasUsuario(const std::string& correoUsuario, Font font, Texture2D fondo) {
//
//    // ------ CARGA PAQUETES ------
//    std::vector<ReservaPaquete> paquetes;
//    {
//        std::ifstream archivo("datos/reservas_" + correoUsuario + ".json");
//        if (archivo.is_open()) {
//            nlohmann::json j; archivo >> j;
//            for (auto& r : j) paquetes.push_back(ReservaPaquete().from_json(r));
//        }
//    }
//
//    // ------ CARGA HOTELES ------
//    std::vector<ReservaHotel> hoteles;
//    {
//        std::ifstream archivo("datos/reservasHotel_" + correoUsuario + ".json");
//        if (archivo.is_open()) {
//            nlohmann::json j; archivo >> j;
//            for (auto& r : j) hoteles.push_back(ReservaHotel().from_json(r));
//        }
//    }
//
//    // ------ CARGA VUELOS ------
//    std::vector<ReservaVuelo> vuelos;
//    {
//        std::ifstream archivo("datos/reservasVuelo_" + correoUsuario + ".json");
//        if (archivo.is_open()) {
//            nlohmann::json j; archivo >> j;
//            for (auto& r : j) vuelos.push_back(ReservaVuelo().from_json(r));
//        }
//    }
//
//    Rectangle regresar = { 10, screenHeight - 35,
//        MeasureTextEx(font, "<- Regresar", 20, 1).x + 10,
//        MeasureTextEx(font, "<- Regresar", 20, 1).y + 5 };
//
//    Rectangle cuadroPaquetes = { 80, 105, 200, 350 };
//    Rectangle cuadroHoteles = { 300, 105, 200, 350 };
//    Rectangle cuadroVuelos = { 520, 105, 200, 350 };
//
//    const float altoReserva = 100.0f;
//    const float scrollSpeed = 12.0f;
//
//    float offsetPaquetes = 0, offsetHoteles = 0, offsetVuelos = 0;
//
//    auto limiteScroll = [&](int cantidad, float altoCaja) {
//        return std::max(0.0f, cantidad * altoReserva - altoCaja);
//        };
//
//    while (!WindowShouldClose()) {
//
//        Vector2 mouse = GetMousePosition();
//        float wheel = GetMouseWheelMove();
//
//        // -------- SCROLL PAQUETES --------
//        if (CheckCollisionPointRec(mouse, cuadroPaquetes)) {
//            offsetPaquetes -= wheel * scrollSpeed;
//            offsetPaquetes = clampFloat(offsetPaquetes, 0.0f,
//                limiteScroll(paquetes.size(), cuadroPaquetes.height));
//        }
//
//        // -------- SCROLL HOTELES --------
//        if (CheckCollisionPointRec(mouse, cuadroHoteles)) {
//            offsetHoteles -= wheel * scrollSpeed;
//            offsetHoteles = clampFloat(offsetHoteles, 0.0f,
//                limiteScroll(hoteles.size(), cuadroHoteles.height));
//        }
//
//        // -------- SCROLL VUELOS --------
//        if (CheckCollisionPointRec(mouse, cuadroVuelos)) {
//            offsetVuelos -= wheel * scrollSpeed;
//            offsetVuelos = clampFloat(offsetVuelos, 0.0f,
//                limiteScroll(vuelos.size(), cuadroVuelos.height));
//        }
//
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Tus Reservas",
//            { screenWidth / 2 - MeasureTextEx(font, "Tus Reservas", 30, 1).x / 2, 20 },
//            30, 1, BLACK);
//
//        // ---------- TÍTULOS Y MARCOS ----------
//        DrawTextEx(font, "Paquetes:", { 80, 80 }, 25, 1, BLACK);
//        DrawRectangleRounded(cuadroPaquetes, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroPaquetes, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Hoteles:", { 300, 80 }, 25, 1, BLACK);
//        DrawRectangleRounded(cuadroHoteles, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroHoteles, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Vuelos:", { 520, 80 }, 25, 1, BLACK);
//        DrawRectangleRounded(cuadroVuelos, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroVuelos, 0.15f, 1, 2, AZUL);
//
//        if (paquetes.empty() && hoteles.empty() && vuelos.empty()) {
//            DrawText("No tienes reservas registradas.", 250, 150, 20, GRAY);
//        }
//
//        // ============================================================
//        //                      LISTA PAQUETES
//        // ============================================================
//        BeginScissorMode(cuadroPaquetes.x, cuadroPaquetes.y, cuadroPaquetes.width, cuadroPaquetes.height);
//        for (size_t i = 0; i < paquetes.size(); i++) {
//            float y = cuadroPaquetes.y + i * altoReserva + 5 - offsetPaquetes;
//
//            Rectangle card = { cuadroPaquetes.x + 5, y, cuadroPaquetes.width - 10, 80 };
//            DrawRectangleRec(card, LIGHTGRAY);
//            DrawRectangleLinesEx(card, 2, BLACK);
//
//            const auto& r = paquetes[i].getPaquete();
//
//            DrawTextEx(font, TextFormat(
//                "Destino: %s\nHotel: %s\nFecha: %s\nTotal: $%.2f",
//                r.getVuelo().getDestino().c_str(),
//                r.getHotel().getNombre().c_str(),
//                r.getVuelo().getFecha().c_str(),
//                r.getPrecioTotal()),
//                { card.x + 5, card.y + 5 }, 16, 1, BLACK);
//        }
//        EndScissorMode();
//
//        // ============================================================
//        //                      LISTA HOTELES
//        // ============================================================
//        BeginScissorMode(cuadroHoteles.x, cuadroHoteles.y, cuadroHoteles.width, cuadroHoteles.height);
//        for (size_t i = 0; i < hoteles.size(); i++) {
//            float y = cuadroHoteles.y + i * altoReserva + 5 - offsetHoteles;
//
//            Rectangle card = { cuadroHoteles.x + 5, y, cuadroHoteles.width - 10, 80 };
//            DrawRectangleRec(card, LIGHTGRAY);
//            DrawRectangleLinesEx(card, 2, BLACK);
//
//            const auto& r = hoteles[i];
//            const auto& h = r.getHotel();
//
//            DrawTextEx(font, TextFormat(
//                "Hotel: %s\nCiudad: %s\nDias: %d\nPrecio: $%.2f",
//                h.getNombre().c_str(),
//                h.getCiudad().c_str(),
//                r.getDias(),
//                h.getPrecioPorNoche() * r.getDias()),
//                { card.x + 5, card.y + 5 }, 16, 1, BLACK);
//        }
//        EndScissorMode();
//
//        // ============================================================
//        //                       LISTA VUELOS
//        // ============================================================
//        BeginScissorMode(cuadroVuelos.x, cuadroVuelos.y, cuadroVuelos.width, cuadroVuelos.height);
//        for (size_t i = 0; i < vuelos.size(); i++) {
//
//            float y = cuadroVuelos.y + i * altoReserva + 5 - offsetVuelos;
//
//            Rectangle card = { cuadroVuelos.x + 5, y, cuadroVuelos.width - 10, 95 };
//            DrawRectangleRec(card, LIGHTGRAY);
//            DrawRectangleLinesEx(card, 2, BLACK);
//
//            const auto& v = vuelos[i].getVuelo();
//
//            DrawTextEx(font, TextFormat(
//                "Origen: %s\nDestino: %s\nFecha: %s\nHora: %s\nPrecio: $%.2f",
//                v.getOrigen().c_str(),
//                v.getDestino().c_str(),
//                v.getFecha().c_str(),
//                v.getHora().c_str(),
//                v.getPrecio()),
//                { card.x + 5, card.y + 5 }, 16, 1, BLACK);
//        }
//        EndScissorMode();
//
//        // ============================================================
//        //                       BOTÓN REGRESAR
//        // ============================================================
//        if (CheckCollisionPointRec(mouse, regresar)) {
//            DrawRectangleRounded(regresar, 10, 5, { 190,0,0,255 });
//            DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2 }, 20, 1, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return MENU;
//        }
//        else {
//            DrawRectangleRounded(regresar, 10, 5, { 255,0,0,255 });
//            DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2 }, 20, 1, WHITE);
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//Estado MostrarAgregarPaquete(Font font, Texture2D fondo) {
//    // Reemplazamos los char arrays por InputField para mantener la lógica y evitar duplicación.
//    // Sin embargo si quieres que estos campos sigan siendo C-strings para serializar tal y como tenías, al final copiamos buffers.c_str() a json.
//
//    const float recX = 200.0f;
//    const float recY = 80.0f;
//    const float recW = 400.0f;
//    const float recH = 500.0f;
//    Rectangle recFondo = { recX, recY, recW, recH };
//
//    // Creamos 8 InputFields (origen,destino,fecha,hora,precioVuelo,hotelNombre,hotelCiudad,precioHotel)
//    std::vector<InputField> fields(8);
//    for (int i = 0; i < 8; ++i) {
//        fields[i].box = { recFondo.x + 10, recFondo.y + 40 + i * 55, recFondo.width - 20, 30 };
//        fields[i].isActive = false;
//        fields[i].length = 0;
//        fields[i].isPassword = false;
//    }
//    // pts: position adjustments for labels will be manual in rendering
//
//    // Limites de caracteres por campo (similar a tu switch anterior)
//    const int limits[8] = { 29, 29, 19, 9, 14, 29, 29, 14 };
//
//    // Botones
//    Vector2 agregarSize = MeasureTextEx(font, "Agregar", 20, 1.0f);
//    Rectangle btnGuardar = { recFondo.x + recFondo.width - agregarSize.x - 30, recFondo.y + recFondo.height - 50, agregarSize.x + 20, agregarSize.y + 10 };
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//
//    bool guardado = false;
//
//    // Active initial focus = origen
//    int focus = 0;
//    fields[focus].isActive = true;
//
//    while (!WindowShouldClose()) {
//        // INPUT
//        if (IsKeyPressed(KEY_TAB)) {
//            fields[focus].isActive = false;
//            focus = (focus + 1) % (int)fields.size();
//            fields[focus].isActive = true;
//        }
//
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            Vector2 m = GetMousePosition();
//            bool clickedAny = false;
//            for (int i = 0; i < (int)fields.size(); ++i) {
//                if (CheckCollisionPointRec(m, fields[i].box)) {
//                    fields[focus].isActive = false;
//                    focus = i;
//                    fields[focus].isActive = true;
//                    clickedAny = true;
//                    break;
//                }
//            }
//            if (!clickedAny) {
//                // click fuera -> no change (same as before)
//            }
//        }
//
//        // Actualizamos solo el campo activo pero limitamos longitud por campo
//        // Reimplementamos UpdateInput con límite personalizado aquí para respetar limits[]
//        {
//            InputField& f = fields[focus];
//            if (f.isActive) {
//                int key = GetCharPressed();
//                while (key > 0) {
//                    if (key >= 32 && key <= 125 && f.length < limits[focus] && f.length < MAX_INPUT_CHARS) {
//                        f.buffer[f.length++] = (char)key;
//                        f.buffer[f.length] = '\0';
//                    }
//                    key = GetCharPressed();
//                }
//                if (IsKeyPressed(KEY_BACKSPACE) && f.length > 0) {
//                    f.buffer[--f.length] = '\0';
//                }
//            }
//        }
//
//        // Guardar con botón o click
//        bool guardarHover = CheckCollisionPointRec(GetMousePosition(), btnGuardar);
//        bool guardarClicked = guardarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
//
//        if (guardarClicked) {
//            // Validación simple: al menos origen y destino no vacíos
//            if (strlen(fields[0].buffer) > 0 && strlen(fields[1].buffer) > 0) {
//                // Construir JSON del paquete (igual lógica que tenías)
//                nlohmann::json paquete = {
//                    {"vuelo", {
//                        {"origen", std::string(fields[0].buffer)},
//                        {"destino", std::string(fields[1].buffer)},
//                        {"fecha", std::string(fields[2].buffer)},
//                        {"hora",  std::string(fields[3].buffer)},
//                        {"precio", atof(fields[4].buffer)}
//                    }},
//                    {"hotel", {
//                        {"nombre", std::string(fields[5].buffer)},
//                        {"ciudad", std::string(fields[6].buffer)},
//                        {"precioPorNoche", atof(fields[7].buffer)}
//                    }},
//                    {"precioTotal", atof(fields[4].buffer) + atof(fields[7].buffer)}
//                };
//
//                // Leer, anexar y escribir archivo
//                std::ifstream in("datos/paquetes.json");
//                nlohmann::json jArray = nlohmann::json::array();
//                if (in.is_open()) {
//                    in >> jArray;
//                    in.close();
//                }
//                jArray.push_back(paquete);
//                std::ofstream out("datos/paquetes.json");
//                out << jArray.dump(4);
//                out.close();
//
//                guardado = true;
//            }
//            else {
//                // Podrías mostrar un mensaje de error si quieres; mantengo simple.
//                guardado = false;
//            }
//        }
//
//        // Botón regresar
//        bool regresarHover = CheckCollisionPointRec(GetMousePosition(), regresar);
//        bool regresarClicked = regresarHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
//        if (regresarClicked) return MENU;
//
//        // RENDER
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Título y marco
//        const char* titulo = "Agregar nuevo vuelo";
//        Vector2 tSize = MeasureTextEx(font, titulo, 28, 1.0f);
//        DrawTextEx(font, titulo, { screenWidth / 2.0f - tSize.x / 2.0f, 30 }, 28, 1.0f, AZUL);
//
//        DrawRectangleRounded(recFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(recFondo, 0.15f, 1, 2, AZUL);
//
//        // Labels y campos (posiciones ajustadas para mantener UX parecido)
//        const char* labels[8] = {
//            "Origen:", "Destino:", "Fecha (YYYY-MM-DD):", "Hora (HH:MM):",
//            "Precio vuelo:", "Hotel:", "Ciudad hotel:", "Precio por noche:"
//        };
//
//        for (int i = 0; i < 8; ++i) {
//            float labelY = recFondo.y + 40 + i * 55 - 25;
//            DrawTextEx(font, labels[i], { recFondo.x + 10, labelY }, 20, 1.0f, GRAY);
//            DrawInputField(fields[i], font);
//        }
//
//        if (guardado) {
//            DrawText("Paquete guardado!", recFondo.x + 30, recFondo.y + recFondo.height - 90, 20, GREEN);
//        }
//
//        // Botón Agregar (hover & click feedback)
//        if (guardarHover) {
//            DrawRectangleRounded(btnGuardar, 10, 5, DARKGREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1.0f, LIGHTGRAY);
//        }
//        else {
//            DrawRectangleRounded(btnGuardar, 10, 5, GREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1.0f, WHITE);
//        }
//
//        // Botón regresar (reutilizando tu estilo)
//        if (regresarHover) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color{ 190,0,0,255 });
//            DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, GRAY);
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color{ 255,0,0,255 });
//            DrawTextEx(font, "<- Regresar", { regresar.x + 5, regresar.y + 2.5f }, 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//Estado MostrarAgregarHotel(Font font, Texture2D fondo) {
//    // --- Crear campos reutilizando InputField ---
//    InputField nombreField = { { 210, 120, 380, 30 } };
//    InputField ciudadField = { { 210, 175, 380, 30 } };
//    InputField precioField = { { 210, 230, 380, 30 } };
//
//    nombreField.isActive = true;     // Campo inicial
//    precioField.isPassword = false;
//
//    // Marco general
//    Rectangle marco = { 200, 80, 400, 220 };
//    Rectangle btnRegresar = { 10, screenHeight - 35,
//        MeasureTextEx(font, "<- Regresar", 20, 1).x + 15, 30 };
//
//    Button btnGuardar;
//    btnGuardar.text = "Agregar";
//    btnGuardar.box = MakeButtonRectCentered(400, 270, font, "Agregar");
//
//    bool guardado = false;
//
//    while (!WindowShouldClose())
//    {
//        // --- INPUT HANDLING ---
//        UpdateInput(nombreField);
//        UpdateInput(ciudadField);
//        UpdateInput(precioField);
//
//        // Tab para cambiar campo
//        if (IsKeyPressed(KEY_TAB)) {
//            if (nombreField.isActive) {
//                nombreField.isActive = false;
//                ciudadField.isActive = true;
//            }
//            else if (ciudadField.isActive) {
//                ciudadField.isActive = false;
//                precioField.isActive = true;
//            }
//            else {
//                precioField.isActive = false;
//                nombreField.isActive = true;
//            }
//        }
//
//        // Click para activar campo
//        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//            Vector2 mp = GetMousePosition();
//            nombreField.isActive = CheckCollisionPointRec(mp, nombreField.box);
//            ciudadField.isActive = CheckCollisionPointRec(mp, ciudadField.box);
//            precioField.isActive = CheckCollisionPointRec(mp, precioField.box);
//        }
//
//        // --- DRAW ---
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Título
//        DrawTextEx(font, "Agregar nuevo hotel",
//            { screenWidth / 2 - MeasureTextEx(font, "Agregar nuevo hotel", 28, 1).x / 2, 30 },
//            28, 1, AZUL);
//
//        // Marco blanco
//        DrawRectangleRounded(marco, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(marco, 0.15f, 1, 2, AZUL);
//
//        // Labels
//        DrawTextEx(font, "Hotel:", { 210, 100 }, 20, 1, DARKGRAY);
//        DrawTextEx(font, "Ciudad:", { 210, 155 }, 20, 1, DARKGRAY);
//        DrawTextEx(font, "Precio por noche:", { 210, 210 }, 20, 1, DARKGRAY);
//
//        // Campos
//        DrawInputField(nombreField, font);
//        DrawInputField(ciudadField, font);
//        DrawInputField(precioField, font);
//
//        // Mensaje de guardado
//        if (guardado)
//            DrawTextEx(font, "Hotel guardado!", { 300, 440 }, 20, 1, GREEN);
//
//        // --- BOTÓN GUARDAR ---
//        if (DrawButton(btnGuardar, font, GREEN, DARKGREEN, WHITE)) {
//            float precio = atof(precioField.buffer);
//
//            nlohmann::json nuevoHotel = {
//                {"hotel", {
//                    {"nombre", nombreField.buffer},
//                    {"ciudad", ciudadField.buffer},
//                    {"precioPorNoche", precio}
//                }}
//            };
//
//            nlohmann::json arr = nlohmann::json::array();
//
//            std::ifstream in("datos/hoteles.json");
//            if (in.is_open()) {
//                in >> arr;
//                in.close();
//            }
//
//            arr.push_back(nuevoHotel);
//
//            std::ofstream out("datos/hoteles.json");
//            out << arr.dump(4);
//
//            guardado = true;
//        }
//
//        // --- BOTÓN REGRESAR ---
//        if (DrawBotonRegresar(font, btnRegresar))
//            return MENU;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//Estado MostrarAgregarVuelo(Font font, Texture2D fondo)
//{
//    // --- Layout general ---
//    Rectangle panel = { 200, 80, 400, 360 };
//    float x = panel.x + 10;
//    float w = panel.width - 20;
//    const float h = 30;
//
//    // --- Configuración de campos ---
//    InputField origen{ { x, 130, w, h } };
//    InputField destino{ { x, 180, w, h } };
//    InputField fecha{ { x, 230, w, h } };
//    InputField hora{ { x, 280, w, h } };
//    InputField precio{ { x, 330, w, h } };
//
//    std::vector<InputField*> campos = { &origen, &destino, &fecha, &hora, &precio };
//    int campoActivo = 0;
//    campos[campoActivo]->isActive = true;
//
//    // Botón guardar y regresar
//    Button btnGuardar{ MakeButtonRectCentered(panel.x + panel.width / 2, 380, font, "Agregar"), "Agregar" };
//    Button btnRegresar{ { 10, screenHeight - 35, 130, 30 }, "<- Regresar" };
//
//    bool guardado = false;
//
//    // --- Bucle de renderizado ---
//    while (!WindowShouldClose())
//    {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        // Panel
//        DrawRectangleRounded(panel, 0.15f, 4, WHITE);
//        DrawRectangleRoundedLinesEx(panel, 0.15f, 4, 2, AZUL);
//
//        DrawTextEx(font, "Agregar nuevo vuelo",
//            { screenWidth / 2 - MeasureTextEx(font, "Agregar nuevo vuelo", 26, 1).x / 2, 40 },
//            26, 1, AZUL);
//
//        // --- Etiquetas y campos ---
//        const char* labels[] = { "Origen:", "Destino:", "Fecha (YYYY-MM-DD):", "Hora (HH:MM):", "Precio:" };
//        for (int i = 0; i < campos.size(); i++)
//        {
//            float labelY = 105 + i * 50;
//            DrawTextEx(font, labels[i], { x, labelY }, 20, 1, DARKGRAY);
//
//            DrawInputField(*campos[i], font);
//
//            if (CheckCollisionPointRec(GetMousePosition(), campos[i]->box) &&
//                IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
//            {
//                campos[campoActivo]->isActive = false;
//                campoActivo = i;
//                campos[campoActivo]->isActive = true;
//            }
//        }
//
//        // TAB ? Cambiar campo
//        if (IsKeyPressed(KEY_TAB)) {
//            campos[campoActivo]->isActive = false;
//            campoActivo = (campoActivo + 1) % campos.size();
//            campos[campoActivo]->isActive = true;
//        }
//
//        // Escritura
//        for (auto* c : campos) UpdateInput(*c);
//
//        // --- Botón Guardar ---
//        if (DrawButton(btnGuardar, font, GREEN, DARKGREEN, WHITE))
//        {
//            bool vacio = false;
//            for (auto* c : campos)
//                if (c->length == 0) vacio = true;
//
//            if (!vacio)
//            {
//                nlohmann::json vuelo = {
//                    { "vuelo", {
//                        { "origen", origen.buffer },
//                        { "destino", destino.buffer },
//                        { "fecha", fecha.buffer },
//                        { "hora", hora.buffer },
//                        { "precio", atof(precio.buffer) }
//                    }}
//                };
//
//                std::ifstream in("datos/vuelos.json");
//                nlohmann::json arr = nlohmann::json::array();
//                if (in.is_open()) in >> arr;
//
//                arr.push_back(vuelo);
//                std::ofstream("datos/vuelos.json") << arr.dump(4);
//                guardado = true;
//            }
//        }
//
//        if (guardado)
//            DrawText("Vuelo guardado!", 280, 440, 20, GREEN);
//
//        // --- Botón regresar ---
//        if (DrawButton(btnRegresar, font, RED, Color{ 190,0,0,255 }, WHITE))
//            return MENU;
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//
//int main(void)
//{
//    InitWindow(screenWidth, screenHeight, "Agencia de Viajes - FlyNow");
//
//    Estado estado = LOGIN;
//    Usuario usuarioActual;
//
//    Font roboto = LoadFontEx("assets/font/Roboto-Medium.ttf", 40, NULL, 0);
//    // Carga la textura de fondo
//    Texture2D fondo1 = LoadTexture("assets/imagenes/fondoLogo.jpg");
//    Texture2D fondo2 = LoadTexture("assets/imagenes/fondo.jpg");
//    Texture2D fondo3 = LoadTexture("assets/imagenes/fondoSinLogo.jpg");
//    Texture2D fondo4 = LoadTexture("assets/imagenes/fondoLogoAvion.jpg");
//
//    SetTargetFPS(60);
//
//    while (!WindowShouldClose())
//    {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//
//        switch (estado) {
//        case LOGIN:
//            estado = MostrarLogin(usuarioActual, roboto, fondo2);
//            break;
//        case REGISTRO:
//            estado = MostrarRegistro(roboto, fondo2);
//            break;
//        case MENU:
//            if (usuarioActual.getTipo() == "usuario")
//                estado = MostrarMenuUsuario(usuarioActual, fondo4, roboto);
//            else
//                estado = MostrarMenuAdmin(usuarioActual, fondo4, roboto);
//            break;
//        case VER_PAQUETES:
//            estado = MostrarPaquetesDisponibles(usuarioActual.getCorreo(), roboto, fondo1);
//            break;
//        case VER_HOTELES:
//            estado = MostrarHotelesDisponibles(usuarioActual.getCorreo(), roboto, fondo1);
//            break;
//        case VER_VUELOS:
//            estado = MostrarVuelosDisponibles(usuarioActual.getCorreo(), roboto, fondo1);
//            break;
//        case VER_RESERVAS:
//            estado = MostrarReservasUsuario(usuarioActual.getCorreo(), roboto, fondo3);
//            break;
//        case AGREGAR_PAQUETE:
//            estado = MostrarAgregarPaquete(roboto, fondo1);
//            break;
//        case AGREGAR_HOTEL:
//            estado = MostrarAgregarHotel(roboto, fondo1);
//            break;
//        case AGREGAR_VUELO:
//            estado = MostrarAgregarVuelo(roboto, fondo1);
//            break;
//        }
//
//        EndDrawing();
//    }
//    UnloadTexture(fondo1);
//    UnloadTexture(fondo2);
//    UnloadTexture(fondo3);
//    UnloadTexture(fondo4);
//    UnloadFont(roboto);
//    CloseWindow();
//    return 0;
//}
