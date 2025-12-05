#pragma once
#include <string>
#include <vector>

class Usuario {
private:
    std::string nombre;
    std::string correo;
    std::string contrasena;
    std::string tipo; // "admin" o "usuario"

public:
    Usuario();
    Usuario(const std::string& nombre, const std::string& correo, const std::string& contrasena, const std::string& tipo);

    std::string getNombre() const;
    std::string getCorreo() const;
    std::string getContrasena() const;
    std::string getTipo() const;

    void setNombre(const std::string& nombre);
    void setCorreo(const std::string& correo);
    void setContrasena(const std::string& contrasena);
    void setTipo(const std::string& tipo);

    static bool verificarCredenciales(const std::string& correo, const std::string& contrasena, Usuario& usuarioEncontrado);
};

