#include "PassarelaUsuari.h"

// Constructor parametrizado
PassarelaUsuari::PassarelaUsuari(string sobrenomU, string nomU, string contrasenyaU, string correuElectronicU, string dataNaixementU, string subscripcioU) {
	sobrenom = sobrenomU;					// Sobrenombre del usuario
	nom = nomU;								// Nombre del usuario
	contrasenya = contrasenyaU;				// Contraseña del usuario
	correuElectronic = correuElectronicU;	// Correo electrónico del usuario
	dataNaixement = dataNaixementU;			// Fecha de nacimiento del usuario
	subscripcio = subscripcioU;				// Tipo de suscripción del usuario
}

//Constructora per defecte (per poder posar una PassarelaUsuari com a atribut a la classe Petitflix)
PassarelaUsuari::PassarelaUsuari() {

}

//Destructora
PassarelaUsuari::~PassarelaUsuari() {

}

// Métodos Getters
// Devuelve el sobrenombre del usuario
string PassarelaUsuari::getSobrenom() {
	return sobrenom;
}

// Devuelve el nombre del usuario
string PassarelaUsuari::getNom() {
	return nom;
}

// Devuelve la contraseña del usuario
string PassarelaUsuari::getContrasenya() {
	return contrasenya;
}

// Devuelve el correo electrónico del usuario
string PassarelaUsuari::getCorreuE() {
	return correuElectronic;
}

// Devuelve la fecha de nacimiento del usuario
string PassarelaUsuari::getDataN() {
	return dataNaixement;
}

// Devuelve el tipo de suscripción del usuario
string PassarelaUsuari::getSubscripcio() {
	return subscripcio;
}

// Métodos Setters
// Modifica el nombre del usuario
void PassarelaUsuari::setNom(string nomU) {
	nom = nomU;
}

// Modifica la contraseña del usuario
void PassarelaUsuari::setContrasenya(string contrasenyaU) {
	contrasenya = contrasenyaU;
}

// Modifica el correo electrónico del usuario
void PassarelaUsuari::setCorreuE(string correuElectronicU) {
	correuElectronic = correuElectronicU;
}

// Modifica la fecha de nacimiento del usuario
void PassarelaUsuari::setDataN(string dataNaixementU) {
	dataNaixement = dataNaixementU;
}

// Modifica el tipo de suscripción del usuario
void PassarelaUsuari::setSubscripcio(string subscripcioU) {
	subscripcio = subscripcioU;
}

//Métodos CRUD
// Inserta un nuevo usuario en la base de datos
void PassarelaUsuari::insereix() {
	// Obtiene la instancia única de la conexión a la base de datos
	ConnexioBD& conn = ConnexioBD::getInstance();

	// Crea la consulta SQL para insertar los datos del usuario
	string query = "INSERT INTO usuari (sobrenom, nom, contrasenya, correu_electronic, data_naixement, subscripcio) "
		"VALUES ('" + sobrenom + "', '" + nom + "', '" + contrasenya + "', '" + correuElectronic + "', '" +
		dataNaixement + "', '" + subscripcio + "')";

	// Ejecuta la consulta SQL
	conn.executarComanda(query);
}

// Modifica un usuario existente en la base de datos
void PassarelaUsuari::modifica() {
	// Obtiene la instancia única de la conexión a la base de datos
	ConnexioBD& conn = ConnexioBD::getInstance();

	// Crea la consulta SQL para actualizar los datos del usuario
	string query = "UPDATE usuari SET nom = '" + nom + "', contrasenya = '" + contrasenya + "', correu_electronic = '" + correuElectronic + "', data_naixement = '" + dataNaixement + "', subscripcio = '" + subscripcio + "' WHERE sobrenom = '" + sobrenom + "'";
	
	// Ejecuta la consulta SQ
	conn.executarComanda(query);
}

// Elimina un usuario de la base de datos
void PassarelaUsuari::esborra() {
	// Obtiene la instancia única de la conexión a la base de datos
	ConnexioBD& conn = ConnexioBD::getInstance();

	// Crea la consulta SQL para eliminar al usuario identificado por su sobrenombre
	string query = "DELETE FROM usuari WHERE (sobrenom = '" + sobrenom + "')";

	// Ejecuta la consulta SQL
	conn.executarComanda(query);
}
