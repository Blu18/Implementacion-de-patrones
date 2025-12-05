#pragma once
#include "ReservaBase.h"
#include "ReservaPaquete.h"
#include "ReservaHotel.h"
#include "ReservaVuelo.h"
#include "Paquete.h"
#include "Hotel.h"
#include "Vuelo.h"
#include <memory>
#include <string>
#include <json.hpp>

// FACTORY METHOD PATTERN - Crea diferentes tipos de reservas
class ReservaFactory {
public:
    enum class TipoReserva {
        PAQUETE,
        HOTEL,
        VUELO
    };

    // Método principal - crear reserva con objetos concretos
    static std::unique_ptr<ReservaBase> crearReservaPaquete(
        const std::string& correo,
        const Paquete& paquete
    );

    static std::unique_ptr<ReservaBase> crearReservaHotel(
        const std::string& correo,
        const Hotel& hotel,
        const std::string& fecha = "2024-01-01",
        int dias = 1
    );

    static std::unique_ptr<ReservaBase> crearReservaVuelo(
        const std::string& correo,
        const Vuelo& vuelo
    );

    // Método auxiliar - crear desde JSON
    static std::unique_ptr<ReservaBase> crearDesdeJson(
        TipoReserva tipo,
        const nlohmann::json& j
    );

    // Método para guardar reserva en archivo
    static bool guardarReserva(
        TipoReserva tipo,
        const std::string& correo,
        const std::unique_ptr<ReservaBase>& reserva
    );
};