#include "PetitFlix.h"

// Método para obtener la instancia única de la clase (Singleton)
PetitFlix& PetitFlix::getInstance() {
	static PetitFlix instance;		// Se crea una única instancia estática
	return instance;				// Devuelve la instancia única
}

// Getter para obtener el usuario
PassarelaUsuari PetitFlix::getUsuari() {
	return usuari;	// Devuelve el usuario actual
}

// Método para iniciar sesión con un usuario
void PetitFlix::iniciarSessio(PassarelaUsuari userP) {
	usuari = userP;		// Establece el usuario actual con los datos proporcionados
}

// Método para cerrar sesión
void PetitFlix::tancarSessio() {

}

// Método para refrescar la pantalla con nuevos datos del usuario
void PetitFlix::refrescarPantalla(string nomU, string contrasenyaU, string correuElectronicU, string dataNaixamentU, string modalitatU) {
	string correuAntic = usuari.getCorreuE();	// Guarda el correo electrónico antiguo del usuario
	try {
		// Actualiza los atributos del usuario con los nuevos valores
		usuari.setNom(nomU);
		usuari.setContrasenya(contrasenyaU);
		usuari.setCorreuE(correuElectronicU);
		usuari.setDataN(dataNaixamentU);
		usuari.setSubscripcio(modalitatU);

		// Realiza la actualización en la base de datos (método `modifica` de la clase `PassarelaUsuari`)
		usuari.modifica();
	}
	catch (...) {
		// Si ocurre un error durante la actualización (por ejemplo, el correo electrónico ya existe), se restauran los valores anteriores
		usuari.setCorreuE(correuAntic);

		// Si el correo electrónico ha cambiado y ya existe, lanza una excepción
		if (correuAntic != correuElectronicU) throw exception("El correu electronic ja existeix.");
	}

}