#include "CUModificaUsuari.h"

// Constructora
CUModificaUsuari::CUModificaUsuari() {}

// Destructora
CUModificaUsuari::~CUModificaUsuari() {}

// Retorna información del usuario actualmente conectado.
// Pre: Cap
// Post: Retorna un objeto con los datos del usuario conectado.
DTOUsuari CUModificaUsuari::consultaUsuari() {
	TxConsultaUsuari operacio; 
	operacio.executar();	
		
	// Retorna los datos del usuario logueado
	return DTOUsuari(operacio.obteUsuari());
}

// Modifica los datos del usuario conectado.
// Pre: Requiere nombre, contraseña, correo electrónico, fecha de nacimiento y modalidadSuscripción.
// Post: Actualiza los datos del usuario conectado en la consola
void CUModificaUsuari::modificarUsuari(string nomU, string contrasenyaU, string correuElectronicU, string dataNaixamentU, string modalitatU) {
	PetitFlix& consola = PetitFlix::getInstance();

	// Actualiza la pantalla con los nuevos datos del usuario
	consola.refrescarPantalla(nomU, contrasenyaU, correuElectronicU, dataNaixamentU, modalitatU);
}
