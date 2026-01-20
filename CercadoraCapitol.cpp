#include "CercadoraCapitol.h"

CercadoraCapitol::CercadoraCapitol() {

}

CercadoraCapitol::~CercadoraCapitol() {

}

vector<PassarelaCapitol> CercadoraCapitol::cercaPerTemporada(string titolSerie, int numeroTemporada) {
    // Vector para almacenar los resultados
    vector<PassarelaCapitol> capitols;

    // Obtiene una referencia a la instancia única de la conexión a la base de datos
    ConnexioBD& con = ConnexioBD::getInstance();

    // Consulta SQL para obtener todos los capítulos de una temporada específica de una serie
    string sql = "SELECT titol_serie, numero_temporada, numero, titol, DATE(data_estrena) AS data_estrena, qualificacio FROM capitol "
        "WHERE titol_serie = '" + titolSerie + "' AND numero_temporada = " + to_string(numeroTemporada) +
        " ORDER BY numero DESC";
    // Ejecuta la consulta
    ResultSet* res = con.executarConsulta(sql);

    // Itera sobre los resultados y crea objetos PassarelaCapitol        
    while (res->next()) {
        string titolSerie = res->getString("titol_serie");
        int numeroTemporada = res->getInt("numero_temporada");
        int numero = res->getInt("numero");
        string titol = res->getString("titol");
        string dataEstrena = res->getString("data_estrena");
        string qualificacio = res->getString("qualificacio");

        // Crea un objeto PassarelaCapitol con los datos obtenidos
        PassarelaCapitol infoCapitol(titolSerie, numeroTemporada, numero, titol, dataEstrena, qualificacio);
        
        // Lo añade al vector
        capitols.push_back(infoCapitol);
    }
    // Libera la memoria del resultado de la consulta
    delete res;

    // Retorna el vector de capítulos
    return capitols;
}

vector<PassarelaCapitol> CercadoraCapitol::cercaPerModalitatCP() {
    vector<PassarelaCapitol> capitols;
    ConnexioBD& con = ConnexioBD::getInstance();

    // Consulta SQL para obtener capítulos estrenados antes de la fecha actual
    string sql = "SELECT titol_serie, numero_temporada, numero, titol, DATE(data_estrena) AS data_estrena, qualificacio FROM capitol "
        "WHERE data_estrena < CURDATE() ORDER BY data_estrena DESC LIMIT 5";
    ResultSet* res = con.executarConsulta(sql);

    // Bucle para iterar sobre las filas del ResultSet        
    while (res->next()) {
        string titolSerie = res->getString("titol_serie");
        int numeroTemporada = res->getInt("numero_temporada");
        int numero = res->getInt("numero");
        string titol = res->getString("titol");
        string dataEstrena = res->getString("data_estrena");
        string qualificacio = res->getString("qualificacio");

        PassarelaCapitol infoCapitol(titolSerie, numeroTemporada, numero, titol, dataEstrena, qualificacio);

        capitols.push_back(infoCapitol);
    }
    delete res;
    return capitols;
}

vector<PassarelaCapitol> CercadoraCapitol::cercaPerModalitatIT() {
    vector<PassarelaCapitol> capitols;
    ConnexioBD& con = ConnexioBD::getInstance();

    // Consulta SQL para obtener capítulos infantiles estrenados antes de la fecha actual
    string sql = "SELECT titol_serie, numero_temporada, numero, titol, DATE(data_estrena) AS data_estrena, qualificacio FROM capitol "
        "WHERE data_estrena < CURDATE() AND qualificacio IN ('TP', '7+', '12+') "
        "ORDER BY data_estrena DESC LIMIT 5";
    ResultSet* res = con.executarConsulta(sql);

    // Bucle para iterar sobre las filas del ResultSet        
    while (res->next()) {
        string titolSerie = res->getString("titol_serie");
        int numeroTemporada = res->getInt("numero_temporada");
        int numero = res->getInt("numero");
        string titol = res->getString("titol");
        string dataEstrena = res->getString("data_estrena");
        string qualificacio = res->getString("qualificacio");

        PassarelaCapitol infoCapitol(titolSerie, numeroTemporada, numero, titol, dataEstrena, qualificacio);

        capitols.push_back(infoCapitol);
    }
    delete res;
    return capitols;
}

