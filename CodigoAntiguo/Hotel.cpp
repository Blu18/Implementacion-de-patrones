// hotel.cpp
#include "hotel.h"

Hotel::Hotel(const std::string& nombre, const std::string& ciudad, float precioPorNoche)
    : nombre(nombre), ciudad(ciudad), precioPorNoche(precioPorNoche) {
}

std::string Hotel::getNombre() const { return nombre; }
std::string Hotel::getCiudad() const { return ciudad; }
float Hotel::getPrecioPorNoche() const { return precioPorNoche; }

nlohmann::json Hotel::to_json() const {
    return {
        {"nombre", nombre},
        {"ciudad", ciudad},
        {"precioPorNoche", precioPorNoche}
    };
}

Hotel Hotel::from_json(const nlohmann::json& j) {
    return Hotel(
        j.at("nombre"),
        j.at("ciudad"),
        j.at("precioPorNoche")
    );
}
