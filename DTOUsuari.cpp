#include "DTOUsuari.h"

// Constructor por defecto
DTOUsuari::DTOUsuari() {

}

// Constructor parametrizado
DTOUsuari::DTOUsuari(string sobrenomU, string nomU, string contrasenyaU, string correuElectronicU, string dataNaixementU, string subscripcioU) {
	sobrenom = sobrenomU;					// Sobrenombre del usuario
	nom = nomU;								// Nombre del usuario
	contrasenya = contrasenyaU;				// Contraseña del usuario
	correuElectronic = correuElectronicU;	// Correo electrónico del usuario
	dataNaixement = dataNaixementU;			// Fecha de nacimiento del usuario
	subscripcio = subscripcioU;				// Tipo de suscripción del usuario
}

// Constructor parametrizado
DTOUsuari::DTOUsuari(PassarelaUsuari usuari) {
	sobrenom = usuari.getSobrenom();			// Sobrenombre desde `PassarelaUsuari`
	nom = usuari.getNom();						// Nombre desde `PassarelaUsuari`
	contrasenya = usuari.getContrasenya();		// Contraseña desde `PassarelaUsuari`
	correuElectronic = usuari.getCorreuE();		// Correo electrónico desde `PassarelaUsuari`
	dataNaixement = usuari.getDataN();			// Fecha de nacimiento desde `PassarelaUsuari`
	subscripcio = usuari.getSubscripcio();		// Suscripción desde `PassarelaUsuari`
}

// Métodos Getters
// Devuelve el sobrenombre del usuario
string DTOUsuari::getSobrenom() {
	return sobrenom;
}

// Devuelve el nombre del usuario
string DTOUsuari::getNom() {
	return nom;
}

// Devuelve la contraseña del usuario
string DTOUsuari::getContrasenya() {
	return contrasenya;
}

// Devuelve el correo electrónico del usuario
string DTOUsuari::getCorreuE() {
	return correuElectronic;
}

// Devuelve la fecha de nacimiento del usuario
string DTOUsuari::getDataN() {
	return dataNaixement;
}

// Devuelve el tipo de suscripción del usuario
string DTOUsuari::getSubscripcio() {
	return subscripcio;
}
