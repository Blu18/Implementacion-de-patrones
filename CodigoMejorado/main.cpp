// main.cpp 
#include "AppState.h"

int main(void)
{
    // Inicializar el contexto (Singleton)
    AppContext* app = AppContext::getInstance();

    // Establecer estado inicial
    app->changeState(new LoginState());

    while (!WindowShouldClose())
    {
        app->update();
        app->render();
    }

    AppContext::destroy();

    return 0;
}