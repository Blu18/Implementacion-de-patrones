#include "ReservaBase.h"

ReservaBase::ReservaBase(const std::string& correo) : 
	correoUsuario(correo)
{}

std::string ReservaBase::getCorreoUsuario()
{
	return correoUsuario;
}
