#pragma once
#include "ReservaBase.h"
#include "Hotel.h"
#include "string"

class ReservaHotel :
    public ReservaBase
{
private: 
    Hotel hotel;
    std::string fecha;
    int dias;

public:
    ReservaHotel() = default;
    ReservaHotel(const std::string& correo, const Hotel& hotel, const std::string& fecha, int dias=1);

    Hotel getHotel() const;
    std::string getFecha() const;
    int getDias() const;
    float getTotal() const override;

    nlohmann::json to_json() const override;
    ReservaHotel from_json(const nlohmann::json& j);
};

