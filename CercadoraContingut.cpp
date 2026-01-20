#include "CercadoraContingut.h"
// Constructor por defecto
CercadoraContingut::CercadoraContingut() {

}

// Destructor por defecto
CercadoraContingut::~CercadoraContingut() {

}

// Busca una serie por título y retorna un objeto PassarelaContingut
PassarelaContingut CercadoraContingut::cercaContingutSerie(string titol) {
	PassarelaContingut c;								// Objeto para almacenar el resultado
	ConnexioBD& con = ConnexioBD::getInstance();	// Obtiene la instancia de la conexión a la base de datos

	// Consulta SQL para buscar el contenido con el título especificado y que sea de tipo "serie"
	string sql = "SELECT * FROM contingut WHERE titol = '" + titol + "' AND tipus = 'serie'";
	ResultSet* res = con.executarConsulta(sql);

	// Si no se encuentran resultados, lanza una excepción
	if (!res->next()) {
		throw runtime_error("El contingut no existeix"); // Mensaje de error si no se encuentra contenido
	}
	else {
		// Si hay resultados, crea un objeto PassarelaContingut con los datos obtenidos
		c = PassarelaContingut(res->getString("titol"), res->getString("descripcio"), res->getString("qualificacio"), res->getString("tipus"));
		delete res; // Libera la memoria asignada al objeto ResultSet
	}
	return c; // Retorna el objeto con los datos del contenido
}

// Busca una película por título y retorna un objeto PassarelaContingut
PassarelaContingut CercadoraContingut::cercaContingutPeli(string titol) {
	PassarelaContingut c;								// Objeto para almacenar el resultado
	ConnexioBD& con = ConnexioBD::getInstance();	// Obtiene la instancia de la conexión a la base de datos

	// Consulta SQL para buscar el contenido con el título especificado y que sea de tipo "pelicula"
	string sql = "SELECT * FROM contingut WHERE titol = '" + titol + "' AND tipus = 'pelicula'";
	ResultSet* res = con.executarConsulta(sql);	// Ejecuta la consulta y obtiene los resultados

	// Si no se encuentran resultados, lanza una excepción
	if (!res->next()) {
		throw runtime_error("El contingut no existeix"); // Mensaje de error si no se encuentra contenido
	}
	else {
		// Si hay resultados, crea un objeto PassarelaContingut con los datos obtenidos
		c = PassarelaContingut(res->getString("titol"), res->getString("descripcio"), res->getString("qualificacio"), res->getString("tipus"));
		delete res; // Libera la memoria asignada al objeto ResultSet
	}
	return c; // Retorna el objeto con los datos del contenido
}

// Busca todas las películas infantiles (clasificación "TP", "7+" o "12+") y retorna un vector con los resultados
vector<PassarelaContingut> CercadoraContingut::cercaContingutPeliIT() {
	vector<PassarelaContingut> contingutIT;				// Vector para almacenar los resultados
	ConnexioBD& con = ConnexioBD::getInstance();	// Obtiene la instancia de la conexión a la base de datos

	// Consulta SQL para obtener todas las películas con clasificación infantil
	string sql = "SELECT * FROM contingut WHERE qualificacio IN ('TP', '7+', '12+') AND tipus = 'pelicula'";
	ResultSet* res = con.executarConsulta(sql); // Ejecuta la consulta y obtiene los resultados

	// Itera sobre los resultados de la consulta
	while (res->next()) {
		// Obtiene los datos de cada fila
		string titolC = res->getString("titol");
		string descripcioC = res->getString("descripcio");
		string qualificacioC = res->getString("qualificacio");
		string tipusC = res->getString("tipus");

		// Crea una instancia de PassarelaContingut con los datos de la fila
		PassarelaContingut contingut(titolC, descripcioC, qualificacioC, tipusC);

		// Añade el objeto al vector de resultados
		contingutIT.push_back(contingut);
	}
	delete res;	// Libera la memoria asignada al objeto ResultSet
	return contingutIT;	// Retorna el vector con los resultados
}