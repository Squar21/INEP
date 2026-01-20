#include "TxConsultaSerie.h"

// Constructora
TxConsultaSerie::TxConsultaSerie(string titol) {
	titolS = titol;
}

// Destructora
TxConsultaSerie::~TxConsultaSerie() {

}


// Calcula la edad a partir de una fecha de nacimiento
// Pre: 'dataNaixement' está en el formato "YYYY-MM-DD"
// Post: Devuelve la edad calculada en años
int TxConsultaSerie::calcularEdat(string dataNaixement) {
    // Extraer el año de la fecha de nacimiento
    int anyNaixement, mesNaixement, diaNaixement;
    stringstream ss(dataNaixement);
    char delimiter;
    ss >> anyNaixement >> delimiter >> mesNaixement >> delimiter >> diaNaixement;

    // Obtener la fecha actual
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int anyActual = now->tm_year + 1900;
    int mesActual = now->tm_mon + 1;
    int diaActual = now->tm_mday;

    // Calcular la edad
    int edat = anyActual - anyNaixement;
    if (mesActual < mesNaixement || (mesActual == mesNaixement && diaActual < diaNaixement)) {
        edat--; // Restar un año si aún no se ha cumplido el cumpleaños este año
    }
    return edat;
}


// Determina la edad mínima requerida para una calificación
// Pre: 'qualificacio' es una calificación válida ("TP", "7+", "12+", "16+", "18+")
// Post: Devuelve la edad mínima requerida para la calificación
int TxConsultaSerie::obtenirEdatMinima(string qualificacio) {
    if (qualificacio == "TP") return 0;  // Todo Público
    if (qualificacio == "7+") return 7;
    if (qualificacio == "12+") return 12;
    if (qualificacio == "16+") return 16;
    if (qualificacio == "18+") return 18;    
}

// Realiza la consulta de una serie y verifica si el usuario cumple con la edad mínima
// Pre: 'titolS' es un título de serie válido y el usuario está autenticado en el sistema
// Post: 'resultat' contiene un DTOSerie con la información de la serie consultada si se cumple la restricción de edad
void TxConsultaSerie::executar() {
    CercadoraSerie cercadoraS = CercadoraSerie();
    CercadoraContingut cercadoraC = CercadoraContingut();
    PetitFlix& petitflix = PetitFlix::getInstance();
    PassarelaUsuari usuari = petitflix.getUsuari();

    // Busca la serie y su contenido
    PassarelaSerie Serie = cercadoraS.cercaPerTitol(titolS); 
    PassarelaContingut ContingutS = cercadoraC.cercaContingutSerie(titolS);

    // Verifica si el usuario cumple con la edad mínima para la serie
    if (calcularEdat(usuari.getDataN()) < obtenirEdatMinima(ContingutS.getQualificacio())) {
        throw std::runtime_error("La serie no es apropiada per a la teva edat.");
    }
    resultat = DTOSerie(Serie.getTitol(), Serie.getDataEstrena(), ContingutS.getDescripcio(), ContingutS.getQualificacio());
}

// Devuelve el resultado de la consulta
// Pre: 'executar' ha sido llamado sin lanzar excepciones
// Post: Devuelve 'resultat' con la información de la serie consultada
DTOSerie TxConsultaSerie::obteResultat() {
	return resultat;
}