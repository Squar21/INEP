#include "PassarelaContingut.h"

// Constructora parametrizada
PassarelaContingut::PassarelaContingut(string titolC, string descripcioC, string qualificacioC, string tipusC) {
	// Inicializa los atributos de la clase con los valores proporcionados
	titol = titolC;					// Título del contenido
	descripcio = descripcioC;		// Descripción del contenido
	qualificacio = qualificacioC;	// Calificación del contenido
	tipus = tipusC;					// Tipo de contenido (película/serie)
}

// Constructora por defecto
PassarelaContingut::PassarelaContingut() {

}

//Destructora
PassarelaContingut::~PassarelaContingut() {

}

// Métodos Getters

// Obtiene el título del contenido
string PassarelaContingut::getTitol() {
	return titol;
}

// Obtiene la descripción del contenido
string PassarelaContingut::getDescripcio() {
	return descripcio;
}

// Obtiene la calificación del contenido
string PassarelaContingut::getQualificacio() {
	return qualificacio;
}

// Obtiene el tipo del contenido
string PassarelaContingut::getTipus() {
	return tipus;
}
