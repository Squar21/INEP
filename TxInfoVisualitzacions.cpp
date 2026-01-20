#include "TxInfoVisualitzacions.h"

// Constructora
TxInfoVisualitzacions::TxInfoVisualitzacions() {

}

// Destructora
TxInfoVisualitzacions::~TxInfoVisualitzacions() {

}

// Método para ejecutar la transacción
// Pre: Debe haber un usuario con sesión iniciada en PetitFlix.
// Post: Se obtienen las visualizaciones de películas y capítulos del usuario.
void TxInfoVisualitzacions::executar() {
	CercadoraVisualitzaPelicula visualitzaP = CercadoraVisualitzaPelicula();
	CercadoraVisualitzaCapitol visualitzaS = CercadoraVisualitzaCapitol();

	// Obtener el usuario actual desde PetitFlix
	PetitFlix& petitflix = PetitFlix::getInstance();
	PassarelaUsuari usuari = petitflix.getUsuari();	

	// Obtener todas las visualizaciones de películas del usuario
	vector<PassarelaVisualitzaPelicula> pelicules = visualitzaP.cercaVisualitzacions(usuari.getSobrenom());
	resultatP = DTOVisualitzacioPelicula(usuari.getSobrenom(), "", "", pelicules.size());

	// Obtener todas las visualizaciones de capítulos del usuario
	vector<PassarelaVisualitzaCapitol> capitols = visualitzaS.cercaVisualitzacions(usuari.getSobrenom());	
	resultatC = DTOVisualitzacioCapitol(usuari.getSobrenom(), 0, 0, "", capitols.size());	
}

// Obtener el resultado de las visualizaciones de capítulos
// Pre: 'executar' ha sido llamado.
// Post: Devuelve un DTOVisualitzacioCapitol con el número de capítulos visualizados.
DTOVisualitzacioCapitol TxInfoVisualitzacions::obteResultatC() {
	return resultatC;
}

// Obtener el resultado de las visualizaciones de películas
// Pre: 'executar' ha sido llamado.
// Post: Devuelve un DTOVisualitzacioPelicula con el número de películas visualizadas.
DTOVisualitzacioPelicula TxInfoVisualitzacions::obteResultatP() {
	return resultatP;
}