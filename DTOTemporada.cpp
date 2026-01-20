#include "DTOTemporada.h"

// Constructor por defecto
DTOTemporada::DTOTemporada() {

}

// Constructor parametrizado
DTOTemporada::DTOTemporada(string titolS, int numeroT) {
	titol = titolS;				// Título de la serie
	numTemporada = numeroT;		// Número de temporada
}

// Constructor parametrizado
DTOTemporada::DTOTemporada(PassarelaTemporada serie) {
	titol = serie.getTitol();				// Título de la serie desde `PassarelaTemporada`
	numTemporada = serie.getNumeroT();		// Número de temporada desde `PassarelaTemporada`
}

// Métodos Getters
// Devuelve el número de temporada
int DTOTemporada::getTemporada() {
	return numTemporada;
}