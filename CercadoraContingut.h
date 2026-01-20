#pragma once
#include "PassarelaContingut.h"

class CercadoraContingut {
private:

public:

    CercadoraContingut();

    ~CercadoraContingut();

    PassarelaContingut cercaContingutSerie(string titol);

    PassarelaContingut cercaContingutPeli(string titol);

    vector<PassarelaContingut> cercaContingutPeliIT();
};

