// paquete.cpp
#include "paquete.h"

Paquete::Paquete(const Vuelo& vuelo, const Hotel& hotel)
    : vuelo(vuelo), hotel(hotel) {}

Vuelo Paquete::getVuelo() const { return vuelo; }
Hotel Paquete::getHotel() const { return hotel; }
float Paquete::getPrecioTotal() const {
    return vuelo.getPrecio() + hotel.getPrecioPorNoche();
}

nlohmann::json Paquete::to_json() const {
    return {
        {"vuelo", vuelo.to_json()},
        {"hotel", hotel.to_json()},
        {"precioTotal", getPrecioTotal()}
    };
}

Paquete Paquete::from_json(const nlohmann::json& j) {
    Vuelo v = vuelo.from_json(j.at("vuelo"));
    Hotel h = hotel.from_json(j.at("hotel"));
    return Paquete(v, h);
}
