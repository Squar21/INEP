#include "TxEsborrarUsuari.h"

// Constructora
TxEsborrarUsuari::TxEsborrarUsuari(string contrasenya) {
    contrasenyaU = contrasenya;
    result = true;
}

// Destructora
TxEsborrarUsuari::~TxEsborrarUsuari() {
    
}

// Realiza la accion de borrar el usuario actual
// Pre: contraseña esta inicializado
// Post: Si la contraseña es correcta, se borra el usuario y cierra la sesión
void TxEsborrarUsuari::executar() {    

    PetitFlix& flix = PetitFlix::getInstance();
    // Obtenir l'usuari
    PassarelaUsuari usuari = flix.getUsuari();    

    if (usuari.getContrasenya() == contrasenyaU) {
        usuari.esborra(); // Esborra l'usuari
        result = false;
        flix.tancarSessio();
    }
    else {
        throw exception("La contrasenya no es correcta");
    }
}

// Retorna si la acción ha sido exitosa
// Pre: executar ha sido llamado
// Post: Retorna resultado con el éxito de la acción
bool TxEsborrarUsuari::obteResultat() {
    return result;
}