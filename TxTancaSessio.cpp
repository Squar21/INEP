#include "TxTancaSessio.h"

// Constructor: Inicializa 'resultado' a true.
TxTancaSessio::TxTancaSessio() {
	sessioIniciada = true;
}

// Destructor: No realiza ninguna acción específica.
TxTancaSessio::~TxTancaSessio() {

}

// Realiza la lógica para cerrar la sesión.
// Pre: Ninguna
// Post: Si la sesión se ha cerrado correctamente, 'resultado' es false.
void TxTancaSessio::executar() {
	PetitFlix& petitflix = PetitFlix::getInstance();
	petitflix.tancarSessio();
	sessioIniciada = false;
}

// Retorna el estado de la transacción.
// Pre: 'executar' ha sido llamado.
// Post: Retorna true si la sesión sigue activa, false si se ha cerrado.
bool TxTancaSessio::obteResultat() {
	return sessioIniciada;
}
