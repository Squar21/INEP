#include "DTOVisualitzacioCapitol.h"

// Constructor por defecto
DTOVisualitzacioCapitol::DTOVisualitzacioCapitol() {

}

// Constructor parametrizado
DTOVisualitzacioCapitol::DTOVisualitzacioCapitol(string titolSerie, int numeroTemporada, int numeroCapitol, string dataVisualitzacio, int numeroVisualitzacio) {
	titolS = titolSerie;			// Título de la serie
	numeroT = numeroTemporada;		// Número de temporada
	numeroC = numeroCapitol;		// Número de capítulo
	dataV = dataVisualitzacio;		// Fecha de visualización
	numeroV = numeroVisualitzacio;	// Número de visualización
}

// Constructor parametrizado
DTOVisualitzacioCapitol::DTOVisualitzacioCapitol(PassarelaVisualitzaCapitol visualitzacio) {
	sobrenom = visualitzacio.getSobrenom();		// Sobrenombre del usuario desde `PassarelaVisualitzaCapitol`
	titolS = visualitzacio.getTitol();			// Título de la serie desde `PassarelaVisualitzaCapitol`
	numeroT = visualitzacio.getNumeroT();		// Número de temporada desde `PassarelaVisualitzaCapitol`
	numeroC = visualitzacio.getNumeroC();		// Número de capítulo desde `PassarelaVisualitzaCapitol`
	dataV = visualitzacio.getDataV();			// Fecha de visualización desde `PassarelaVisualitzaCapitol`
	numeroV = visualitzacio.getNumeroV();		// Número de visualización desde `PassarelaVisualitzaCapitol`
}

// Métodos Getters
// Devuelve el título de la serie
string DTOVisualitzacioCapitol::getTitolSerie() {
	return titolS;
}

// Devuelve el número de la temporada
int DTOVisualitzacioCapitol::getNumeroTemporada() {
	return numeroT;
}

// Devuelve el número del capítulo
int DTOVisualitzacioCapitol::getNumeroCapitol() {
	return numeroC;
}

// Devuelve la fecha de visualización
string DTOVisualitzacioCapitol::getDataVisualitzacio() {
	return dataV;
}

// Devuelve el número de visualización
int DTOVisualitzacioCapitol::getNumeroVisualitzacio() {
	return numeroV;
}