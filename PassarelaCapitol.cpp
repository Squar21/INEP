#include "PassarelaCapitol.h"

// Constructora parametrizada
PassarelaCapitol::PassarelaCapitol(string titolSerie, int numeroTemporadaS, int numeroC, string titolC, string dataEstrenaC, string qualificacioC) {
	// Inicializa los atributos de la clase con los valores proporcionados
	titolS = titolSerie;					// Título de la serie
	numeroTemporada = numeroTemporadaS;		// Número de la temporada
	numeroCap = numeroC;					// Número del capítulo
	titolCap = titolC;						// Título del capítulo
	dataEstrena = dataEstrenaC;				// Fecha de estreno del capítulo
	qualificacio = qualificacioC;			// Calificación del capítulo
}

//Constructora per defecte 
PassarelaCapitol::PassarelaCapitol() {

}

//Destructora
PassarelaCapitol::~PassarelaCapitol() {

}

// Métodos Getters

// Obtiene el número del capítulo
int PassarelaCapitol::getNumeroC() {
	return numeroCap; 
}

// Obtiene el título del capítulo
string PassarelaCapitol::getTitolCap() {
	return titolCap; 
}

// Obtiene la fecha de estreno del capítulo
string PassarelaCapitol::getDataEstrena() {
	return dataEstrena; 
}

// Obtiene la calificación del capítulo
string PassarelaCapitol::getQualificacio() {
	return qualificacio; 
}

// Obtiene el título de la serie a la que pertenece el capítulo
string PassarelaCapitol::getTitolS()
{
	return titolS;
}

// Obtiene el número de la temporada
int PassarelaCapitol::getNumeroT() {
	return numeroTemporada;
}
