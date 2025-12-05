#pragma once
#include <string>
#include <json.hpp>

class Vuelo 
{
private:
    std::string origen;
    std::string destino;
    std::string fecha;
    std::string hora;
    float precio;

public:
    Vuelo() = default;
    Vuelo(const std::string& origen, const std::string& destino, const std::string& fecha, const std::string& hora, float precio);

    std::string getOrigen() const;
    std::string getDestino() const;
    std::string getFecha() const;
    std::string getHora() const;
    float getPrecio() const;

    nlohmann::json to_json() const;
    static Vuelo from_json(const nlohmann::json& j);
};

