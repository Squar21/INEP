#include "TxConsultaCapitol.h"

// Constructora
TxConsultaCapitol::TxConsultaCapitol(string titol, int temporada) {
    titolS = titol;
    temporadaS = temporada;
}

// Destructora
TxConsultaCapitol::~TxConsultaCapitol() {

}

// Busca todos los capítulos de una temporada específica de una serie
// Pre: 'titolS' es el título de una serie válido y 'temporadaS' es un número de temporada positivo
// Post: 'resultat' contiene la lista de DTOCapitol con información de cada capítulo encontrado
void TxConsultaCapitol::executar() {
    CercadoraCapitol cercadora = CercadoraCapitol();
    vector<PassarelaCapitol> capitolsP = cercadora.cercaPerTemporada(titolS, temporadaS);   

    // Lanza una excepción si no hay resultados
    if (capitolsP.empty()) {
        throw runtime_error("El numero de temporada no existeix.");
    }
    // Convierte cada capítulo encontrado a un objeto DTOCapitol y lo añade a 'resultat'
    for (auto& capitol : capitolsP) {
        DTOCapitol infoCapitol(capitol.getNumeroC(), capitol.getTitolCap(), capitol.getDataEstrena(), capitol.getQualificacio());
        resultat.push_back(infoCapitol);
    }    
}

// Retorna la lista de capítulos encontrados
// Pre: 'executar' ha sido llamado y no ha lanzado excepciones
// Post: Retorna 'resultat' con la información de los capítulos encontrados
vector<DTOCapitol> TxConsultaCapitol::obteResultat() {
    return resultat;
}