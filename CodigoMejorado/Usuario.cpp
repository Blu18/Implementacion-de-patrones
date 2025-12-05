// usuario.cpp
#include "usuario.h"
#include <fstream>
#include <json.hpp>
using json = nlohmann::json;

Usuario::Usuario() {}

Usuario::Usuario(const std::string& nombre, const std::string& correo, const std::string& contrasena, const std::string& tipo)
    : nombre(nombre), correo(correo), contrasena(contrasena), tipo(tipo) {
}

std::string Usuario::getNombre() const { return nombre; }
std::string Usuario::getCorreo() const { return correo; }
std::string Usuario::getContrasena() const { return contrasena; }
std::string Usuario::getTipo() const { return tipo; }

void Usuario::setNombre(const std::string& nombre) { this->nombre = nombre; }
void Usuario::setCorreo(const std::string& correo) { this->correo = correo; }
void Usuario::setContrasena(const std::string& contrasena) { this->contrasena = contrasena; }
void Usuario::setTipo(const std::string& tipo) { this->tipo = tipo; }

bool Usuario::verificarCredenciales(const std::string& correo, const std::string& contrasena, Usuario& usuarioEncontrado) {
    std::ifstream archivo("datos/usuarios.json");
    if (!archivo.is_open()) return false;

    json j;
    archivo >> j;

    for (const auto& u : j) {
        std::string uCorreo = u["correo"];
        std::string uContrasena = u["contrasena"];

        if (uCorreo == correo && uContrasena == contrasena) {
            usuarioEncontrado = Usuario(
                u["nombre"],
                u["correo"],
                u["contrasena"],
                u["tipo"]
            );
            return true;
        }
    }
    return false;
}