vector<PassarelaCapitol> CercadoraCapitol::cercaPerEstrena()
{
    vector<PassarelaCapitol> capitols;
    ConnexioBD& con = ConnexioBD::getInstance();

    // Consulta SQL para obtener capítulos futuros ordenados por fecha de estreno
    string sql = "SELECT titol_serie, numero_temporada, numero, titol, DATE(data_estrena) AS data_estrena, qualificacio FROM capitol WHERE data_estrena > CURDATE() ORDER BY data_estrena ASC";
    ResultSet* res = con.executarConsulta(sql);

    // Bucle para iterar sobre las filas del ResultSet        
    while (res->next()) {
        string titolSerie = res->getString("titol_serie");
        int numeroTemporada = res->getInt("numero_temporada");
        int numero = res->getInt("numero");
        string titol = res->getString("titol");
        string dataEstrena = res->getString("data_estrena");
        string qualificacio = res->getString("qualificacio");

        PassarelaCapitol infoCapitol(titolSerie, numeroTemporada, numero, titol, dataEstrena, qualificacio);

        capitols.push_back(infoCapitol);
    }
    delete res;
    return capitols;
}

vector<PassarelaCapitol> CercadoraCapitol::cercaPerEstrenaInfantil() {
    vector<PassarelaCapitol> capitols;
    ConnexioBD& con = ConnexioBD::getInstance();
    
    // Consulta SQL para obtener capítulos infantiles futuros ordenados por fecha de estreno
    string sql = "SELECT titol_serie, numero_temporada, numero, titol, DATE(data_estrena) AS data_estrena, qualificacio FROM capitol WHERE data_estrena > CURDATE() AND qualificacio IN ('TP', '7+', '12+')"
        " ORDER BY data_estrena ASC";
    ResultSet* res = con.executarConsulta(sql);

    // Bucle para iterar sobre las filas del ResultSet        
    while (res->next()) {
        string titolSerie = res->getString("titol_serie");
        int numeroTemporada = res->getInt("numero_temporada");
        int numero = res->getInt("numero");
        string titol = res->getString("titol");
        string dataEstrena = res->getString("data_estrena");
        string qualificacio = res->getString("qualificacio");

        PassarelaCapitol infoCapitol(titolSerie, numeroTemporada, numero, titol, dataEstrena, qualificacio);

        capitols.push_back(infoCapitol);
    }
    delete res;
    return capitols;
}

PassarelaCapitol CercadoraCapitol::cercaCapitol(string titol_serie, int numero_temporada, int numero_capitol)
{
    PassarelaCapitol Capitol;
    ConnexioBD& con = ConnexioBD::getInstance();

    // Consulta SQL para buscar un capítulo específico
    string sql = "SELECT * FROM capitol WHERE(titol_serie = '" + titol_serie + "' AND numero_temporada = '" + to_string(numero_temporada) + "' AND numero = '" + to_string(numero_capitol) + "')";
    ResultSet* res = con.executarConsulta(sql);

    // Si no hay resultados, lanza una excepción
    if (!res->next()) {
        throw runtime_error("No existeix el capitol");
    }
    else {
        // Crea un objeto PassarelaCapitol con los datos del capítulo encontrado
        PassarelaCapitol infoCapitol(res->getString("titol_serie"), res->getInt("numero_temporada"), res->getInt("numero"), res->getString("titol"), res->getString("data_estrena"), res->getString("qualificacio"));
        Capitol = infoCapitol;
        delete res;
    }
    return Capitol;
}
