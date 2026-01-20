#include "DTOCapitol.h"

// Constructor por defecto
DTOCapitol::DTOCapitol() {
}

// Constructor parametrizado
DTOCapitol::DTOCapitol(int numeroC, string titolC, string dataEstrenaC, string qualificacioC) {
	numero = numeroC;					// Número del capítulo
	titol = titolC;						// Título del capítulo
	dataEstrena = dataEstrenaC;			// Fecha de estreno del capítulo
	qualificacioEdat = qualificacioC;	// Calificación de edad del capítulo
}

// Constructor parametrizado
DTOCapitol::DTOCapitol(int numeroC, string titolSer, string dataEstrenaC, string qualificacioC, int numeroTem) {
	numero = numeroC;					// Número del capítulo
	titolS = titolSer;					// Título de la serie
	dataEstrena = dataEstrenaC;			// Fecha de estreno del capítulo
	qualificacioEdat = qualificacioC;	// Calificación de edad del capítulo
	numeroT = numeroTem;				// Número de la temporada
}

DTOCapitol::DTOCapitol(PassarelaCapitol capitol) {
	titolS = capitol.getTitolS();					// Título de la serie desde `PassarelaCapitol`
	numero = capitol.getNumeroC();					// Número del capítulo desde `PassarelaCapitol`
	numeroT = capitol.getNumeroT();					// Número de la temporada desde `PassarelaCapitol`
	titol = capitol.getTitolCap();					// Título del capítulo desde `PassarelaCapitol`
	dataEstrena = capitol.getDataEstrena();			// Fecha de estreno desde `PassarelaCapitol`
	qualificacioEdat = capitol.getQualificacio();	// Calificación de edad desde `PassarelaCapitol`
}

// Métodos Getters
// Devuelve el título de la serie
string DTOCapitol::getTitolS() {
	return titolS;
}

// Devuelve el número del capítulo
int DTOCapitol::getNumeroC() {
	return numero;
}

// Devuelve el número de la temporada
int DTOCapitol::getNumeroT() {
	return numeroT;
}

// Devuelve el título del capítulo
string DTOCapitol::getTitol() {
	return titol;
}

// Devuelve la fecha de estreno del capítulo
string DTOCapitol::getDataEstrena() {
	return dataEstrena;
}

// Devuelve la calificación de edad del capítulo
string DTOCapitol::getQualificacio() {
	return qualificacioEdat;
}