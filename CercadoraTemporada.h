#pragma once
#include "PassarelaTemporada.h"

class CercadoraTemporada {
private:

    int temporadesTotals;

public:

    CercadoraTemporada();

    ~CercadoraTemporada();

    vector<PassarelaTemporada> cercaTemporadesTotales(string titolSerie);

    PassarelaTemporada cercaPerTemporada(string titolSerie);
};

