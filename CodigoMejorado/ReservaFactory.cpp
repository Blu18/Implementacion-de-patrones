#include "ReservaFactory.h"
#include <fstream>

// Crear reserva de paquete
std::unique_ptr<ReservaBase> ReservaFactory::crearReservaPaquete(
    const std::string& correo,
    const Paquete& paquete
) {
    return std::make_unique<ReservaPaquete>(correo, paquete);
}

// Crear reserva de hotel
std::unique_ptr<ReservaBase> ReservaFactory::crearReservaHotel(
    const std::string& correo,
    const Hotel& hotel,
    const std::string& fecha,
    int dias
) {
    return std::make_unique<ReservaHotel>(correo, hotel, fecha, dias);
}

// Crear reserva de vuelo
std::unique_ptr<ReservaBase> ReservaFactory::crearReservaVuelo(
    const std::string& correo,
    const Vuelo& vuelo
) {
    return std::make_unique<ReservaVuelo>(correo, vuelo);
}

// Crear desde JSON
std::unique_ptr<ReservaBase> ReservaFactory::crearDesdeJson(
    TipoReserva tipo,
    const nlohmann::json& j
) {
    std::string correo = j.at("correo");

    switch (tipo) {
    case TipoReserva::PAQUETE: {
        Paquete paquete = Paquete().from_json(j.at("paquete"));
        return crearReservaPaquete(correo, paquete);
    }

    case TipoReserva::HOTEL: {
        Hotel hotel = Hotel().from_json(j.at("hotel"));
        std::string fecha = j.value("fecha", "2024-01-01");
        int dias = j.value("dias", 1);
        return crearReservaHotel(correo, hotel, fecha, dias);
    }

    case TipoReserva::VUELO: {
        Vuelo vuelo = Vuelo::from_json(j.at("vuelo"));
        return crearReservaVuelo(correo, vuelo);
    }
    }

    return nullptr;
}

// Guardar reserva en archivo JSON
bool ReservaFactory::guardarReserva(
    TipoReserva tipo,
    const std::string& correo,
    const std::unique_ptr<ReservaBase>& reserva
) {
    if (!reserva) return false;

    // Determinar nombre de archivo según tipo
    std::string nombreArchivo;
    switch (tipo) {
    case TipoReserva::PAQUETE:
        nombreArchivo = "datos/reservas_" + correo + ".json";
        break;
    case TipoReserva::HOTEL:
        nombreArchivo = "datos/reservasHotel_" + correo + ".json";
        break;
    case TipoReserva::VUELO:
        nombreArchivo = "datos/reservasVuelo_" + correo + ".json";
        break;
    }

    // Leer reservas existentes
    nlohmann::json jArray = nlohmann::json::array();
    std::ifstream inFile(nombreArchivo);
    if (inFile.is_open()) {
        inFile >> jArray;
        inFile.close();
    }

    // Agregar nueva reserva
    jArray.push_back(reserva->to_json());

    // Guardar de vuelta
    std::ofstream outFile(nombreArchivo);
    if (!outFile.is_open()) return false;

    outFile << jArray.dump(4);
    outFile.close();

    return true;
}