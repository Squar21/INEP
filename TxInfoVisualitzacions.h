#pragma once
#include "CercadoraVisualitzaPelicula.h"
#include "CercadoraVisualitzaCapitol.h"
#include "DTOVisualitzacioCapitol.h"
#include "DTOVisualitzacioPelicula.h"
#include "PetitFlix.h"

class TxInfoVisualitzacions {
public:

	TxInfoVisualitzacions();

	~TxInfoVisualitzacions();

	void executar();

	DTOVisualitzacioCapitol obteResultatC();

	DTOVisualitzacioPelicula obteResultatP();

private:

	DTOVisualitzacioCapitol resultatC;

	DTOVisualitzacioPelicula resultatP;
};