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
//void MostrarReservarHotel(Hotel hotel, Font font, const std::string& correoUsuario, Texture2D fondo);
//Estado MostrarRegistro(Font font, Texture2D fondo);
//Estado MostrarAgregarPaquete(Font font, Texture2D fondo);
//Estado MostrarAgregarHotel(Font font, Texture2D fondo);
//Estado MostrarAgregarVuelo(Font font, Texture2D fondo);
//
//Estado MostrarLogin(Usuario& usuarioActual, Font font, Texture2D fondo) {
//
//    Rectangle correoRec = { screenWidth / 2 - (250 / 2), 170, 250, 30 };
//    Rectangle contraRec = { screenWidth / 2 - (250 / 2), 225, 250, 30 };
//    Rectangle loginBtn = { contraRec.x + contraRec.width - MeasureTextEx(font, "Iniciar sesion", 20, 1.0f).x - 5, 300, MeasureTextEx(font, "Iniciar Sesion", 20, 1.0f).x + 10,  MeasureTextEx(font, "Iniciar Sesion", 20, 1.0f).y + 5 };
//    Rectangle registrarBtn = { contraRec.x, loginBtn.y, MeasureTextEx(font, "Crear cuenta", 20, 1.0f).x + 10,  MeasureTextEx(font, "Crear cuenta", 20, 1.0f).y + 5 };
//    char correo[MAX_INPUT_CHARS + 1] = { 0 };
//    char contrasena[MAX_INPUT_CHARS + 1] = { 0 };
//    int letraCountCorreo = 0;
//    int letraCountPass = 0;
//    bool typingCorreo = true;
//    bool typingPass = false;
//    bool loginExitoso = false;
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//
//        DrawTexture(fondo, 0, 0, WHITE);
//        DrawRectangleRounded(Rectangle({ screenWidth / 2 - correoRec.width / 2 - 15, 30, correoRec.width + 30, loginBtn.y + 10 }), 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(Rectangle({ screenWidth / 2 - correoRec.width / 2 - 15, 30, correoRec.width + 30, loginBtn.y + 10 }), 0.15f, 1, 2, AZUL);
//        DrawTextEx(font, "Inicio de Sesion", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Inicio de Sesion", 40, 1.0f).x / 2, 50 }), 40, 1.0f, AZUL);
//
//        DrawTextEx(font, "Correo:", Vector2({ correoRec.x, 150 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(correoRec, typingCorreo ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(correoRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, correo, Vector2({ correoRec.x + 5, 175 }), 20, 1.0f, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Contrasena:", Vector2({ contraRec.x, 205 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(contraRec, typingPass ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(contraRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        for (int i = 0; i < letraCountPass; i++) DrawTextEx(font, "*", Vector2({ contraRec.x + 5 + i * 10, 230 }), 20, 1.0f, Color({ 112, 112, 112, 255 }));
//
//        Rectangle botonRegistro = { screenWidth / 2.0f - 100, 350, 200, 30 };
//
//        if (IsKeyPressed(KEY_TAB)) {
//            typingCorreo = !typingCorreo;
//            typingPass = !typingPass;
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), correoRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            typingCorreo = true;
//            typingPass = false;
//        }
//        else if (CheckCollisionPointRec(GetMousePosition(), contraRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            typingCorreo = false;
//            typingPass = true;
//        }
//
//
//        if ((CheckCollisionPointRec(GetMousePosition(), loginBtn))) {
//            DrawRectangleRounded(loginBtn, 10.0f, 5, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Iniciar sesion", Vector2({ loginBtn.x + 5, loginBtn.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                loginExitoso = usuarioActual.verificarCredenciales(correo, contrasena, usuarioActual);
//                if (loginExitoso)
//                    return MENU;
//            }
//        }
//        else
//        {
//            DrawRectangleRounded(loginBtn, 10.0f, 5, AZUL);
//            DrawTextEx(font, "Iniciar sesion", Vector2({ loginBtn.x + 5, loginBtn.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        if ((CheckCollisionPointRec(GetMousePosition(), registrarBtn))) {
//            DrawRectangleRounded(registrarBtn, 10.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(registrarBtn, 10.0f, 5, 2.0f, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Crear cuenta", Vector2({ registrarBtn.x + 5, registrarBtn.y + 2.5f }), 20, 1.0f, Color({ 15, 36, 137, 255 }));
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return REGISTRO;
//            }
//        }
//        else
//        {
//            DrawRectangleRounded(registrarBtn, 10.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(registrarBtn, 10.0f, 5, 2.0f, AZUL);
//            DrawTextEx(font, "Crear cuenta", Vector2({ registrarBtn.x + 5, registrarBtn.y + 2.5f }), 20, 1.0f, AZUL);
//        }
//
//        if (typingCorreo) {
//            int key = GetCharPressed();
//            while (key > 0 && letraCountCorreo < MAX_INPUT_CHARS) {
//                if ((key >= 32) && (key <= 125)) {
//                    correo[letraCountCorreo] = (char)key;
//                    correo[letraCountCorreo + 1] = '\0';
//                    letraCountCorreo++;
//                }
//                key = GetCharPressed();
//            }
//            if (IsKeyPressed(KEY_BACKSPACE)) {
//                letraCountCorreo--;
//                if (letraCountCorreo < 0) letraCountCorreo = 0;
//                correo[letraCountCorreo] = '\0';
//            }
//        }
//
//        if (typingPass) {
//            int key = GetCharPressed();
//            while (key > 0 && letraCountPass < MAX_INPUT_CHARS) {
//                if ((key >= 32) && (key <= 125)) {
//                    contrasena[letraCountPass] = (char)key;
//                    contrasena[letraCountPass + 1] = '\0';
//                    letraCountPass++;
//                }
//                key = GetCharPressed();
//            }
//            if (IsKeyPressed(KEY_BACKSPACE)) {
//                letraCountPass--;
//                if (letraCountPass < 0) letraCountPass = 0;
//                contrasena[letraCountPass] = '\0';
//            }
//        }
//
//        if (IsKeyPressed(KEY_ENTER)) {
//            loginExitoso = usuarioActual.verificarCredenciales(correo, contrasena, usuarioActual);
//            if (loginExitoso)
//                return MENU;
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarRegistro(Font font, Texture2D fondo) {
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle nombreRec = { screenWidth / 2 - (300 / 2), 140, 300, 30 };
//    Rectangle correoRec = { nombreRec.x, 195, 300, 30 };
//    Rectangle contraRec = { nombreRec.x, 255, 300, 30 };
//    Rectangle tipoRec = { nombreRec.x, 310, 180, 30 };
//    Rectangle registrarBtn = { contraRec.x + contraRec.width - MeasureTextEx(font, "Crear cuenta", 20, 1.0f).x - 5, tipoRec.y + tipoRec.height + 10, MeasureTextEx(font, "Crear cuenta", 20, 1.0f).x + 10,  MeasureTextEx(font, "Crear cuenta", 20, 1.0f).y + 5 };
//    char nombre[50] = "";
//    char correo[50] = "";
//    char contrasena[30] = "";
//    char tipo[10] = "usuario";
//
//    int letraNombre = 0, letraCorreo = 0, letraPass = 0;
//
//    bool escribiendoNombre = true;
//    bool escribiendoCorreo = false;
//    bool escribiendoPass = false;
//
//    bool registroExitoso = false;
//
//    while (!WindowShouldClose()) {
//
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//
//        DrawTexture(fondo, 0, 0, WHITE);
//        DrawRectangleRounded(Rectangle({ screenWidth / 2 - correoRec.width / 2 - 15, 30, correoRec.width + 30, registrarBtn.y + 10 }), 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(Rectangle({ screenWidth / 2 - correoRec.width / 2 - 15, 30, correoRec.width + 30, registrarBtn.y + 10 }), 0.15f, 1, 2, AZUL);
//        DrawTextEx(font, "Registro de Usuario", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Registro de Usuario", 40, 1.0f).x / 2, 40 }), 40, 1.0f, Color({ 28, 66, 255, 255 }));
//
//        DrawTextEx(font, "Nombre:", Vector2({ nombreRec.x, 120 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(nombreRec, escribiendoNombre ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(nombreRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, nombre, Vector2({ nombreRec.x + 5, nombreRec.y + 5 }), 20, 1.0f, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Correo:", Vector2({ correoRec.x, 175 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(correoRec, escribiendoCorreo ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(correoRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, correo, Vector2({ correoRec.x + 5, correoRec.y + 5 }), 20, 1.0f, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Contrasena:", Vector2({ contraRec.x, 230 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(contraRec, escribiendoPass ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(contraRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        for (int i = 0; i < letraPass; i++) DrawTextEx(font, "*", Vector2({ contraRec.x + 5 + i * 10, contraRec.y + 5 }), 20, 1.0f, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Tipo (usuario/admin):", Vector2({ tipoRec.x, 290 }), 20, 1.0f, Color({ 65, 64, 64, 255 }));
//        DrawRectangleRec(tipoRec, LIGHTGRAY);
//        DrawRectangleLinesEx(tipoRec, 1.0f, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, tipo, Vector2({ tipoRec.x + 5, tipoRec.y + 5 }), 20, 1.0f, BLACK);
//
//        if (registroExitoso) {
//            DrawText("Registro exitoso!", 300, 400, 20, GREEN);
//            return LOGIN;
//        }
//
//        // Cambiar foco con TAB
//        if (IsKeyPressed(KEY_TAB)) {
//            if (escribiendoNombre) {
//                escribiendoNombre = false; escribiendoCorreo = true;
//            }
//            else if (escribiendoCorreo) {
//                escribiendoCorreo = false; escribiendoPass = true;
//            }
//            else {
//                escribiendoPass = false; escribiendoNombre = true;
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), nombreRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            escribiendoNombre = true;
//            escribiendoCorreo = false;
//            escribiendoPass = false;
//        }
//        else if (CheckCollisionPointRec(GetMousePosition(), correoRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            escribiendoNombre = false;
//            escribiendoCorreo = true;
//            escribiendoPass = false;
//        }
//        else if (CheckCollisionPointRec(GetMousePosition(), contraRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            escribiendoNombre = false;
//            escribiendoCorreo = false;
//            escribiendoPass = true;
//        }
//        else if (CheckCollisionPointRec(GetMousePosition(), tipoRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            if (strcmp(tipo, "usuario") == 0)
//                strcpy_s(tipo, "admin\0");
//            else
//                strcpy_s(tipo, "usuario\0");
//        }
//
//        int key = GetCharPressed();
//        while (key > 0) {
//            if (key >= 32 && key <= 125) {
//                if (escribiendoNombre && letraNombre < 49) {
//                    nombre[letraNombre++] = (char)key; nombre[letraNombre] = '\0';
//                }
//                else if (escribiendoCorreo && letraCorreo < 49) {
//                    correo[letraCorreo++] = (char)key; correo[letraCorreo] = '\0';
//                }
//                else if (escribiendoPass && letraPass < 29) {
//                    contrasena[letraPass++] = (char)key; contrasena[letraPass] = '\0';
//                }
//            }
//            key = GetCharPressed();
//        }
//
//        if (IsKeyPressed(KEY_BACKSPACE)) {
//            if (escribiendoNombre && letraNombre > 0) nombre[--letraNombre] = '\0';
//            else if (escribiendoCorreo && letraCorreo > 0) correo[--letraCorreo] = '\0';
//            else if (escribiendoPass && letraPass > 0) contrasena[--letraPass] = '\0';
//        }
//
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return LOGIN;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        if ((CheckCollisionPointRec(GetMousePosition(), registrarBtn))) {
//            DrawRectangleRounded(registrarBtn, 10.0f, 5, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Crear cuenta", Vector2({ registrarBtn.x + 5, registrarBtn.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                json jUsuario = {
//                    {"nombre", nombre},
//                    {"correo", correo},
//                    {"contrasena", contrasena},
//                    {"tipo", tipo}
//                };
//
//                std::ifstream in("datos/usuarios.json");
//                json jArray = json::array();
//                if (in.is_open()) {
//                    in >> jArray;
//                    in.close();
//                }
//
//                jArray.push_back(jUsuario);
//
//                std::ofstream out("datos/usuarios.json");
//                out << jArray.dump(4);
//                out.close();
//
//                registroExitoso = true;
//            }
//        }
//        else
//        {
//            DrawRectangleRounded(registrarBtn, 10.0f, 5, AZUL);
//            DrawTextEx(font, "Crear cuenta", Vector2({ registrarBtn.x + 5, registrarBtn.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarMenuUsuario(const Usuario& usuario, Texture2D fondo, Font font) {
//
//    Rectangle botonPaquetes = { screenWidth / 2.0f - 100, 120, 200, 50 };
//    Rectangle botonHoteles = { screenWidth / 2.0f - 100, 190, 200, 50 };
//    Rectangle botonVuelos = { screenWidth / 2.0f - 100, 260, 200, 50 };
//    Rectangle botonReservas = { screenWidth / 2.0f - 100, 330, 200, 50 };
//    Rectangle btnSalir = { screenWidth / 2.0f - 100, 400, 200, 50 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE); // Dibuja la imagen de fondo
//
//        DrawTextEx(font, "Menu Principal", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Menu Principal", 40, 1.0f).x / 2, 50 }), 40, 1.0f, AZUL);
//        DrawTextEx(font, ("Bienvenido, " + usuario.getNombre()).c_str(), Vector2({ 20, 10 }), 20, 1.0f, DARKBLUE);
//
//        Vector2 mouse = GetMousePosition();
//
//        if (CheckCollisionPointRec(mouse, btnSalir)) {
//            DrawRectangleRounded(btnSalir, 5.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(btnSalir, 5.0f, 5.0f, 2, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "Cerrar sesion", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Cerrar sesion", 20, 1.0f).x / 2, btnSalir.y + 15 }), 20, 1.0f, Color({ 190, 0, 0, 255 }));
//        }
//        else {
//            DrawRectangleRounded(btnSalir, 5.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(btnSalir, 5.0f, 5.0f, 2, ROJO);
//            DrawTextEx(font, "Cerrar sesion", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Cerrar sesion", 20, 1.0f).x / 2, btnSalir.y + 15 }), 20, 1.0f, ROJO);
//        }
//
//        if (CheckCollisionPointRec(mouse, botonPaquetes)) {
//            DrawRectangleRounded(botonPaquetes, 5.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(botonPaquetes, 5.0f, 5.0f, 2, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Ver Paquetes", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Paquetes", 20, 1.0f).x / 2, botonPaquetes.y + 15 }), 20, 1.0f, Color({ 15, 36, 137, 255 }));
//        }
//        else {
//            DrawRectangleRounded(botonPaquetes, 5.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(botonPaquetes, 5.0f, 5.0f, 2, AZUL);
//            DrawTextEx(font, "Ver Paquetes", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Paquetes", 20, 1.0f).x / 2, botonPaquetes.y + 15 }), 20, 1.0f, AZUL);
//        }
//
//        if (CheckCollisionPointRec(mouse, botonHoteles)) {
//            DrawRectangleRounded(botonHoteles, 5.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(botonHoteles, 5.0f, 5.0f, 2, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Ver Hoteles", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Hoteles", 20, 1.0f).x / 2, botonHoteles.y + 15 }), 20, 1.0f, Color({ 15, 36, 137, 255 }));
//        }
//        else {
//            DrawRectangleRounded(botonHoteles, 5.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(botonHoteles, 5.0f, 5.0f, 2, AZUL);
//            DrawTextEx(font, "Ver Hoteles", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Hoteles", 20, 1.0f).x / 2, botonHoteles.y + 15 }), 20, 1.0f, AZUL);
//        }
//
//        if (CheckCollisionPointRec(mouse, botonVuelos)) {
//            DrawRectangleRounded(botonVuelos, 5.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(botonVuelos, 5.0f, 5.0f, 2, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Ver Vuelos", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Vuelos", 20, 1.0f).x / 2, botonVuelos.y + 15 }), 20, 1.0f, Color({ 15, 36, 137, 255 }));
//        }
//        else {
//            DrawRectangleRounded(botonVuelos, 5.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(botonVuelos, 5.0f, 5.0f, 2, AZUL);
//            DrawTextEx(font, "Ver Vuelos", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Vuelos", 20, 1.0f).x / 2, botonVuelos.y + 15 }), 20, 1.0f, AZUL);
//        }
//
//        if (CheckCollisionPointRec(mouse, botonReservas)) {
//            DrawRectangleRounded(botonReservas, 5.0f, 5, LIGHTGRAY);
//            DrawRectangleRoundedLinesEx(botonReservas, 5.0f, 5.0f, 2, Color({ 15, 36, 137, 255 }));
//            DrawTextEx(font, "Mis Reservas", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Reservas", 20, 1.0f).x / 2, botonReservas.y + 15 }), 20, 1.0f, Color({ 15, 36, 137, 255 }));
//        }
//        else {
//            DrawRectangleRounded(botonReservas, 5.0f, 5, WHITE);
//            DrawRectangleRoundedLinesEx(botonReservas, 5.0f, 5.0f, 2, AZUL);
//            DrawTextEx(font, "Mis Reservas", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Ver Reservas", 20, 1.0f).x / 2, botonReservas.y + 15 }), 20, 1.0f, AZUL);
//        }
//
//        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//            if (CheckCollisionPointRec(mouse, botonPaquetes)) {
//                return VER_PAQUETES;
//            }
//            if (CheckCollisionPointRec(mouse, botonHoteles)) {
//                return VER_HOTELES;
//            }
//            if (CheckCollisionPointRec(mouse, botonVuelos)) {
//                return VER_VUELOS;
//            }
//            if (CheckCollisionPointRec(mouse, botonReservas)) {
//                return VER_RESERVAS;
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), btnSalir)) {
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return LOGIN;
//            }
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarMenuAdmin(const Usuario& admin, Texture2D fondo, Font font) {
//    Rectangle btnVerPaquetes = { screenWidth / 2.0f - 100, 130, 200, 50 };
//    Rectangle btnAgregar = { screenWidth / 2.0f - 100, 200, 200, 50 };
//    Rectangle btnAgregarHotel = { screenWidth / 2.0f - 100, 270, 200, 50 };
//    Rectangle btnAgregarVuelo = { screenWidth / 2.0f - 100, 340, 200, 50 };
//    Rectangle btnSalir = { screenWidth / 2.0f - 100, 410, 200, 50 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, TextFormat("Bienvenido, %s (ADMIN)", admin.getNombre().c_str()), { 20, 20 }, 20, 1.0f, DARKBLUE);
//        DrawTextEx(font, "Menu del Administrador", { screenWidth / 2 - MeasureTextEx(font, "Menu del Administrador", 40, 1.0f).x / 2, 80 }, 40, 1.0f, AZUL);
//
//        Vector2 mouse = GetMousePosition();
//
//        DrawRectangleRounded(btnVerPaquetes, 5, 5, CheckCollisionPointRec(mouse, btnVerPaquetes) ? LIGHTGRAY : WHITE);
//        DrawRectangleRoundedLinesEx(btnVerPaquetes, 5, 5, 2, CheckCollisionPointRec(mouse, btnVerPaquetes) ? Color({ 15, 36, 137, 255 }) : AZUL);
//        DrawTextEx(font, "Ver paquetes", { btnVerPaquetes.x + btnVerPaquetes.width / 2 - MeasureTextEx(font, "Ver paquetes", 20, 1.0f).x / 2, btnVerPaquetes.y + 15 }, 20, 1, AZUL);
//
//        DrawRectangleRounded(btnAgregar, 5, 5, CheckCollisionPointRec(mouse, btnAgregar) ? LIGHTGRAY : WHITE);
//        DrawRectangleRoundedLinesEx(btnAgregar, 5, 5, 2, CheckCollisionPointRec(mouse, btnAgregar) ? Color({ 15, 36, 137, 255 }) : AZUL);
//        DrawTextEx(font, "Agregar paquete", { btnAgregar.x + btnAgregar.width / 2 - MeasureTextEx(font, "Agregar paquete", 20, 1.0f).x / 2, btnAgregar.y + 15 }, 20, 1, AZUL);
//
//        DrawRectangleRounded(btnAgregarHotel, 5, 5, CheckCollisionPointRec(mouse, btnAgregarHotel) ? LIGHTGRAY : WHITE);
//        DrawRectangleRoundedLinesEx(btnAgregarHotel, 5, 5, 2, CheckCollisionPointRec(mouse, btnAgregarHotel) ? Color({ 15, 36, 137, 255 }) : AZUL);
//        DrawTextEx(font, "Agregar hotel", { btnAgregarHotel.x + btnAgregarHotel.width / 2 - MeasureTextEx(font, "Agregar hotel", 20, 1.0f).x / 2, btnAgregarHotel.y + 15 }, 20, 1, AZUL);
//
//        DrawRectangleRounded(btnAgregarVuelo, 5, 5, CheckCollisionPointRec(mouse, btnAgregarVuelo) ? LIGHTGRAY : WHITE);
//        DrawRectangleRoundedLinesEx(btnAgregarVuelo, 5, 5, 2, CheckCollisionPointRec(mouse, btnAgregarVuelo) ? Color({ 15, 36, 137, 255 }) : AZUL);
//        DrawTextEx(font, "Agregar vuelo", { btnAgregarVuelo.x + btnAgregarVuelo.width / 2 - MeasureTextEx(font, "Agregar vuelo", 20, 1.0f).x / 2, btnAgregarVuelo.y + 15 }, 20, 1, AZUL);
//
//        DrawRectangleRounded(btnSalir, 5, 5, CheckCollisionPointRec(mouse, btnSalir) ? LIGHTGRAY : WHITE);
//        DrawRectangleRoundedLinesEx(btnSalir, 5, 5, 2, CheckCollisionPointRec(mouse, btnSalir) ? Color({ 190, 0, 0, 255 }) : Color({ 255, 0, 0, 255 }));
//        DrawTextEx(font, "Cerrar sesion", { btnSalir.x + btnSalir.width / 2 - MeasureTextEx(font, "Cerrar sesion", 20, 1.0f).x / 2, btnSalir.y + 15 }, 20, 1, Color({ 255, 0, 0, 255 }));
//
//        EndDrawing();
//
//        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//            if (CheckCollisionPointRec(mouse, btnVerPaquetes)) return VER_PAQUETES;
//            if (CheckCollisionPointRec(mouse, btnAgregar)) return AGREGAR_PAQUETE;
//            if (CheckCollisionPointRec(mouse, btnAgregarHotel)) return AGREGAR_HOTEL;
//            if (CheckCollisionPointRec(mouse, btnAgregarVuelo)) return AGREGAR_VUELO;
//            if (CheckCollisionPointRec(mouse, btnSalir)) return LOGIN;
//        }
//    }
//
//    return LOGIN;
//}
//
//Estado MostrarPaquetesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo) {
//
//    std::vector<Paquete> paquetes;
//    std::ifstream archivo("datos/paquetes.json");
//    if (archivo.is_open()) {
//        nlohmann::json j;
//        archivo >> j;
//        for (const auto& p : j) {
//            paquetes.push_back(Paquete().from_json(p));
//        }
//        archivo.close();
//    }
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//
//    bool mostrarConfirmacion = false;
//    int framesConfirmacion = 0;
//
//    float offsetY = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//        DrawTextEx(font, "Selecciona un paquete para reservar", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Selecciona un paquete para reservar", 30, 1.0f).x / 2, 20 }), 30, 1.0f, DARKGRAY);
//
//        float maxOffset = std::max(0.0f, static_cast<float>(paquetes.size() * 100 - cuadroFondo.height));
//        if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // Manejo del scroll afuera del for
//        if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//        if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
//        if (offsetY < 0.0f) offsetY = 0.0f;
//
//        // Empieza el scissor (recorte) para dibujar paquetes solo dentro del cuadro
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        for (int i = 0; i < paquetes.size(); ++i) {
//            Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };
//            const Paquete& p = paquetes[i];
//
//            Color color = CheckCollisionPointRec(GetMousePosition(), rect) ? GRAY : LIGHTGRAY;
//
//            DrawRectangleRec(rect, color);
//            DrawRectangleLinesEx(rect, 2, BLACK);
//
//            DrawTextEx(font, TextFormat("Destino: %s | Hotel: %s | Total: $%.2f",
//                p.getVuelo().getDestino().c_str(),
//                p.getHotel().getNombre().c_str(),
//                p.getPrecioTotal()), Vector2({ 110, rect.y + 10 }), 18, 1.0f, BLACK);
//
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rect)) {
//                ReservaPaquete reserva(correoUsuario, p);
//
//                std::string archivoNombre = "datos/reservas_" + correoUsuario + ".json";
//                std::ifstream rIn(archivoNombre);
//                nlohmann::json jArr = nlohmann::json::array();
//                if (rIn.is_open()) {
//                    rIn >> jArr;
//                    rIn.close();
//                }
//
//                jArr.push_back(reserva.to_json());
//
//                std::ofstream rOut(archivoNombre);
//                rOut << jArr.dump(4);
//                rOut.close();
//
//                mostrarConfirmacion = true;
//                framesConfirmacion = 120;
//            }
//        }
//
//        EndScissorMode(); // Finaliza el recorte
//
//        if (mostrarConfirmacion && framesConfirmacion > 0) {
//            ClearBackground(WHITE);
//            DrawTexture(fondo, 0, 0, WHITE);
//            DrawTextEx(font, "Reserva realizada con exito!", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).x / 2, screenHeight / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).y / 2 }), 30, 1.0f, GREEN);
//            framesConfirmacion--;
//        }
//        else {
//            mostrarConfirmacion = false;
//        }
//
//        // Dibuja botón regresar y otras cosas fuera del scissor
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarHotelesDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo) {
//    std::vector<Hotel> hotel;
//    std::ifstream archivo("datos/hoteles.json");
//    if (archivo.is_open()) {
//        nlohmann::json j;
//        archivo >> j;
//        for (const auto& h : j) {
//            hotel.push_back(Hotel().from_json(h.at("hotel")));
//
//        }
//        archivo.close();
//    }
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//
//    float offsetY = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE); // Dibuja la imagen de fondo
//
//        DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//        DrawTextEx(font, "Selecciona un hotel para reservar", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Selecciona un hotel para reservar", 30, 1.0f).x / 2, 20 }), 30, 1.0f, DARKGRAY);
//
//        float maxOffset = std::max(0.0f, static_cast<float>(hotel.size() * 100 - cuadroFondo.height));
//        if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // Manejo del scroll afuera del for
//        if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//        if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
//        if (offsetY < 0.0f) offsetY = 0.0f;
//
//        // Empieza el scissor (recorte) para dibujar paquetes solo dentro del cuadro
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        for (int i = 0; i < hotel.size(); ++i) {
//            Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };
//            const Hotel h = hotel[i];
//
//            Color color = CheckCollisionPointRec(GetMousePosition(), rect) ? GRAY : LIGHTGRAY;
//
//            DrawRectangleRec(rect, color);
//            DrawRectangleLinesEx(rect, 2, BLACK);
//
//            DrawTextEx(font, TextFormat("Hotel: %s | Ciudad: %s | Precio: $%.2f",
//                h.getNombre().c_str(),
//                h.getCiudad().c_str(),
//                h.getPrecioPorNoche()), Vector2({ 110, rect.y + 10 }), 18, 1.0f, BLACK);
//
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rect)) {
//                // Reservar paquete///////////////////////
//                EndScissorMode();
//                MostrarReservarHotel(h, font, correoUsuario, fondo);
//            }
//        }
//
//        EndScissorMode();
//
//        // Dibuja botón regresar y otras cosas fuera del scissor
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//
//}
//
//void MostrarReservarHotel(Hotel hotel, Font font, const std::string& correoUsuario, Texture2D fondo) {
//
//    char fecha[15] = "", dias[10] = "1";
//    int charFecha = 0;
//
//    bool mostrarConfirmacion = false;
//    int framesConfirmacion = 0;
//    int focus = 0;
//    int max;
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle rect = { 100, 80, 600, 80 };
//    Rectangle fechaRect = { 115 + MeasureTextEx(font, "Fecha: ", 18, 1.0f).x , 105 + MeasureTextEx(font, "A", 18, 1.0f).y , 200, 30 };
//    Rectangle diasRect = { 435, 105 + MeasureTextEx(font, "A", 18, 1.0f).y , 200, 30 };
//    Rectangle confirmarBtn{ rect.x + rect.width - MeasureTextEx(font, "Confirmar", 18, 1.0f).x - 10,  rect.y + rect.height + 10, MeasureTextEx(font, "Confirmar", 18, 1.0f).x + 10, MeasureTextEx(font, "Confirmar", 20, 1.0f).y + 10 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(WHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Reservar Hotel", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Reservar Hotel", 40, 1.0f).x / 2, 20 }), 40, 1.0f, BLACK);
//
//        DrawRectangleRec(rect, LIGHTGRAY);
//        DrawRectangleLinesEx(rect, 2, BLACK);
//        DrawTextEx(font, TextFormat("Hotel: %s | Ciudad: %s | Precio: $%.2f",
//            hotel.getNombre().c_str(),
//            hotel.getCiudad().c_str(),
//            hotel.getPrecioPorNoche()), Vector2({ 110, 100 }), 18, 1.0f, BLACK);
//
//        DrawTextEx(font, "Fecha: ", Vector2({ 110, 110 + MeasureTextEx(font, "A", 18, 1.0f).y }), 18, 1.0f, BLACK);
//        DrawRectangleRec(fechaRect, WHITE);
//        DrawRectangleLinesEx(fechaRect, 2, BLACK);
//        DrawTextEx(font, fecha, Vector2({ fechaRect.x + 5, fechaRect.y + 5 }), 20, 1.0f, BLACK);
//
//        DrawTextEx(font, "Dias: ", Vector2({ fechaRect.x + fechaRect.width + 20, 110 + MeasureTextEx(font, "A", 18, 1.0f).y }), 18, 1.0f, BLACK);
//        DrawRectangleRec(diasRect, WHITE);
//        DrawRectangleLinesEx(diasRect, 2, BLACK);
//        DrawTextEx(font, dias, Vector2({ diasRect.x + 5, diasRect.y + 5 }), 20, 1.0f, BLACK);
//
//        DrawTextEx(font, TextFormat("Total: %.2f", atoi(dias) * hotel.getPrecioPorNoche()), { rect.x, rect.y + rect.height + 5 }, 20, 1, BLACK);
//
//        if (IsKeyPressed(KEY_TAB)) {
//            focus = (focus + 1) % 4;
//        }
//
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            if ((CheckCollisionPointRec(GetMousePosition(), fechaRect)))
//                focus = 0;
//            else if ((CheckCollisionPointRec(GetMousePosition(), diasRect)))
//                focus = 1;
//        }
//
//        int key = GetCharPressed();
//        while (key > 0) {
//            if (key >= 32 && key <= 125) {
//                char* field = nullptr;
//                int max = 29;
//                switch (focus) {
//                case 0: field = fecha; max = 14;break;
//                case 1: field = dias; max = 9; break;
//                }
//                if (field && strlen(field) < max) {
//                    size_t len = strlen(field);
//                    field[len] = (char)key;
//                    field[len + 1] = '\0';
//                }
//            }
//            key = GetCharPressed();
//        }
//
//        if (IsKeyPressed(KEY_BACKSPACE)) {
//            char* field = nullptr;
//            switch (focus) {
//            case 0: field = fecha; break;
//            case 1: field = dias; break;
//            }
//            if (field && strlen(field) > 0) {
//                field[strlen(field) - 1] = '\0';
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), confirmarBtn)) {
//            DrawRectangleRounded(confirmarBtn, 10.0f, 5, DARKGREEN);
//            DrawTextEx(font, "Confirmar", Vector2({ confirmarBtn.x + 5, confirmarBtn.y + 5 }), 18, 1.0f, LIGHTGRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
//            {
//                ReservaHotel reserva(correoUsuario, hotel, fecha, atoi(dias));
//
//                std::string archivoNombre = "datos/reservasHotel_" + correoUsuario + ".json";
//                std::ifstream rIn(archivoNombre);
//                nlohmann::json jArr = nlohmann::json::array();
//                if (rIn.is_open()) {
//                    rIn >> jArr;
//                    rIn.close();
//                }
//
//                jArr.push_back(reserva.to_json());
//
//                std::ofstream rOut(archivoNombre);
//                rOut << jArr.dump(4);
//                rOut.close();
//
//                mostrarConfirmacion = true;
//                framesConfirmacion = 120;
//            }
//        }
//        else
//        {
//            DrawRectangleRounded(confirmarBtn, 10.0f, 5, GREEN);
//            DrawTextEx(font, "Confirmar", Vector2({ confirmarBtn.x + 5, confirmarBtn.y + 5 }), 18, 1.0f, WHITE);
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        if (mostrarConfirmacion && framesConfirmacion > 0) {
//            ClearBackground(WHITE);
//            DrawTexture(fondo, 0, 0, WHITE);
//            DrawTextEx(font, "Reserva realizada con exito!", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).x / 2, screenHeight / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).y / 2 }), 30, 1.0f, GREEN);
//            framesConfirmacion--;
//        }
//        else {
//            mostrarConfirmacion = false;
//        }
//
//        EndDrawing();
//    }
//
//    return;
//}
//
//Estado MostrarVuelosDisponibles(const std::string& correoUsuario, Font font, Texture2D fondo) {
//    std::vector<Vuelo> vuelo;
//    std::ifstream archivo("datos/vuelos.json");
//    if (archivo.is_open()) {
//        nlohmann::json j;
//        archivo >> j;
//        for (const auto& h : j) {
//            vuelo.push_back(Vuelo().from_json(h.at("vuelo")));
//
//        }
//        archivo.close();
//    }
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle cuadroFondo = { 80, 70, 640, 350 };
//
//    bool mostrarConfirmacion = false;
//    int framesConfirmacion = 0;
//
//    float offsetY = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE); // Dibuja la imagen de fondo
//
//        DrawRectangleRounded(cuadroFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroFondo, 0.15f, 1, 2, AZUL);
//        DrawTextEx(font, "Selecciona un vuelo para reservar", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Selecciona un vuelo para reservar", 30, 1.0f).x / 2, 20 }), 30, 1.0f, DARKGRAY);
//
//        float maxOffset = std::max(0.0f, static_cast<float>(vuelo.size() * 100 - cuadroFondo.height));
//        if (offsetY > maxOffset) offsetY = maxOffset;
//
//        // Manejo del scroll afuera del for
//        if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY += scrollSpeed;
//        if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY -= scrollSpeed;
//        if (offsetY < 0.0f) offsetY = 0.0f;
//
//        // Empieza el scissor (recorte) para dibujar paquetes solo dentro del cuadro
//        BeginScissorMode(cuadroFondo.x, cuadroFondo.y, cuadroFondo.width, cuadroFondo.height);
//
//        for (int i = 0; i < vuelo.size(); ++i) {
//            Rectangle rect = { 100, 100 + i * 100 - offsetY, 600, 80 };
//            const Vuelo v = vuelo[i];
//
//            Color color = CheckCollisionPointRec(GetMousePosition(), rect) ? GRAY : LIGHTGRAY;
//
//            DrawRectangleRec(rect, color);
//            DrawRectangleLinesEx(rect, 2, BLACK);
//
//            DrawTextEx(font, TextFormat("Origen: %s | Destino: %s | Fecha: %s | Hora: %s | Precio: %2.f",
//                v.getOrigen().c_str(),
//                v.getDestino().c_str(),
//                v.getFecha().c_str(),
//                v.getHora().c_str(),
//                v.getPrecio()), Vector2({ 110, rect.y + 10 }), 18, 1.0f, BLACK);
//
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), rect)) {
//                ReservaVuelo reserva(correoUsuario, v);
//
//                std::string archivoNombre = "datos/reservasVuelo_" + correoUsuario + ".json";
//                std::ifstream rIn(archivoNombre);
//                nlohmann::json jArr = nlohmann::json::array();
//                if (rIn.is_open()) {
//                    rIn >> jArr;
//                    rIn.close();
//                }
//
//                jArr.push_back(reserva.to_json());
//
//                std::ofstream rOut(archivoNombre);
//                rOut << jArr.dump(4);
//                rOut.close();
//
//                mostrarConfirmacion = true;
//                framesConfirmacion = 120;
//
//            }
//        }
//
//        EndScissorMode(); // Finaliza el recorte
//
//        if (mostrarConfirmacion && framesConfirmacion > 0) {
//            ClearBackground(WHITE);
//            DrawTexture(fondo, 0, 0, WHITE);
//            DrawTextEx(font, "Reserva realizada con exito!", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).x / 2, screenHeight / 2 - MeasureTextEx(font, "Reserva realizada con exito!", 30, 1.0f).y / 2 }), 30, 1.0f, GREEN);
//            framesConfirmacion--;
//        }
//        else {
//            mostrarConfirmacion = false;
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarReservasUsuario(const std::string& correoUsuario, Font font, Texture2D fondo) {
//    std::vector<ReservaPaquete> paquetes;
//    std::string archivoPaquetes = "datos/reservas_" + correoUsuario + ".json";
//    std::ifstream archivo(archivoPaquetes);
//    if (archivo.is_open()) {
//        nlohmann::json j;
//        archivo >> j;
//        for (const auto& r : j) {
//            paquetes.push_back(ReservaPaquete().from_json(r));
//        }
//        archivo.close();
//    }
//
//    std::vector<ReservaHotel> hoteles;
//    std::string archivoHoteles = "datos/reservasHotel_" + correoUsuario + ".json";
//    std::ifstream archivo1(archivoHoteles);
//    if (archivo1.is_open()) {
//        nlohmann::json j1;
//        archivo1 >> j1;
//        for (const auto& r : j1) {
//            hoteles.push_back(ReservaHotel().from_json(r));
//        }
//        archivo1.close();
//    }
//
//    std::vector<ReservaVuelo> vuelos;
//    std::string archivoVuelos = "datos/reservasVuelo_" + correoUsuario + ".json";
//    std::ifstream archivo2(archivoVuelos);
//    if (archivo2.is_open()) {
//        nlohmann::json j2;
//        archivo2 >> j2;
//        for (const auto& r : j2) {
//            vuelos.push_back(ReservaVuelo().from_json(r));
//        }
//        archivo2.close();
//    }
//
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//    Rectangle cuadroPaquetes = { 80, 105, 200, 350 };
//    Rectangle cuadroHoteles = { 300, 105, 200, 350 };
//    Rectangle cuadroVuelos = { 520, 105, 200, 350 };
//
//    const float altoReserva = 100.0f; // Altura por reserva (incluye espacio)
//
//    int maxReservasPaquetes = std::max(0.0f, static_cast<float>(paquetes.size() * 100 - cuadroPaquetes.height));
//    int maxReservasHoteles = std::max(0.0f, static_cast<float>(hoteles.size() * 100 - cuadroHoteles.height));
//    int maxReservasVuelos = std::max(0.0f, static_cast<float>(vuelos.size() * 100 - cuadroVuelos.height));
//
//    float offsetY1 = 0.0f;
//    float offsetY2 = 0.0f;
//    float offsetY3 = 0.0f;
//    const float scrollSpeed = 10.0f;
//
//    while (!WindowShouldClose()) {
//        if (CheckCollisionPointRec(GetMousePosition(), cuadroPaquetes))
//        {
//            if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY1 += scrollSpeed;
//            if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY1 -= scrollSpeed;
//            if (offsetY1 < 0.0f) offsetY1 = 0.0f;
//        }
//        if (CheckCollisionPointRec(GetMousePosition(), cuadroHoteles))
//        {
//            if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY2 += scrollSpeed;
//            if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY2 -= scrollSpeed;
//            if (offsetY2 < 0.0f) offsetY2 = 0.0f;
//        }
//        if (CheckCollisionPointRec(GetMousePosition(), cuadroVuelos))
//        {
//            if (GetMouseWheelMove() < 0 || IsKeyPressed(KEY_DOWN)) offsetY3 += scrollSpeed;
//            if (GetMouseWheelMove() > 0 || IsKeyPressed(KEY_UP)) offsetY3 -= scrollSpeed;
//            if (offsetY3 < 0.0f) offsetY3 = 0.0f;
//        }
//
//        if (offsetY1 > paquetes.size() * altoReserva - cuadroPaquetes.height)
//            offsetY1 = paquetes.size() * altoReserva - cuadroPaquetes.height;
//
//        if (offsetY2 > hoteles.size() * altoReserva - cuadroPaquetes.height)
//            offsetY2 = hoteles.size() * altoReserva - cuadroPaquetes.height;
//
//        if (offsetY3 > vuelos.size() * altoReserva + 15 - cuadroPaquetes.height)
//            offsetY3 = vuelos.size() * altoReserva + 15 - cuadroPaquetes.height;
//
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Tus Reservas", Vector2({ screenWidth / 2 - MeasureTextEx(font, "Tus Reservas", 30, 1.0f).x / 2, 20 }), 30, 1.0f, BLACK);
//
//        // Dibujar cuadros
//        DrawTextEx(font, "Paquetes:", { 80, 80 }, 25, 1.0f, BLACK);
//        DrawRectangleRounded(cuadroPaquetes, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroPaquetes, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Hoteles:", { 300, 80 }, 25, 1.0f, BLACK);
//        DrawRectangleRounded(cuadroHoteles, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroHoteles, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Vuelos:", { 520, 80 }, 25, 1.0f, BLACK);
//        DrawRectangleRounded(cuadroVuelos, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(cuadroVuelos, 0.15f, 1, 2, AZUL);
//
//        if (paquetes.empty() && hoteles.empty() && vuelos.empty()) {
//            DrawText("No tienes reservas registradas.", 250, 150, 20, GRAY);
//        }
//        else {
//            // Paquetes
//            BeginScissorMode(cuadroPaquetes.x, cuadroPaquetes.y, cuadroVuelos.width + cuadroVuelos.x, cuadroPaquetes.height);
//            for (int i = 0; i < paquetes.size(); ++i) {
//                float y = cuadroPaquetes.y + i * altoReserva + 5 - offsetY1;
//                Rectangle rect = { cuadroPaquetes.x + 5, y, cuadroPaquetes.width - 10, 80 };
//                DrawRectangleRec(rect, LIGHTGRAY);
//                DrawRectangleLinesEx(rect, 2, BLACK);
//
//                const ReservaPaquete& r = paquetes[i];
//                const Paquete& p = r.getPaquete();
//                DrawTextEx(font, TextFormat("Destino: %s\nHotel: %s\nFecha: %s\nTotal: $%.2f",
//                    p.getVuelo().getDestino().c_str(),
//                    p.getHotel().getNombre().c_str(),
//                    p.getVuelo().getFecha().c_str(),
//                    p.getPrecioTotal()), { rect.x + 5, rect.y + 5 }, 16, 1.0f, BLACK);
//            }
//
//            // Hoteles
//            for (int i = 0; i < hoteles.size(); ++i) {
//                float y = cuadroHoteles.y + i * altoReserva + 5 - offsetY2;
//                Rectangle rect = { cuadroHoteles.x + 5, y, cuadroHoteles.width - 10, 80 };
//                DrawRectangleRec(rect, LIGHTGRAY);
//                DrawRectangleLinesEx(rect, 2, BLACK);
//
//                const ReservaHotel& r = hoteles[i];
//                const Hotel& h = r.getHotel();
//                DrawTextEx(font, TextFormat("Hotel: %s\nCiudad: %s\nDias: %d\nPrecio: $%.2f",
//                    h.getNombre().c_str(),
//                    h.getCiudad().c_str(),
//                    r.getDias(),
//                    h.getPrecioPorNoche() * r.getDias()), { rect.x + 5, rect.y + 5 }, 16, 1.0f, BLACK);
//            }
//
//            // Vuelos
//            for (int i = 0; i < vuelos.size(); ++i) {
//                float y = cuadroVuelos.y + i * altoReserva + 20 - offsetY3;
//                Rectangle rect = { cuadroVuelos.x + 5, y, cuadroVuelos.width - 10 , 95 };
//                DrawRectangleRec(rect, LIGHTGRAY);
//                DrawRectangleLinesEx(rect, 2, BLACK);
//
//                const ReservaVuelo& r = vuelos[i];
//                const Vuelo& v = r.getVuelo();
//                DrawTextEx(font, TextFormat("Origen: %s\nDestino: %s\nFecha: %s\nHora: %s\nPrecio: $%.2f",
//                    v.getOrigen().c_str(),
//                    v.getDestino().c_str(),
//                    v.getFecha().c_str(),
//                    v.getHora().c_str(),
//                    v.getPrecio()), { rect.x + 5, rect.y + 5 }, 16, 1.0f, BLACK);
//            }
//        }
//        EndScissorMode();
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//}
//
//Estado MostrarAgregarPaquete(Font font, Texture2D fondo) {
//    char origen[30] = "", destino[30] = "", fecha[20] = "", hora[10] = "", precioVuelo[15] = "";
//    char hotelNombre[30] = "", hotelCiudad[30] = "", precioHotel[15] = "";
//    int focus = 0;
//    bool guardado = false;
//
//    Rectangle recFondo = { 200, 80, 400, 500 };
//    Rectangle origenRec = { recFondo.x + 10, 120, 380, 30 };
//    Rectangle destinoRec = { recFondo.x + 10, 175, 380, 30 };
//    Rectangle fechaRec = { recFondo.x + 10, 230, 380, 30 };
//    Rectangle horaRec = { recFondo.x + 10, 285, 380, 30 };
//    Rectangle vueloRec = { recFondo.x + 10, 340, 380, 30 };
//    Rectangle hotelRec = { recFondo.x + 10, 395, 380, 30 };
//    Rectangle ciudadRec = { recFondo.x + 10, 450, 380, 30 };
//    Rectangle PrecioRec = { recFondo.x + 10, 505, 380, 30 };
//    Rectangle btnGuardar = { PrecioRec.x + PrecioRec.width - MeasureTextEx(font, "Agregar", 20, 1).x - 10, 540, MeasureTextEx(font, "Agregar", 20, 1).x + 10, MeasureTextEx(font, "Agregar", 20, 1).y + 5 };
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Agregar nuevo vuelo", { screenWidth / 2 - MeasureTextEx(font, "Agregar nuevo vuelo", 28, 1).x / 2, 30 }, 28, 1, AZUL);
//        DrawRectangleRounded(recFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(recFondo, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Origen:", { recFondo.x + 10, 100 }, 20, 1, GRAY);
//        DrawRectangleRec(origenRec, focus == 0 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(origenRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, origen, { origenRec.x + 5, origenRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Destino:", { recFondo.x + 10, 155 }, 20, 1, GRAY);
//        DrawRectangleRec(destinoRec, focus == 1 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(destinoRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, destino, { destinoRec.x + 5, destinoRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Fecha (YYYY-MM-DD):", { recFondo.x + 10, 210 }, 20, 1, GRAY);
//        DrawRectangleRec(fechaRec, focus == 2 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(fechaRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, fecha, { fechaRec.x + 5, fechaRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Hora (HH:MM):", { recFondo.x + 10, 265 }, 20, 1, GRAY);
//        DrawRectangleRec(horaRec, focus == 3 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(horaRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hora, { horaRec.x + 5, horaRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Precio vuelo:", { recFondo.x + 10, 320 }, 20, 1, GRAY);
//        DrawRectangleRec(vueloRec, focus == 4 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(vueloRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, precioVuelo, { vueloRec.x + 5, vueloRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Hotel:", { recFondo.x + 10, 375 }, 20, 1, GRAY);
//        DrawRectangleRec(hotelRec, focus == 5 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(hotelRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hotelNombre, { hotelRec.x + 5, hotelRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Ciudad hotel:", { recFondo.x + 10, 430 }, 20, 1, GRAY);
//        DrawRectangleRec(ciudadRec, focus == 6 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(ciudadRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hotelCiudad, { ciudadRec.x + 5, ciudadRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Precio por noche:", { recFondo.x + 10, 485 }, 20, 1, GRAY);
//        DrawRectangleRec(PrecioRec, focus == 7 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(PrecioRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, precioHotel, { PrecioRec.x + 5, PrecioRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        if (guardado)
//            DrawText("Paquete guardado!", 300, 440, 20, GREEN);
//
//        if (IsKeyPressed(KEY_TAB)) {
//            focus = (focus + 1) % 8;
//        }
//
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            if (CheckCollisionPointRec(GetMousePosition(), origenRec))
//                focus = 0;
//            else if ((CheckCollisionPointRec(GetMousePosition(), destinoRec)))
//                focus = 1;
//            else if ((CheckCollisionPointRec(GetMousePosition(), fechaRec)))
//                focus = 2;
//            else if ((CheckCollisionPointRec(GetMousePosition(), horaRec)))
//                focus = 3;
//            else if ((CheckCollisionPointRec(GetMousePosition(), vueloRec)))
//                focus = 4;
//            else if ((CheckCollisionPointRec(GetMousePosition(), hotelRec)))
//                focus = 5;
//            else if ((CheckCollisionPointRec(GetMousePosition(), ciudadRec)))
//                focus = 6;
//            else if ((CheckCollisionPointRec(GetMousePosition(), PrecioRec)))
//                focus = 7;
//        }
//
//        int key = GetCharPressed();
//        while (key > 0) {
//            if (key >= 32 && key <= 125) {
//                char* field = nullptr;
//                int max = 29;
//                switch (focus) {
//                case 0: field = origen; break;
//                case 1: field = destino; break;
//                case 2: field = fecha; max = 19; break;
//                case 3: field = hora; max = 9; break;
//                case 4: field = precioVuelo; max = 14; break;
//                case 5: field = hotelNombre; break;
//                case 6: field = hotelCiudad; break;
//                case 7: field = precioHotel; max = 14; break;
//                }
//                if (field && strlen(field) < max) {
//                    size_t len = strlen(field);
//                    field[len] = (char)key;
//                    field[len + 1] = '\0';
//                }
//            }
//            key = GetCharPressed();
//        }
//
//        if (IsKeyPressed(KEY_BACKSPACE)) {
//            char* field = nullptr;
//            switch (focus) {
//            case 0: field = origen; break;
//            case 1: field = destino; break;
//            case 2: field = fecha; break;
//            case 3: field = hora; break;
//            case 4: field = precioVuelo; break;
//            case 5: field = hotelNombre; break;
//            case 6: field = hotelCiudad; break;
//            case 7: field = precioHotel; break;
//            }
//            if (field && strlen(field) > 0) {
//                field[strlen(field) - 1] = '\0';
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), btnGuardar)) {
//            DrawRectangleRounded(btnGuardar, 10, 5, DARKGREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, LIGHTGRAY);
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//                nlohmann::json paquete = {
//                   {"vuelo", {
//                      {"origen", origen},
//                      {"destino", destino},
//                      {"fecha", fecha},
//                      {"hora", hora},
//                      {"precio", atof(precioVuelo)}
//                   }},
//                   {"hotel", {
//                      {"nombre", hotelNombre},
//                      {"ciudad", hotelCiudad},
//                      {"precioPorNoche", atof(precioHotel)}
//                }},
//                {"precioTotal", atof(precioVuelo) + atof(precioHotel)}
//                };
//
//                std::ifstream in("datos/paquetes.json");
//                nlohmann::json jArray = nlohmann::json::array();
//                if (in.is_open()) {
//                    in >> jArray;
//                    in.close();
//                }
//
//                jArray.push_back(paquete);
//                std::ofstream out("datos/paquetes.json");
//                out << jArray.dump(4);
//                out.close();
//
//                guardado = true;
//
//            }
//        }
//        else
//        {
//            DrawRectangleRounded(btnGuardar, 10, 5, GREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, WHITE);
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//Estado MostrarAgregarHotel(Font font, Texture2D fondo) {
//    char hotelNombre[30] = "", hotelCiudad[30] = "", precioHotel[15] = "", fecha[15] = "";
//    int focus = 0;
//    bool guardado = false;
//
//    Rectangle recFondo = { 200, 80, 400, 220 };
//    Rectangle hotelRec = { recFondo.x + 10, 120, 380, 30 };
//    Rectangle ciudadRec = { recFondo.x + 10, 175, 380, 30 };
//    Rectangle PrecioRec = { recFondo.x + 10, 230, 380, 30 };
//    Rectangle btnGuardar = { PrecioRec.x + PrecioRec.width - MeasureTextEx(font, "Agregar", 20, 1).x - 10, 265, MeasureTextEx(font, "Agregar", 20, 1).x + 10, MeasureTextEx(font, "Agregar", 20, 1).y + 5 };
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Agregar nuevo hotel", { screenWidth / 2 - MeasureTextEx(font, "Agregar nuevo hotel", 28, 1).x / 2, 30 }, 28, 1, AZUL);
//        DrawRectangleRounded(recFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(recFondo, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Hotel:", { recFondo.x + 10, 100 }, 20, 1, GRAY);
//        DrawRectangleRec(hotelRec, focus == 0 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(hotelRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hotelNombre, { hotelRec.x + 5, hotelRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Ciudad Hotel:", { recFondo.x + 10, 155 }, 20, 1, GRAY);
//        DrawRectangleRec(ciudadRec, focus == 1 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(ciudadRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hotelCiudad, { ciudadRec.x + 5, ciudadRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Precio por noche:", { recFondo.x + 10, 210 }, 20, 1, GRAY);
//        DrawRectangleRec(PrecioRec, focus == 2 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(PrecioRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, precioHotel, { PrecioRec.x + 5, PrecioRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        if (guardado)
//            DrawText("Hotel guardado!", 300, 440, 20, GREEN);
//
//        if (IsKeyPressed(KEY_TAB)) {
//            focus = (focus + 1) % 4;
//        }
//
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            if ((CheckCollisionPointRec(GetMousePosition(), hotelRec)))
//                focus = 0;
//            else if ((CheckCollisionPointRec(GetMousePosition(), ciudadRec)))
//                focus = 1;
//            else if ((CheckCollisionPointRec(GetMousePosition(), PrecioRec)))
//                focus = 2;
//        }
//
//        int key = GetCharPressed();
//        while (key > 0) {
//            if (key >= 32 && key <= 125) {
//                char* field = nullptr;
//                int max = 29;
//                switch (focus) {
//                case 0: field = hotelNombre; break;
//                case 1: field = hotelCiudad; break;
//                case 2: field = precioHotel; max = 14; break;
//                }
//                if (field && strlen(field) < max) {
//                    size_t len = strlen(field);
//                    field[len] = (char)key;
//                    field[len + 1] = '\0';
//                }
//            }
//            key = GetCharPressed();
//        }
//
//        if (IsKeyPressed(KEY_BACKSPACE)) {
//            char* field = nullptr;
//            switch (focus) {
//            case 0: field = hotelNombre; break;
//            case 1: field = hotelCiudad; break;
//            case 2: field = precioHotel; break;
//            }
//            if (field && strlen(field) > 0) {
//                field[strlen(field) - 1] = '\0';
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), btnGuardar)) {
//            DrawRectangleRounded(btnGuardar, 10, 5, DARKGREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, LIGHTGRAY);
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//                nlohmann::json hotel = {
//                    {"hotel", {
//                        {"nombre", hotelNombre},
//                        {"ciudad", hotelCiudad},
//                        {"precioPorNoche", atof(precioHotel)}
//                    }},
//                };
//
//                std::ifstream in("datos/hoteles.json");
//                nlohmann::json jArray = nlohmann::json::array();
//                if (in.is_open()) {
//                    in >> jArray;
//                    in.close();
//                }
//
//                jArray.push_back(hotel);
//                std::ofstream out("datos/hoteles.json");
//                out << jArray.dump(4);
//                out.close();
//
//                guardado = true;
//            }
//        }
//        else {
//            DrawRectangleRounded(btnGuardar, 10, 5, GREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, WHITE);
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
//
//        EndDrawing();
//    }
//
//    return MENU;
//}
//
//Estado MostrarAgregarVuelo(Font font, Texture2D fondo) {
//    char origen[30] = "", destino[30] = "", fecha[20] = "", hora[9] = "", precio[15] = "";
//    int focus = 0;
//    bool guardado = false;
//
//    Rectangle recFondo = { 200, 80, 400, 330 };
//    Rectangle origenRec = { recFondo.x + 10, 120, 380, 30 };
//    Rectangle destinoRec = { recFondo.x + 10, 175, 380, 30 };
//    Rectangle fechaRec = { recFondo.x + 10, 230, 380, 30 };
//    Rectangle horaRec = { recFondo.x + 10, 285, 380, 30 };
//    Rectangle precioRec = { recFondo.x + 10, 340, 380, 30 };
//    Rectangle btnGuardar = { precioRec.x + precioRec.width - MeasureTextEx(font, "Agregar", 20, 1).x - 10, 375, MeasureTextEx(font, "Agregar", 20, 1).x + 10, MeasureTextEx(font, "Agregar", 20, 1).y + 5 };
//    Rectangle regresar = { 10, screenHeight - 35, MeasureTextEx(font, "<- Regresar", 20, 1.0f).x + 10, MeasureTextEx(font, "<- Regresar", 20, 1.0f).y + 5 };
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(RAYWHITE);
//        DrawTexture(fondo, 0, 0, WHITE);
//
//        DrawTextEx(font, "Agregar nuevo vuelo", { screenWidth / 2 - MeasureTextEx(font, "Agregar nuevo vuelo", 28, 1).x / 2, 30 }, 28, 1, AZUL);
//        DrawRectangleRounded(recFondo, 0.15f, 1, WHITE);
//        DrawRectangleRoundedLinesEx(recFondo, 0.15f, 1, 2, AZUL);
//
//        DrawTextEx(font, "Origen:", { recFondo.x + 10, 100 }, 20, 1, GRAY);
//        DrawRectangleRec(origenRec, focus == 0 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(origenRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, origen, { origenRec.x + 5, origenRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Destino:", { recFondo.x + 10, 155 }, 20, 1, GRAY);
//        DrawRectangleRec(destinoRec, focus == 1 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(destinoRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, destino, { destinoRec.x + 5, destinoRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Fecha (YYYY-MM-DD):", { recFondo.x + 10, 210 }, 20, 1, GRAY);
//        DrawRectangleRec(fechaRec, focus == 2 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(fechaRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, fecha, { fechaRec.x + 5, fechaRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Hora (HH:MM):", { recFondo.x + 10, 265 }, 20, 1, GRAY);
//        DrawRectangleRec(horaRec, focus == 3 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(horaRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, hora, { horaRec.x + 5, horaRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        DrawTextEx(font, "Precio vuelo:", { recFondo.x + 10, 320 }, 20, 1, GRAY);
//        DrawRectangleRec(precioRec, focus == 4 ? Color({ 174, 174, 174, 255 }) : LIGHTGRAY);
//        DrawRectangleLinesEx(precioRec, 2, Color({ 112, 112, 112, 255 }));
//        DrawTextEx(font, precio, { precioRec.x + 5, precioRec.y + 5 }, 20, 1, Color({ 112, 112, 112, 255 }));
//
//        if (guardado)
//            DrawText("?Vuelo guardado!", 300, 440, 20, GREEN);
//
//        if (IsKeyPressed(KEY_TAB)) {
//            focus = (focus + 1) % 6;
//        }
//
//        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//            if ((CheckCollisionPointRec(GetMousePosition(), origenRec)))
//                focus = 0;
//            else if ((CheckCollisionPointRec(GetMousePosition(), destinoRec)))
//                focus = 1;
//            else if ((CheckCollisionPointRec(GetMousePosition(), fechaRec)))
//                focus = 2;
//            else if ((CheckCollisionPointRec(GetMousePosition(), horaRec)))
//                focus = 3;
//            else if ((CheckCollisionPointRec(GetMousePosition(), precioRec)))
//                focus = 4;
//        }
//
//        int key = GetCharPressed();
//        while (key > 0) {
//            if (key >= 32 && key <= 125) {
//                char* field = nullptr;
//                int max = 29;
//                switch (focus) {
//                case 0: field = origen; break;
//                case 1: field = destino; break;
//                case 2: field = fecha; max = 19; break;
//                case 3: field = hora; max = 9; break;
//                case 4: field = precio; max = 14; break;
//                }
//                if (field && strlen(field) < max) {
//                    size_t len = strlen(field);
//                    field[len] = (char)key;
//                    field[len + 1] = '\0';
//                }
//            }
//            key = GetCharPressed();
//        }
//
//        if (IsKeyPressed(KEY_BACKSPACE)) {
//            char* field = nullptr;
//            switch (focus) {
//            case 0: field = origen; break;
//            case 1: field = destino; break;
//            case 2: field = fecha; break;
//            case 3: field = hora; break;
//            case 4: field = precio; break;
//            }
//            if (field && strlen(field) > 0) {
//                field[strlen(field) - 1] = '\0';
//            }
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), btnGuardar)) {
//            DrawRectangleRounded(btnGuardar, 10, 5, DARKGREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, LIGHTGRAY);
//            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//                nlohmann::json hotel = {
//                    {"vuelo", {
//                        {"origen", origen},
//                        {"destino", destino},
//                        {"fecha", fecha},
//                        {"hora", hora},
//                        {"precio", atof(precio)}
//                    }},
//                };
//
//                std::ifstream in("datos/vuelos.json");
//                nlohmann::json jArray = nlohmann::json::array();
//                if (in.is_open()) {
//                    in >> jArray;
//                    in.close();
//                }
//
//                jArray.push_back(hotel);
//                std::ofstream out("datos/vuelos.json");
//                out << jArray.dump(4);
//                out.close();
//
//                guardado = true;
//            }
//        }
//        else {
//            DrawRectangleRounded(btnGuardar, 10, 5, GREEN);
//            DrawTextEx(font, "Agregar", { btnGuardar.x + 5, btnGuardar.y + 2.5f }, 20, 1, WHITE);
//        }
//
//        if (CheckCollisionPointRec(GetMousePosition(), regresar)) {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 190, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, GRAY);
//            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
//                return MENU;
//            }
//        }
//        else {
//            DrawRectangleRounded(regresar, 10.0f, 5, Color({ 255, 0, 0, 255 }));
//            DrawTextEx(font, "<- Regresar", Vector2({ regresar.x + 5, regresar.y + 2.5f }), 20, 1.0f, WHITE);
//        }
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
