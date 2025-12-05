#pragma once
#include "ReservaBase.h"
#include "Vuelo.h"
#include <json.hpp>

class ReservaVuelo :
    public ReservaBase
{
private: 
    Vuelo vuelo;

public:
    ReservaVuelo() = default;
    ReservaVuelo(const std::string& correo, const Vuelo& vuelo);

    Vuelo getVuelo() const;
    float getTotal() const;

    nlohmann::json to_json() const override;
    ReservaVuelo from_json(const nlohmann::json& j);
};

