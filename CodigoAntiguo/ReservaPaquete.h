#pragma once
#include "ReservaBase.h"
#include "Paquete.h"
#include "json.hpp"
#include <string>

class ReservaPaquete : public ReservaBase
{
private: 
	Paquete paquete;

public:
    ReservaPaquete() = default;
    ReservaPaquete(const std::string& correo, const Paquete& paquete);

    Paquete getPaquete() const;
    float getTotal() const override;

    nlohmann::json to_json() const override;
    ReservaPaquete from_json(const nlohmann::json& j);
};

