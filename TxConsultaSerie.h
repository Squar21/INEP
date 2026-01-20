#pragma once
#include "PassarelaSerie.h"
#include "CercadoraSerie.h"
#include "PassarelaContingut.h"
#include "CercadoraContingut.h"
#include "PetitFlix.h"
#include "PassarelaUsuari.h"
#include "DTOSerie.h"
#include <ctime>
#include <sstream>

class TxConsultaSerie {
private:

	string titolS;
	DTOSerie resultat;

	int calcularEdat(string dataNaixement);

	int obtenirEdatMinima(string qualificacioEdat);

public:

	TxConsultaSerie(string titol);

	~TxConsultaSerie();

	void executar();

	DTOSerie obteResultat();

};

