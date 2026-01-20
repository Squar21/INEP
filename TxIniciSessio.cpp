#include "TxIniciSessio.h"

// Constructora
TxIniciSessio::TxIniciSessio(string sobrenomU, string contrasenyaU) {
	sobrenom = sobrenomU;
	contrasenya = contrasenyaU;
	sessioIniciada = false;
}

// Destructora
TxIniciSessio::~TxIniciSessio() {

}

// Realiza la función de iniciar sesión.
// Pre: 'sobrenom' y 'contrasenya' han sido inicializados.
// Post: Si el usuario y la contraseña son correctos, inicia la sesión, de lo contrario lanza una excepción.
void TxIniciSessio::executar() {		
	CercadoraUsuari userC = CercadoraUsuari();
	PassarelaUsuari userP = userC.cercaPerSobrenom(sobrenom);
	if (userP.getContrasenya() == contrasenya) {
		sessioIniciada = true;
		PetitFlix& petitflix = PetitFlix::getInstance();
		petitflix.iniciarSessio(userP);		
	} else throw exception ("La contrasenya no es correcta.");
}

// Retorna el resultado de la operación.
// Pre: 'executar' ha sido llamado.
// Post: Retorna 'resultat', indicando si la sesión se ha iniciado con éxito.
bool TxIniciSessio::obteResultat()  {
	return sessioIniciada;
}
