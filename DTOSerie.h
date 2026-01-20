#pragma once
#include "PassarelaSerie.h"

class DTOSerie {
private:

    string titol, dataEstrena, descripcio, qualificacioEdat;

public:

    DTOSerie();

    DTOSerie(string titolS, string dataEstrenaS, string descripcioS, string qualificacioEdatS);

    DTOSerie(PassarelaSerie serie);

    string getTitol();

    string getDataEstrena();

    string getDescripcio();

    string getQualificacioEdat();

};
