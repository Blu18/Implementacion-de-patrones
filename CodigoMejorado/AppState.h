// AppState.h
#pragma once
#include "raylib.h"
#include "usuario.h"
#include "paquete.h"
#include "ReservaPaquete.h"
#include "ReservaHotel.h"
#include "ReservaVuelo.h"
#include <string>
#include <vector>
#include <fstream>


// Forward declaration
class AppContext;

// Se aplican variables globales para asi hacer mas eficiente la modificacion de codigo (Magic Numbers)

// ===============================================
// COMPONENTES UI REUTILIZABLES
// ===============================================
#define MAX_INPUT_CHARS 30
#define AZUL Color({ 28, 66, 255, 255 })
#define ROJO Color({255, 0, 0, 255})

struct InputField {
    Rectangle box;
    char buffer[MAX_INPUT_CHARS + 1] = { 0 };
    int length = 0;
    bool isActive = false;
    bool isPassword = false;
};

struct Button {
    Rectangle box;
    std::string text;
};

// Funciones helper UI
void DrawInputField(const InputField& field, Font font);
void UpdateInput(InputField& field);
bool DrawButton(const Button& btn, Font font, Color base, Color hover, Color textColor);

// ===============================================
// STATE PATTERN - Clase base abstracta
// ===============================================
class AppState {
public:
    virtual ~AppState() = default;
    virtual void enter(AppContext* context) {}
    virtual void exit(AppContext* context) {}
    virtual AppState* update(AppContext* context) = 0;
    virtual void render(AppContext* context) = 0;
};

// ===============================================
// SINGLETON - Contexto de la aplicación
// ===============================================
class AppContext {
private:
    static AppContext* instance;
    AppState* currentState;
    Usuario usuarioActual;
    Font font;
    Texture2D fondos[4];

    AppContext();

public:
    static const int screenWidth = 800;
    static const int screenHeight = 600;

    static AppContext* getInstance();
    static void destroy();

    void changeState(AppState* newState);
    void update();
    void render();

    // Getters
    Usuario& getUsuario() { return usuarioActual; }
    Font getFont() const { return font; }
    Texture2D getFondo(int index) const { return fondos[index]; }

    ~AppContext();
};

// ===============================================
// ESTADOS CONCRETOS - Declaraciones
// ===============================================

class LoginState : public AppState {
private:
    InputField emailField;
    InputField passField;
    Button loginBtn;
    Button registerBtn;
    bool initialized;

public:
    LoginState();
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class RegistroState : public AppState {
private:
    InputField nombreField;
    InputField correoField;
    InputField passField;
    InputField tipoField;
    Button btnRegistrar;
    Button btnRegresar;
    bool registroExitoso;
    bool initialized;

public:
    RegistroState();
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class MenuUsuarioState : public AppState {
public:
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class MenuAdminState : public AppState {
public:
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class VerPaquetesState : public AppState {
private:
    std::vector<Paquete> paquetes;
    Rectangle regresarBtn;
    Rectangle cuadroFondo;
    float offsetY;
    const float scrollSpeed;
    bool mostrarConfirmacion;
    int confirmFrames;
    std::string correoUsuario;
    bool initialized;

public:
    VerPaquetesState(const std::string& correo);
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class VerHotelesState : public AppState {
private:
    std::vector<Hotel> hoteles;
    Rectangle cuadroFondo;
    Rectangle regresar;
    float offsetY;
    const float cardHeight;
    const float scrollSpeed;
    std::string correoUsuario;
    bool initialized;

public:
    VerHotelesState(const std::string& correo);
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class VerVuelosState : public AppState {
private:
    std::vector<Vuelo> vuelos;
    Rectangle cuadroFondo;
    Button btnRegresar;
    bool mostrarConfirmacion;
    int framesConfirmacion;
    float offsetY;
    const float scrollSpeed;
    std::string correoUsuario;
    bool initialized;

public:
    VerVuelosState(const std::string& correo);
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class VerReservasState : public AppState {
private:
    std::vector<ReservaPaquete> paquetes;
    std::vector<ReservaHotel> hoteles;
    std::vector<ReservaVuelo> vuelos;
    Rectangle regresar;
    Rectangle cuadroPaquetes;
    Rectangle cuadroHoteles;
    Rectangle cuadroVuelos;
    float offsetPaquetes, offsetHoteles, offsetVuelos;
    const float altoReserva;
    const float scrollSpeed;
    std::string correoUsuario;
    bool initialized;

public:
    VerReservasState(const std::string& correo);
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class AgregarPaqueteState : public AppState {
private:
    Rectangle recFondo;
    std::vector<InputField> fields;
    Rectangle btnGuardar;
    Rectangle regresar;
    bool guardado;
    int focus;
    bool initialized;

public:
    AgregarPaqueteState();
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class AgregarHotelState : public AppState {
private:
    InputField nombreField;
    InputField ciudadField;
    InputField precioField;
    Rectangle marco;
    Rectangle btnRegresar;
    Button btnGuardar;
    bool guardado;
    bool initialized;

public:
    AgregarHotelState();
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

class AgregarVueloState : public AppState {
private:
    Rectangle panel;
    InputField origen, destino, fecha, hora, precio;
    std::vector<InputField*> campos;
    Button btnGuardar;
    Button btnRegresar;
    int campoActivo;
    bool guardado;
    bool initialized;

public:
    AgregarVueloState();
    void enter(AppContext* context) override;
    AppState* update(AppContext* context) override;
    void render(AppContext* context) override;
};

