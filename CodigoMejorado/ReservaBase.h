#pragma once
#include <json.hpp>
#include <string>

class ReservaBase {
protected:
    std::string correoUsuario;

public:
    ReservaBase() = default;
    ReservaBase(const std::string& correo);

    std::string getCorreoUsuario();

    virtual float getTotal() const = 0;
    virtual nlohmann::json to_json() const = 0;
};


