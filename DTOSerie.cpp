#include "DTOSerie.h"

// Constructor por defecto
DTOSerie::DTOSerie() {

}

// Constructor parametrizado
DTOSerie::DTOSerie(string titolS, string dataEstrenaS, string descripcioS, string qualificacioEdatS) {
	titol = titolS;							// Título de la serie
	dataEstrena = dataEstrenaS;				// Fecha de estreno de la serie
	descripcio = descripcioS;				// Descripción de la serie
	qualificacioEdat = qualificacioEdatS;	// Calificación por edad de la serie
}

// Constructor parametrizado
DTOSerie::DTOSerie(PassarelaSerie serie) {
	titol = serie.getTitol();				// Título de la serie desde `PassarelaSerie`
	dataEstrena = serie.getDataEstrena();	// Fecha de estreno desde `PassarelaSerie`
}

// Métodos Getters
// Devuelve el título de la serie
string DTOSerie::getTitol() {
	return titol;
}

// Devuelve la fecha de estreno de la serie
string DTOSerie::getDataEstrena() {
	return dataEstrena;
}

// Devuelve la descripción de la serie
string DTOSerie::getDescripcio() {
	return descripcio;
}

// Devuelve la calificación por edad de la serie
string DTOSerie::getQualificacioEdat() {
	return qualificacioEdat;
}