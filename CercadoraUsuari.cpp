#include "CercadoraUsuari.h"

// Constructor por defecto
CercadoraUsuari::CercadoraUsuari() {

}

// Destructor por defecto
CercadoraUsuari::~CercadoraUsuari() {

}

// Método para buscar un usuario por su sobrenombre (apellido)
PassarelaUsuari CercadoraUsuari::cercaPerSobrenom(string sobrenomU) {
    PassarelaUsuari u; // Objeto donde se almacenará la información del usuario encontrado
    ConnexioBD& con = ConnexioBD::getInstance(); // Obtiene la instancia de la conexión a la base de datos

    // Consulta SQL para buscar un usuario por su sobrenombre (apellido)
    string sql = "SELECT sobrenom, nom, contrasenya, correu_electronic, DATE(data_naixement) AS data_naixement, subscripcio FROM usuari WHERE sobrenom = '" + sobrenomU + "'";
    ResultSet* res = con.executarConsulta(sql); // Ejecuta la consulta SQL y obtiene el resultado

    // Si no se encuentra ninguna fila en el ResultSet, lanza una excepción
    if (!res->next()) {
        throw runtime_error("El usuari no existeix");
    }
    else {
        // Si se encuentra el usuario, crea un objeto PassarelaUsuari con los datos obtenidos
        u = PassarelaUsuari(res->getString("sobrenom"), res->getString("nom"), res->getString("contrasenya"), res->getString("correu_electronic"), res->getString("data_naixement"), res->getString("subscripcio"));
        delete res; // Libera la memoria asignada al objeto ResultSet
    }
    return u; // Retorna el objeto PassarelaUsuari con los datos del usuario encontrado
}
