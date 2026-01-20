#include "TxVisualitzaCapitol.h"

// Constructora
TxVisualitzaCapitol::TxVisualitzaCapitol(string titol, int temporada) {
	titolS = titol;
	temporadaS = temporada;
}

// Destructora
TxVisualitzaCapitol::~TxVisualitzaCapitol() {

}

// Consulta las visualizaciones de capítulos de una temporada de una serie por parte del usuario actual
// Pre: 'titolS' es el título de una serie válido, 'temporadaS' es un número de temporada positivo, y un usuario está autenticado en el sistema
// Post: 'resultat' contiene una lista de DTOVisualitzacioCapitol con información de las visualizaciones encontradas
void TxVisualitzaCapitol::executar() {
	CercadoraVisualitzaCapitol cercadora = CercadoraVisualitzaCapitol();
	PetitFlix& petitflix = PetitFlix::getInstance();
	PassarelaUsuari usuari = petitflix.getUsuari();

	vector<PassarelaVisualitzaCapitol> serieP = cercadora.cercaPerSobreNomST(usuari.getSobrenom(), titolS, temporadaS);

	// Convierte cada visualización encontrada a un objeto DTOVisualitzacioCapitol y lo añade a 'resultat'
	for (auto& infoS : serieP) {
		DTOVisualitzacioCapitol infoVisualitzacio(infoS.getTitol(), infoS.getNumeroT(), infoS.getNumeroC(), infoS.getDataV(), infoS.getNumeroV());
		resultat.push_back(infoVisualitzacio);
	}
}

// Retorna la lista de visualizaciones de capítulos encontradas
// Pre: 'executar' ha sido llamado
// Post: Retorna 'resultat' con la información de las visualizaciones de capítulos encontradas
vector<DTOVisualitzacioCapitol> TxVisualitzaCapitol::obteResultat() {
	return resultat;
}