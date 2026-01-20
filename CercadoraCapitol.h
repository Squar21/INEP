#pragma once
#include "PassarelaCapitol.h"

class CercadoraCapitol {
private:

public:

	CercadoraCapitol();

	~CercadoraCapitol();

	vector<PassarelaCapitol> cercaPerTemporada(string titolSerie, int numeroTemporada);

	vector<PassarelaCapitol> cercaPerModalitatCP();

	vector<PassarelaCapitol> cercaPerModalitatIT();

	vector<PassarelaCapitol> cercaPerEstrena();

	vector<PassarelaCapitol> cercaPerEstrenaInfantil();

	PassarelaCapitol cercaCapitol(string titol_serie, int numero_temporada, int numero_capitol);
};

