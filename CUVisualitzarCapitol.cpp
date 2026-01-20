#include "CUVisualitzarCapitol.h"

// Constructora
CUVisualitzarCapitol::CUVisualitzarCapitol() {

}

// Destructora
CUVisualitzarCapitol::~CUVisualitzarCapitol() {

}

// Consulta la información de una serie
// Pre: 'serieNom' contiene el nombre de una serie válida
// Post: Retorna un objeto 'DTOSerie' con la información de la serie consultada
DTOSerie CUVisualitzarCapitol::consultaSerie(string serieNom) {
	TxConsultaSerie operacio(serieNom);
	operacio.executar();
	return operacio.obteResultat();
}

// Consulta la información de las temporadas de una serie
// Pre: 'serieNom' contiene el nombre de una serie válida
// Post: Retorna un objeto 'DTOTemporada' con las temporadas de la serie
DTOTemporada CUVisualitzarCapitol::consultaTemporadaS(string serieNom) {
	TxConsultaTemporada operacio(serieNom);
	operacio.executar();
	return operacio.obteResultatTotals();
}

// Consulta la información de los capítulos de una serie
// Pre: 'serieNom' contiene el nombre de una serie válida y 'numTemporada' es un número de temporada válido
// Post: Retorna una lista de objetos 'DTOCapitol' con los capítulos de la temporada de la serie
vector<DTOCapitol> CUVisualitzarCapitol::consultaCapitol(string serieNom, int numTemporada) {
	TxConsultaCapitol operacio(serieNom, numTemporada);
	operacio.executar();
	return operacio.obteResultat();
}

// Consulta la información de visualización de los capítulos
// Pre: 'serieNom' contiene el nombre de una serie válida y 'numTemporada' es un número de temporada válido
// Post: Retorna una lista de objetos 'DTOVisualitzacioCapitol' con las visualizaciones de los capítulos de la serie
vector<DTOVisualitzacioCapitol> CUVisualitzarCapitol::consultaVisualitzacioC(string serieNom, int numTemporada) {
	TxVisualitzaCapitol operacio(serieNom, numTemporada);
	operacio.executar();
	return operacio.obteResultat();
}

// Realiza la visualización de un capítulo y actualiza el número de visualizaciones
// Pre: 'titolS' es el título de la serie, 'numT' es el número de la temporada, 'numC' es el número del capítulo
// Post: Actualiza el número de visualizaciones del capítulo y guarda la fecha de la visualización en el sistema
void CUVisualitzarCapitol::visualitzarCapitol(string titolS, int numT, int numC) {
	CercadoraVisualitzaCapitol cercadora = CercadoraVisualitzaCapitol();
	PetitFlix& petitflix = PetitFlix::getInstance();
	PassarelaUsuari usuari = petitflix.getUsuari();

	// Obtener la fecha y hora actual 
	auto t = time(nullptr);
	tm* now = localtime(&t);
	char buffer[20];
	strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", now);
	string dataActual = buffer;

	// Consultar las visualizaciones previas del capítulo
	resultat = DTOVisualitzacioCapitol(cercadora.cercaPerVisualitzacio(usuari.getSobrenom(), titolS, numT, numC));

	// Si el capitulo no ha sido visualizada antes, registrar la visualización
	if (resultat.getNumeroVisualitzacio() == -1) {
		PassarelaVisualitzaCapitol visualitzacio(usuari.getSobrenom(), titolS, numT, numC, dataActual, 1);
		visualitzacio.insereix();
		resultat = DTOVisualitzacioCapitol(visualitzacio);
	}
	else {
		// Si ya se ha visualizado, se actualiza el número de visualizaciones y la fecha
		PassarelaVisualitzaCapitol visualitzacio(usuari.getSobrenom(), titolS, numT, numC, dataActual, resultat.getNumeroVisualitzacio());
		visualitzacio.setData(dataActual);
		visualitzacio.setNumV(resultat.getNumeroVisualitzacio() + 1);
		visualitzacio.actualitza();
		resultat = DTOVisualitzacioCapitol(visualitzacio);
	}
}

// Obtiene el resultado de la visualización del capítulo
// Pre: 'visualitzarCapitol' ha sido ejecutado correctamente
// Post: Retorna el objeto 'DTOVisualitzacioCapitol' con los detalles de la visualización
DTOVisualitzacioCapitol CUVisualitzarCapitol::obteResultat() {
	return resultat;
}