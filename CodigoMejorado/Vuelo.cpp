// vuelo.cpp
#include "vuelo.h"

Vuelo::Vuelo(const std::string& origen, const std::string& destino, const std::string& fecha, const std::string& hora, float precio)
    : origen(origen), destino(destino), fecha(fecha), hora(hora), precio(precio) {
}

std::string Vuelo::getOrigen() const { return origen; }
std::string Vuelo::getDestino() const { return destino; }
std::string Vuelo::getFecha() const { return fecha; }
std::string Vuelo::getHora() const { return hora; }
float Vuelo::getPrecio() const { return precio; }

nlohmann::json Vuelo::to_json() const {
    return {
        {"origen", origen},
        {"destino", destino},
        {"fecha", fecha},
        {"hora", hora},
        {"precio", precio}
    };
}

Vuelo Vuelo::from_json(const nlohmann::json& j) {
    return Vuelo(
        j.at("origen"),
        j.at("destino"),
        j.at("fecha"),
        j.at("hora"),
        j.at("precio")
    );
}

