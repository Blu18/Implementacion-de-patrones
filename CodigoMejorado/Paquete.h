#pragma once

#include "Hotel.h"
#include "Vuelo.h"
#include <json.hpp>

class Paquete
{
private:
	Vuelo vuelo;
	Hotel hotel;

public:
    Paquete() = default;
	Paquete(const Vuelo& vuelo, const Hotel& hotel);

    Vuelo getVuelo() const;
    Hotel getHotel() const;
    float getPrecioTotal() const;

    nlohmann::json to_json() const;

    Paquete from_json(const nlohmann::json& j);
};

