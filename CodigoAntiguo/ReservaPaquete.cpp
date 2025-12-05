// reserva.cpp
#include "ReservaPaquete.h"

ReservaPaquete::ReservaPaquete(const std::string& correo, const Paquete& paquete)
    : ReservaBase(correo), paquete(paquete) {
}

Paquete ReservaPaquete::getPaquete() const { return paquete; }

float ReservaPaquete::getTotal() const
{
    return paquete.getVuelo().getPrecio() + paquete.getHotel().getPrecioPorNoche();
}

nlohmann::json ReservaPaquete::to_json() const {
    return {
        {"correo", correoUsuario},
        {"paquete", paquete.to_json()}
    };
}

ReservaPaquete ReservaPaquete::from_json(const nlohmann::json& j) {
    std::string correo = j.at("correo");
    Paquete paq = paquete.from_json(j.at("paquete"));
    return ReservaPaquete(correo, paq);
}

