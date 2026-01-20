#include "PassarelaTemporada.h"

// Constructora parametrizada
PassarelaTemporada::PassarelaTemporada(string titolSerie, int numero) {
	titolS = titolSerie;	// Inicializa el título de la serie
	numeroT = numero;		// Inicializa el número de la temporada
}

//Constructora per defecte 
PassarelaTemporada::PassarelaTemporada() {

}

//Destructora
PassarelaTemporada::~PassarelaTemporada() {

}

// Métodos Getters
// Devuelve el título de la serie asociada a la temporada
string PassarelaTemporada::getTitol() {
	return titolS;
}

// Devuelve el número de la temporada
int PassarelaTemporada::getNumeroT() {
	return numeroT;
}