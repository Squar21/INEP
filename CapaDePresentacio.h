#pragma once
#include "TxRegistrarUsuari.h"
#include "TxEsborrarUsuari.h"
#include "TxTancaSessio.h"
#include "TxConsultaUsuari.h"
#include "TxIniciSessio.h"
#include "TxInfoVisualitzacions.h"
#include "TxPeliculesRelacionades.h"
#include "TxProperesEstrenes.h"
#include "TxConsultaSerie.h"
#include "TxConsultaUltimesNovetats.h"
#include "TxConsultaPeliculesMesVistes.h"
#include "TxConsultarVisualitzacio.h"

#include "CUModificaUsuari.h"
#include "CUVisualitzarCapitol.h"
#include "CUVisualitzarPeli.h"

#include "PetitFlix.h"

#include "DTOCapitol.h"
#include "DTOVisualitzacioCapitol.h"
#include "DTOPelicula.h"
#include "DTOVisualitzacioPelicula.h"
#include "DTOUsuari.h"

#include <regex>
#include <ctime>

using namespace std;

class CapaDePresentacio {
private:

	CapaDePresentacio() {};

	~CapaDePresentacio();	

	bool comprovarData(string data);

	bool comprovarCorreu(string correu);

	string dataFormatter(string data);

public:

	static CapaDePresentacio& getInstance();

	bool processarIniciarSessio();

	bool processarTancarSessio();

	void processarRegistrarUsuari();

	void processarConsultarUsuari();

	void processarModificarUsuari();

	bool processarEsborrarUsuari();

	void processarVisualitzarCapitol();

	void processarVisualitzarPelicula();

	void processarConsultarVisualitzacions();

	void processarConsultarProperesEstrenes(bool sessioIniciada);

	void processarConsultarUltimesNovetats(bool sessioIniciada);

	void processarConsultarPeliculesMesVistes(bool sessioIniciada);
};

