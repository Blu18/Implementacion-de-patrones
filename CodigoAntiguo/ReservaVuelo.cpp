#include "ReservaVuelo.h"

ReservaVuelo::ReservaVuelo(const std::string& correo, const Vuelo& vuelo) :
	ReservaBase(correo), vuelo(vuelo)
{}

Vuelo ReservaVuelo::getVuelo() const
{
	return vuelo;
}

float ReservaVuelo::getTotal() const
{
	return vuelo.getPrecio();
}

nlohmann::json ReservaVuelo::to_json() const
{
	return {
		{"correo", correoUsuario},
		{"vuelo", vuelo.to_json()}
	};
}

ReservaVuelo ReservaVuelo::from_json(const nlohmann::json& j)
{
	std::string correo = j.at("correo");
	Vuelo v = v.from_json(j.at("vuelo"));
	return ReservaVuelo(correo, v);
}
