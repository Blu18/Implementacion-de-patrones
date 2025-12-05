#include "ReservaHotel.h"

ReservaHotel::ReservaHotel(const std::string& correo, const Hotel& hotel, const std::string& fecha, int dias) : 
	ReservaBase(correo), hotel(hotel), fecha(fecha), dias(dias)
{}

Hotel ReservaHotel::getHotel() const
{
	return hotel;
}

std::string ReservaHotel::getFecha() const
{
	return fecha;
}

int ReservaHotel::getDias() const
{
	return dias;
}

float ReservaHotel::getTotal() const
{
	return hotel.getPrecioPorNoche();
}

nlohmann::json ReservaHotel::to_json() const
{
	return {
		{"correo", correoUsuario},
		{"hotel", hotel.to_json()},
		{"dias", dias}
	};
}

ReservaHotel ReservaHotel::from_json(const nlohmann::json& j)
{
	std::string correo = j.at("correo");
	Hotel h = hotel.from_json(j.at("hotel"));
	int d = j.at("dias");
	return ReservaHotel(correo, h, fecha, d);
}
