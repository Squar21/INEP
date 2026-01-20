#include "TxConsultaUsuari.h"

// Constructora
TxConsultaUsuari::TxConsultaUsuari() {

}

//Destructora
TxConsultaUsuari::~TxConsultaUsuari() {

}

// Método para ejecutar la transacción
void TxConsultaUsuari::executar() {
    // Obtener el usuario actual desde PetitFlix
    PetitFlix& petitflix = PetitFlix::getInstance();
    PassarelaUsuari usuariP = petitflix.getUsuari();

    // DTOUsuari a partir del usuario actual
    resultat = DTOUsuari(usuariP);

    usuari = usuariP;
    
}

// Método para obtener el resultado
DTOUsuari TxConsultaUsuari::obteResultat() {
    return resultat;
}

// Método para obtener el usuari 
PassarelaUsuari TxConsultaUsuari::obteUsuari() {
    return usuari;
}

