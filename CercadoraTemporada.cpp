#include "CercadoraTemporada.h"

// Constructor por defecto
CercadoraTemporada::CercadoraTemporada() {

}

// Destructor por defecto
CercadoraTemporada::~CercadoraTemporada() {

}

// Método para contar el número total de temporadas de una serie específica
vector<PassarelaTemporada> CercadoraTemporada::cercaTemporadesTotales(string titolSerie) {
    vector<PassarelaTemporada> temporades;
    ConnexioBD& conn = ConnexioBD::getInstance(); // Obtiene la instancia de la conexión a la base de datos

    // Consulta SQL para contar el número total de temporadas de la serie
    string query = "SELECT * FROM temporada WHERE titol_serie = '" + titolSerie + "'";
    ResultSet* res = conn.executarConsulta(query); // Ejecuta la consulta y obtiene el resultado

    while (res->next()) {
        PassarelaTemporada temporada(res->getString("titol_serie"), res->getInt("numero"));
        temporades.push_back(temporada);
    }
    delete res;
    return temporades;
}

// Método para buscar una temporada específica de una serie
PassarelaTemporada CercadoraTemporada::cercaPerTemporada(string titolSerie) {
    PassarelaTemporada t; // Objeto donde se almacenará la temporada encontrada
    ConnexioBD& con = ConnexioBD::getInstance(); // Obtiene la instancia de la conexión a la base de datos

    // Consulta SQL para buscar una temporada por su serie
    string sql = "SELECT * FROM temporada WHERE titol_serie = '" + titolSerie + "'";
    ResultSet* res = con.executarConsulta(sql); // Ejecuta la consulta SQL y obtiene el resultado

    // Si no se encuentra ninguna fila en el ResultSet, lanza una excepción
    if (!res->next()) {
        throw runtime_error("Temporada no existeix");
    }
    else {
        // Si se encuentra la temporada, crea un objeto PassarelaTemporada con los datos obtenidos
        t = PassarelaTemporada(res->getString("titol_serie"), res->getInt("numero"));
        delete res; // Libera la memoria asignada al objeto ResultSet
    }
    return t; // Retorna el objeto PassarelaTemporada con los datos de la temporada encontrada
}
