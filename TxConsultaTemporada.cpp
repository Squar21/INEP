#include "TxConsultaTemporada.h"

// Constructora
TxConsultaTemporada::TxConsultaTemporada(string titol) {
	titolS = titol;
}

// Destructora
TxConsultaTemporada::~TxConsultaTemporada() {

}

// Consulta el número total de temporadas de una serie
// Pre: 'titolS' es un título de serie válido
// Post: 'temporadesTotals' contiene un DTOTemporada con el título de la serie y el número total de temporadas
void TxConsultaTemporada::executar() {
	CercadoraTemporada cercadora = CercadoraTemporada();	
	vector<PassarelaTemporada> infoTemporada = cercadora.cercaTemporadesTotales(titolS);
	
	// Crea el objeto DTOTemporada con el título de la serie y el número total de temporadas
	temporadesTotals = DTOTemporada(infoTemporada[0].getTitol(), infoTemporada.size());
}


// Devuelve el resultado de la consulta de temporadas
// Pre: 'executar' ha sido llamado y no ha lanzado excepciones
// Post: Devuelve 'temporadesTotals' con el título de la serie y el número total de temporadas
DTOTemporada TxConsultaTemporada::obteResultatTotals() {
	return temporadesTotals;
}