#include "PassarelaVisualitzaCapitol.h"

//Constructora
PassarelaVisualitzaCapitol::PassarelaVisualitzaCapitol(string sobrenomU, string titolSerie, int numT, int numC, string dataV, int numV) {
	sobrenom = sobrenomU;			// Sobrenombre del usuario
	titolS = titolSerie;			// Título de la serie
	numTemporada = numT;			// Número de la temporada
	numCapitol = numC;				// Número del capítulo
	dataVisualitzacio = dataV;		// Fecha de visualización
	numVisualitzacions = numV;		// Número de visualizaciones
}

// Constructor por defecto 
PassarelaVisualitzaCapitol::PassarelaVisualitzaCapitol() {

}

//Destructora
PassarelaVisualitzaCapitol::~PassarelaVisualitzaCapitol() {

}

// Métodos Getters
// Devuelve el sobrenombre del usuario
string PassarelaVisualitzaCapitol::getSobrenom() {
	return sobrenom;
}

// Devuelve el título de la serie
string PassarelaVisualitzaCapitol::getTitol() {
	return titolS;
}

// Devuelve el número de la temporada
int PassarelaVisualitzaCapitol::getNumeroT() {
	return numTemporada;
}

// Devuelve el número del capítulo
int PassarelaVisualitzaCapitol::getNumeroC() {
	return numCapitol;
}

// Devuelve la fecha de visualización
string PassarelaVisualitzaCapitol::getDataV() {
	return dataVisualitzacio;
}

// Devuelve el número de visualizaciones
int PassarelaVisualitzaCapitol::getNumeroV() {
	return numVisualitzacions;
}

// Métodos Setters
// Modifica la fecha de visualización
void PassarelaVisualitzaCapitol::setData(string data) {
	dataVisualitzacio = data;
}

// Modifica el número de visualizaciones
void PassarelaVisualitzaCapitol::setNumV(int numVisu) {
	numVisualitzacions = numVisu;
}

//Métodos CRUD
// Inserta un nuevo registro en la tabla de visualizaciones de capítulos
void PassarelaVisualitzaCapitol::insereix() {
	// Obtiene la instancia única de la conexión a la base de datos
	ConnexioBD& conn = ConnexioBD::getInstance();

	// Crea la consulta SQL para insertar los datos de la visualización
	string query = "INSERT INTO visualitzacio_capitol (sobrenom_usuari, titol_serie, num_temporada, num_capitol, data, num_visualitzacions) "
		"VALUES ('" + sobrenom + "', '" + titolS + "', '" + to_string(numTemporada) + "', '" + to_string(numCapitol) + "', '" +
		dataVisualitzacio + "', 1)";

	// Ejecuta la consulta SQL
	conn.executarComanda(query);
}

// Actualiza un registro existente en la tabla de visualizaciones de capítulos
void PassarelaVisualitzaCapitol::actualitza() {
	// Obtiene la instancia única de la conexión a la base de datos
	ConnexioBD& conn = ConnexioBD::getInstance();

	// Crea la consulta SQL para actualizar la fecha y el número de visualizaciones
	string query = "UPDATE visualitzacio_capitol SET data = '" + dataVisualitzacio + "', num_visualitzacions = '" + to_string(numVisualitzacions + 1) + "' "
		"WHERE sobrenom_usuari = '" + sobrenom + "' AND titol_serie = '" + titolS + "' AND num_temporada = '" + to_string(numTemporada) + "' AND num_capitol = '" + to_string(numCapitol) + "'";
	
	// Ejecuta la consulta SQL
	conn.executarComanda(query);
}

