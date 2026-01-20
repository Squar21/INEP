#pragma once
#include "PassarelaCapitol.h"

class DTOCapitol {
private:

    int numero;
    int numeroT;
    string titol;
    string titolS;
    string dataEstrena;
    string qualificacioEdat;

public:

    DTOCapitol();

    DTOCapitol(int numeroC, string titolC, string dataEstrenaC, string qualificacioC);

    DTOCapitol(int numeroC, string titolSer, string dataEstrenaC, string qualificacioC, int numeroTem);

    DTOCapitol(PassarelaCapitol capitol);

    string getTitolS();

    int getNumeroC();

    int getNumeroT();

    string getTitol();

    string getDataEstrena();

    string getQualificacio();
};

