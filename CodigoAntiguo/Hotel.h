#pragma once
#include <string>
#include "json.hpp"

class Hotel
{
private: 
	std::string nombre;
	std::string ciudad;
	float precioPorNoche;

public:
	Hotel() = default;
	Hotel(const std::string& nombre, const std::string& ciudad, float precioPorNoche);

	std::string getNombre() const;
	std::string getCiudad() const;
	float getPrecioPorNoche() const;

	nlohmann::json to_json() const;
	Hotel from_json(const nlohmann::json& j);

};

