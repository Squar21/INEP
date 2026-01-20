#include "CapaDePresentacio.h"

// Constructora
CapaDePresentacio& CapaDePresentacio::getInstance() {
	static CapaDePresentacio instance;
	return instance;
}

// Destructora
CapaDePresentacio::~CapaDePresentacio() {

}

//Función privada para comprobar que el correo tiene un formato correcto
bool CapaDePresentacio::comprovarCorreu(string correu) {
	regex pattern(R"(^[a-zA-Z0-9]+([._-]?[a-zA-Z0-9]+)*@[a-zA-Z0-9-]+(\.[a-zA-Z]{2,4})+$)");
	return regex_match(correu, pattern);
}

//Función privada para comprobar que la fecha introducida por el usuario tiene un formato correcto
bool CapaDePresentacio::comprovarData(string data) {
	// Verificar formato con regex para DD/MM/AAAA
	std::regex dataRegex("^\\d{2}/\\d{2}/\\d{4}$");
	if (!std::regex_match(data, dataRegex)) {
		return false; // El formato no coincide
	}

	// Extraer día, mes y año
	int dia, mes, any;
	char delimiter;
	std::istringstream dataStream(data);
	dataStream >> dia >> delimiter >> mes >> delimiter >> any;

	// Validar rango básico de día, mes y año
	if (mes < 1 || mes > 12 || dia < 1 || dia > 31 || any <= 0) {
		return false; // Rango inválido
	}

	// Crear estructura `tm` para la fecha ingresada
	struct tm inputDate = {};
	inputDate.tm_year = any - 1900; // Años desde 1900
	inputDate.tm_mon = mes - 1;     // Meses de 0 a 11
	inputDate.tm_mday = dia;

	// Convertir a tiempo UNIX para validación
	time_t inputTime = mktime(&inputDate);
	if (inputTime == -1) {
		return false; // Fecha no válida
	}

	// Comprobar si `mktime` ajustó la fecha (por ejemplo, 31/02/2023 sería ajustado)
	if (inputDate.tm_year != any - 1900 || inputDate.tm_mon != mes - 1 || inputDate.tm_mday != dia) {
		return false; // Fecha no válida
	}

	// Obtener la fecha actual
	time_t currentTime = time(0);
	struct tm currentDate;
	localtime_s(&currentDate, &currentTime);

	// Comprobar que la fecha no sea futura
	if (difftime(inputTime, currentTime) > 0) {
		return false; // Fecha futura
	}

	return true; // La fecha es válida
}

//Función para traducir el formato entre el que se utiliza en la interfaz y el que se utiliza en la base de datos y viceversa
string CapaDePresentacio::dataFormatter(string fecha) {
	int dia, mes, anyo, hora = 0, minuto = 0;
	char delimiter;
	istringstream fecha_stream(fecha);

	// Si la fecha contiene "/"
	if (fecha.find('/') != string::npos) {
		// Convertir de dd/mm/yyyy a yyyy-mm-dd
		fecha_stream >> dia >> delimiter >> mes >> delimiter >> anyo;
		return to_string(anyo) + "-" + (mes < 10 ? "0" : "") + to_string(mes) + "-" + (dia < 10 ? "0" : "") + to_string(dia);
	}
	// Si la fecha contiene "-"
	else if (fecha.find('-') != string::npos) {
		size_t espacio_pos = fecha.find(' ');
		if (espacio_pos != string::npos) {
			// Formato datetime: yyyy-mm-dd hh:mm:ss
			string fecha_sola = fecha.substr(0, espacio_pos);
			string hora_sola = fecha.substr(espacio_pos + 1);
			istringstream fecha_partes(fecha_sola);
			istringstream hora_partes(hora_sola);

			// Parsear fecha
			fecha_partes >> anyo >> delimiter >> mes >> delimiter >> dia;

			// Parsear hora
			hora_partes >> hora >> delimiter >> minuto;

			return (dia < 10 ? "0" : "") + to_string(dia) + "/" + (mes < 10 ? "0" : "") + to_string(mes) + "/" + to_string(anyo) +
				" " + (hora < 10 ? "0" : "") + to_string(hora) + ":" + (minuto < 10 ? "0" : "") + to_string(minuto);
		}
		else {
			// Formato fecha: yyyy-mm-dd
			fecha_stream >> anyo >> delimiter >> mes >> delimiter >> dia;
			return (dia < 10 ? "0" : "") + to_string(dia) + "/" + (mes < 10 ? "0" : "") + to_string(mes) + "/" + to_string(anyo);
		}
	}

	return ""; // Si el formato no coincide con ninguno esperado
}

bool CapaDePresentacio::processarIniciarSessio() {
	cin.ignore();
	string sobrenomU, contrasenyaU;
	bool sessio = false;
	system("CLS");
	cout << "** Iniciar sessio **" << "\n";
	cout << "Sobrenom: ";
	getline(cin, sobrenomU);
	cout << "Contrasenya: ";
	getline(cin, contrasenyaU);
	TxIniciSessio iniSessio(sobrenomU, contrasenyaU);
	try {
		iniSessio.executar();
	}
	catch (const exception& e) {
		cout << e.what() << "\n";		
	}
	if (iniSessio.obteResultat()) cout << "Sessio iniciada correctament!" << "\n";
	return iniSessio.obteResultat();
}

bool CapaDePresentacio::processarTancarSessio() {
	cin.ignore();
	string resposta;
	system("CLS");
	cout << "** Tancar sessio **" << "\n";
	cout << "Vols tancar la sessio? (S/N) ";
	getline(cin, resposta);
	TxTancaSessio tancaSessio;
	if (resposta == "S" || resposta == "s") {
		tancaSessio.executar();
		cout << "Sessio tancada correctament!" << "\n";
	}
	else if (resposta == "N") {
		cout << "\n";
		return true;
	}
	else {
		cout << "Has de contestar amb S o N!" << "\n";
	}
	return tancaSessio.obteResultat();
}

void CapaDePresentacio::processarRegistrarUsuari() {
	string nom, sobrenom, contrasenya, correuElectronic, dataNaixement, modalitatSubs;
	int opcio;
	cin.ignore();
	system("CLS");
	cout << "** Registrar usuari **" << "\n";
	cout << "Nom complet: ";
	getline(cin, nom);
	cout << "Sobrenom: ";
	getline(cin, sobrenom);
	cout << "Contrasenya: ";
	getline(cin, contrasenya);
	cout << "Correu electronic: ";
	getline(cin, correuElectronic);
	if (!comprovarCorreu(correuElectronic)) {
		cout << "Correu no valid." << "\n\n";
		return;
	}
	// Validar fecha de nacimiento
	while (true) {
		cout << "Data de naixement (DD/MM/YYYY): ";
		getline(cin, dataNaixement);

		if (comprovarData(dataNaixement)) {
			break; 
		}
		else {
			cout << "La data introduida no es valida. Torna-ho a intentar." << "\n";
		}
	}

	cout << "Modalitats de subscripcio disponibles" << "\n";
	cout << " > 1. Completa" << "\n";
	cout << " > 2. Cinefil" << "\n";
	cout << " > 3. Infantil" << "\n";
	cout << "Escull modalitat: ";

	if (!(cin >> opcio)) {
		cout << "Selecciona una opcio valida amb les tecles de l' 1 al 3" << endl;
		cin.clear(); 
		cin.ignore(); 
		return;
	}

	switch (opcio) {
	case 1:
		modalitatSubs = "Completa";
		break;
	case 2:
		modalitatSubs = "Cinefil";
		break;
	case 3:
		modalitatSubs = "Infantil";
		break;
	default:
		cout << "Modalitat no existeix" << "\n";
		return;
	}
	TxRegistrarUsuari usuariRegistrat(nom, sobrenom, contrasenya, correuElectronic, dataFormatter(dataNaixement), modalitatSubs);
	try {
		usuariRegistrat.executar();
	}
	catch (const exception& e) {
		cout << e.what() << "\n" << "\n";
		return;
	}
	cout << "Nou usuari registrat correctament!" << "\n" << "\n";
}

bool CapaDePresentacio::processarEsborrarUsuari() {
	cin.ignore();
	string contrasenya;
	bool sessio = true;
	system("CLS");
	wcout << "** Esborrar usuari **" << "\n";
	wcout << "Per confirmar l'esborrat, s'ha d'entrar la contrasenya ..." << "\n";
	wcout << "Contrasenya: ";
	getline(cin, contrasenya);

	TxEsborrarUsuari usuariEliminat(contrasenya);
	try {
		usuariEliminat.executar();
		cout << "Usuari esborrat correctament!" << "\n";
	}
	catch (const exception& e) {
		cout << e.what() << "\n";
	}
	return usuariEliminat.obteResultat();
}

void CapaDePresentacio::processarConsultarUsuari() {
	cin.ignore();
	system("CLS");
	cout << "** Consulta usuari **" << "\n";
	TxConsultaUsuari consulta;
	try {
		consulta.executar();
	}
	catch (const exception& e) {
		cout << "Error: " << e.what() << "\n" << "\n";
	}

	DTOUsuari resultat = consulta.obteResultat();
	cout << "Nom complet: " << resultat.getNom() << "\n";
	cout << "Sobrenom: " << resultat.getSobrenom() << "\n";
	cout << "Correu electronic: " << resultat.getCorreuE() << "\n";
	cout << "Data naixement (DD/MM/AAAA): " << dataFormatter(resultat.getDataN()) << "\n";
	cout << "Modalitat subscripcio: " << resultat.getSubscripcio() << "\n";
	cout << "\n";

	TxInfoVisualitzacions visualitzacions;
	try {
		visualitzacions.executar();
		DTOVisualitzacioCapitol infoVisualitzacionsC = visualitzacions.obteResultatC();
		DTOVisualitzacioPelicula infoVisualitzacionsP = visualitzacions.obteResultatP();
		cout << infoVisualitzacionsP.getNumeroVisualitzacio() << " pelicules visualitzades." << "\n";
		cout << infoVisualitzacionsC.getNumeroVisualitzacio() << " capitols visualitzades." << "\n";
	}
	catch (const exception& e) {
		cout << "Error: " << e.what() << "\n" << "\n";
	}
}

void CapaDePresentacio::processarModificarUsuari() {
	cin.ignore();
	system("CLS");
	string input;
	int opcio;
	cout << "** Modifica usuari **" << "\n";
	CUModificaUsuari cuModificaUsuari;
	DTOUsuari usuari = cuModificaUsuari.consultaUsuari();
	cout << "Nom complet: " << usuari.getNom() << "\n";
	cout << "Sobrenom: " << usuari.getSobrenom() << "\n";
	cout << "Correu electronic: " << usuari.getCorreuE() << "\n";
	cout << "Data naixement (DD/MM/AAAA): " << dataFormatter(usuari.getDataN()) << "\n";
	cout << "Modalitat subscripcio: " << usuari.getSubscripcio() << "\n\n";
	cout << "Omplir la informacio que es vol modificar ..." << "\n";

	// Capturar i actualitzar dades
	string nom = usuari.getNom();
	cout << "Nom complet: ";
	getline(cin, input);
	if (!input.empty()) nom = input;
	string contrasenya = usuari.getContrasenya();
	cout << "Contrasenya: ";
	getline(cin, input);
	if (!input.empty()) contrasenya = input;
	string correu = usuari.getCorreuE();
	cout << "Correu electronic: ";
	getline(cin, input);
	if (!input.empty() && comprovarCorreu(input)) correu = input;
	string dataNaixement = dataFormatter(usuari.getDataN());
	cout << "Data naixement (DD/MM/AAAA): ";
	getline(cin, input);
	if (!input.empty() && comprovarData(input)) dataNaixement = input;
	string subscripcio = usuari.getSubscripcio();
	cout << "Modalitat subscripcio: ";
	cout << "\n" << " > 1. Completa" << "\n";
	cout << " > 2. Cinefil" << "\n";
	cout << " > 3. Infantil" << "\n";
	cout << "Escull modalitat: ";

	if (!(cin >> opcio)) {
		cout << "Selecciona una opcio valida amb les tecles de l' 1 al 3" << endl;
		cin.clear();
		cin.ignore();
		return;
	}
	switch (opcio) {
	case 1:
		input = "Completa";
		break;
	case 2:
		input = "Cinefil";
		break;
	case 3:
		input = "Infantil";
		break;
	default:
		cout << "Modalitat no existeix. Escull una de les modalitats mostrades" << "\n";
		return;
	}
	getline(cin, input);
	if (!input.empty()) subscripcio = input;

	try {
		cuModificaUsuari.modificarUsuari(nom, contrasenya, correu, dataFormatter(dataNaixement), subscripcio);
		cout << "\n" << "** Dades usuari modificades **" << "\n";
		usuari = cuModificaUsuari.consultaUsuari();
		cout << "Nom complet: " << usuari.getNom() << "\n";
		cout << "Sobrenom: " << usuari.getSobrenom() << "\n";
		cout << "Correu electronic: " << usuari.getCorreuE() << "\n";
		cout << "Data naixement (DD/MM/AAAA): " << dataFormatter(usuari.getDataN()) << "\n";
		cout << "Modalitat subscripcio: " << usuari.getSubscripcio() << "\n";
	}
	catch (const exception& e) {
		cout << e.what() << "\n";
	}
}

void CapaDePresentacio::processarVisualitzarCapitol() {
	try {
		cin.ignore();
		system("CLS");
		string input;
		int temporada, capitulo;
		cout << "** Visualitzar Capitol **" << "\n";
		cout << "Nom de la serie: ";
		getline(cin, input);
		CUVisualitzarCapitol visualizaC;
		DTOSerie serie = visualizaC.consultaSerie(input);
		DTOTemporada temporadesT = visualizaC.consultaTemporadaS(input);
		cout << "La serie te " << temporadesT.getTemporada() << " temporades." << "\n";
		cout << "Escull temporada: ";
		if (!(cin >> temporada)) {
			cout << "Selecciona una temporada valida de les que hi ha." << endl;
			cin.clear();
			cin.ignore();
			return;
		}
		vector <DTOCapitol> capitols = visualizaC.consultaCapitol(input, temporada);
		vector<DTOVisualitzacioCapitol> visualitzacions = visualizaC.consultaVisualitzacioC(input, temporada);
		cout << "Llista capitols:" << "\n";
		// Mostrar la lista de capitols
		for (int i = 0; i < capitols.size(); ++i) {
			cout << capitols[i].getNumeroC() << ". " << capitols[i].getTitol() << "; " << dataFormatter(capitols[i].getDataEstrena()) << "; ";
			bool visualitzat = false;
			// Buscar si este capitulo esta en la lista de visualizaciones
			for (auto& visualitzacio : visualitzacions) {
				if (visualitzacio.getNumeroCapitol() == capitols[i].getNumeroC()) {
					cout << "visualitzat el " << dataFormatter(visualitzacio.getDataVisualitzacio()) << "\n";
					visualitzat = true;
					break;
				}
			}
			// Si no se encontra la visualizacion
			if (!visualitzat) {
				cout << "no visualitzat\n";
			}
		}
		cout << "Numero de capitol a visualitzar: ";
		if (!(cin >> capitulo)) {
			cout << "Selecciona un capitol valid de les que hi ha." << endl;
			cin.clear();
			cin.ignore();
			return;
		}
		bool capitolValido = false;
		string dataEstrena;
		for (auto& capitol : capitols) {
			if (capitulo == capitol.getNumeroC()) {
				dataEstrena = capitol.getDataEstrena();
				capitolValido = true;
				break;
			}
		}

		if (!capitolValido) {
			throw invalid_argument("El numero de capitol no existeix.");
		}

		cout << "Vols continuar amb la visualitzacio (S/N): ";
		char conf;
		cin >> conf;

		time_t t = time(nullptr);
		tm* now = localtime(&t);
		int anyActual = now->tm_year + 1900;
		int mesActual = now->tm_mon + 1;
		int diaActual = now->tm_mday;

		// Obtener la fecha de estreno del capitulo seleccionado		
		int anyEstreno, mesEstreno, diaEstreno;
		sscanf(dataEstrena.c_str(), "%d-%d-%d", &anyEstreno, &mesEstreno, &diaEstreno);

		// Comprobar si la fecha de estreno es posterior a la fecha actual
		if (anyEstreno > anyActual || (anyEstreno == anyActual && mesEstreno > mesActual) || (anyEstreno == anyActual && mesEstreno == mesActual && diaEstreno > diaActual)) {
			throw logic_error("El capitol no ha sigut estrenat.");
		}

		visualizaC.visualitzarCapitol(input, temporada, capitulo);
		DTOVisualitzacioCapitol infoVisualitzacio = visualizaC.obteResultat();
		if (conf == 'S' or conf == 's') {
			cout << "Visualitzacio registrada: " << dataFormatter(infoVisualitzacio.getDataVisualitzacio()) << "\n";
		}
	}
	catch (const exception& e) {
		cout << e.what() << "\n";
	}
}

void CapaDePresentacio::processarConsultarUltimesNovetats(bool sessioIniciada) {
	cin.ignore();
	system("CLS");
	string input = "";
	int opcio;
	cout << "** Novetats **" << "\n";
	cout << "Modalitat: ";
	if (!sessioIniciada) {		
		cout << "\n" << " > 1. Completa" << "\n";
		cout << " > 2. Cinefil" << "\n";
		cout << " > 3. Infantil" << "\n";
		cout << "Escull modalitat: ";
		
		if (!(cin >> opcio)) {
			cout << "Selecciona una opcio valida amb les tecles de l' 1 al 3" << endl;
			cin.clear();
			cin.ignore();
			return;
		}
		switch (opcio) {
		case 1:
			input = "Completa";
			break;
		case 2:
			input = "Cinefil";
			break;
		case 3:
			input = "Infantil";
			break;
		default:
			cout << "Modalitat no existeix" << "\n";
			return;
		}
	}
	TxConsultaUltimesNovetats novetats(input);
	novetats.executar();
	vector<DTOCapitol> serie = novetats.obteResultatC();
	vector<DTOPelicula> pelicula = novetats.obteResultatP();
	DTOUsuari usuari = novetats.obteUsuari();
	if (sessioIniciada) cout << usuari.getSubscripcio() << "\n";
	cout << "\n" << "**  Novetats pelicules  **" << "\n";
	cout << "**************************************" << "\n";
	for (size_t i = 0; i < pelicula.size(); ++i) {
		cout << (i + 1) << ".- " << dataFormatter(pelicula[i].getDataEstrena()) << ": " << pelicula[i].getTitol() << "; " << pelicula[i].getQualificacioEdat() << "; " << pelicula[i].getDuracio() << " min.\n";
	}

	if (serie.empty()) {
		cout << "\n" << "La modalitat de subscripcio Cinefil no et dona acces a les series.\n";
	}
	else {
		cout << "\n" << "**  Novetats series  **" << "\n";
		cout << "**************************************" << "\n";
		for (size_t i = 0; i < serie.size(); ++i) {
			cout << (i + 1) << ".- " << dataFormatter(serie[i].getDataEstrena()) << ": " << serie[i].getTitolS() << "; " << serie[i].getQualificacio() << "; Temporada " << serie[i].getNumeroT() << "; Capitol " << serie[i].getNumeroC() << ".\n";
		}
	}
}

void CapaDePresentacio::processarVisualitzarPelicula() {
	try {
		cin.ignore();
		system("CLS");
		string input;
		cout << "** Visualitzar Pelicula **" << "\n";
		cout << "Nom pelicula: ";	
		getline(cin, input);			
		CUVisualitzarPeli visualizaP;
		DTOPelicula pelicula = visualizaP.consultaPelicula(input);					
		cout << "\n" << "Informacio pelicula ..." << "\n";
		cout << "Nom pelicula: " << pelicula.getTitol() << "\n";
		cout << "Descripcio: " << pelicula.getDescripcio() << "\n";
		cout << "Qualificacio edat: " << pelicula.getQualificacioEdat() << "\n";
		cout << "Data estrena: " << dataFormatter(pelicula.getDataEstrena()) << endl;
		cout << "Duracio: " << pelicula.getDuracio() << " min" << endl;
		
		string dataEstrena = pelicula.getDataEstrena();

		cout << "Vols continuar amb la visualitzacio (S/N): ";
		char conf;
		cin >> conf;

		time_t t = time(nullptr);
		tm* now = localtime(&t);
		int anyActual = now->tm_year + 1900;
		int mesActual = now->tm_mon + 1;
		int diaActual = now->tm_mday;

		// Obtener la fecha de estreno de la pelicula seleccionada
		int anyEstreno, mesEstreno, diaEstreno;
		sscanf(dataEstrena.c_str(), "%d-%d-%d", &anyEstreno, &mesEstreno, &diaEstreno);

		// Comprobar si la fecha de estreno es posterior a la fecha actual
		if (anyEstreno > anyActual || (anyEstreno == anyActual && mesEstreno > mesActual) || (anyEstreno == anyActual && mesEstreno == mesActual && diaEstreno > diaActual)) {
			throw logic_error("La pelicula no ha sigut estrenat.");
		}

		visualizaP.visualitzarPeli(input);
		DTOVisualitzacioPelicula infoVisualitzacio = visualizaP.obteResultat();
		
		
		if (conf == 'S' or conf == 's') {
			cout << "Visualitzacio registrada: " << dataFormatter(infoVisualitzacio.getDataVisualitzacio()) << "\n";
			cout << "\n" << "Pelicules relacionades : " << endl;					
			vector<DTOPelicula> pelicules_relacionades = visualizaP.consultaPeliculesRelacionades(input);

			for (int i = 0; i < pelicules_relacionades.size(); i++) {
				cout << "- " << pelicules_relacionades[i].getTitol() << "; "<< pelicules_relacionades[i].getDescripcio() << "; "<< pelicules_relacionades[i].getQualificacioEdat() << "; " << pelicules_relacionades[i].getDuracio() <<" min; "<< dataFormatter(pelicules_relacionades[i].getDataEstrena()) << endl;
			}
		}
	}
	catch (const exception& e) {
		cout << e.what() << "\n";
	}
}

void CapaDePresentacio::processarConsultarProperesEstrenes(bool sessioIniciada) {
	cin.ignore();
	system("CLS");
	string modalitat;
	int opcio;
	cout << "** Properes estrenes **" << "\n";
	cout << "Modalitat: ";
	if (!sessioIniciada) {
		cout << "\n" << " > 1. Completa" << "\n";
		cout << " > 2. Cinefil" << "\n";
		cout << " > 3. Infantil" << "\n";
		cout << "Escull modalitat: ";
		
		if (!(cin >> opcio)) {
			cout << "Selecciona una opcio valida amb les tecles de l' 1 al 3" << endl;
			cin.clear();
			cin.ignore();
			return;
		}
		switch (opcio) {
		case 1:
			modalitat = "Completa";
			break;
		case 2:
			modalitat = "Cinefil";
			break;
		case 3:
			modalitat = "Infantil";
			break;
		default:
			cout << "Modalitat no existeix" << "\n";
			return;
		}
	}

	TxProperesEstrenes properes_estrenas(modalitat);	
	properes_estrenas.executar();
	vector<DTOCapitol> capitols = properes_estrenas.obteResultatC();
	vector<DTOPelicula> pelicules = properes_estrenas.obteResultatP();	
	if (sessioIniciada) {
		DTOUsuari usuari = properes_estrenas.obteUsuari();
		cout << usuari.getSubscripcio() << "\n";
	}

	cout << "\n" << "**  Properes continguts  **" << "\n";
	cout << "**************************************" << "\n";
	// Crear un vector de todos los estrenos (películas y capítulos)
	vector<pair<string, string>> estrenes;

	// Añadir las películas
	for (auto& peli : pelicules) {
		estrenes.push_back(make_pair(peli.getDataEstrena(),
			" [Pelicula]: " + peli.getTitol() + "; " + peli.getQualificacioEdat() + "; "
			+ to_string(peli.getDuracio()) + " min."));
	}

	// Añadir los capítulos
	for (auto& cap : capitols) {
		estrenes.push_back(make_pair(cap.getDataEstrena(),
			" [Serie]: " + cap.getTitolS() + "; " + cap.getQualificacio() + "; "
			+ "Temporada " + to_string(cap.getNumeroT()) + "."));
	}
	
	// Ordenar los estrenos por la fecha de estreno
	sort(estrenes.begin(), estrenes.end(), [](const pair<string, string>& a, const pair<string, string>& b) {
		return a.first < b.first;  // Compara las fechas de estreno
		});

	// Mostrar todos los estrenos ordenados por fecha
	for (size_t i = 0; i < estrenes.size(); i++) {
		cout << i + 1 << ".- " << dataFormatter(estrenes[i].first) << estrenes[i].second << "\n";
	}
}

void CapaDePresentacio::processarConsultarPeliculesMesVistes(bool sessioIniciada) {
	cin.ignore();
	system("CLS");	
	cout << "** Pelicules mes visualitzades **" << "\n\n";
	TxConsultaPeliculesMesVistes peliculesMV(sessioIniciada);
	peliculesMV.executar();
	vector<DTOPelicula> infoPelicules = peliculesMV.obteResultatP();
	vector<DTOVisualitzacioPelicula> infoVisuPelicules = peliculesMV.obteResultatVP();
	for (size_t i = 0; i < infoVisuPelicules.size(); ++i) {
		cout << (i + 1) << ".- " << infoVisuPelicules[i].getTitolPelicula() << "; " << infoPelicules[i].getQualificacioEdat() << "; " << infoPelicules[i].getDuracio() << " min; Visualitzacions: " << infoVisuPelicules[i].getNumeroVisualitzacio();
		if (!sessioIniciada) cout << "\n";
		else {
			if (infoVisuPelicules[i].getDataVisualitzacio() != "") cout << " [VISTA: " << dataFormatter(infoVisuPelicules[i].getDataVisualitzacio()) << "]\n";
			else cout << "\n";
		}
	}
}

void CapaDePresentacio::processarConsultarVisualitzacions() {
	cin.ignore();
	system("CLS");
	cout << "** Consulta visualitzacions ***" << endl;
	cout << endl;

	TxConsultarVisualitzacio visu;
	visu.executar();

	vector<DTOPelicula> pelicules = visu.obtePelicula();
	vector<DTOVisualitzacioPelicula> peliculesvisualitzades = visu.obtePeliculesVisualitzades();

	string data_visualitzada;
	if (pelicules.size() > 0) {
		cout << "** Visualitzacions pelicules **" << endl;
		cout << "*******************************" << endl;
		for (int i = 0; i < pelicules.size(); i++) {
			data_visualitzada = dataFormatter(peliculesvisualitzades[i].getDataVisualitzacio());

			cout << "- " << data_visualitzada << ": " << peliculesvisualitzades[i].getTitolPelicula();
			cout << "; " << pelicules[i].getDescripcio() << "; " << pelicules[i].getQualificacioEdat() << "; nombre de visualizacions: ";
			cout << peliculesvisualitzades[i].getNumeroVisualitzacio() << endl;
		}
	}
	vector<DTOCapitol> capitols = visu.obteCapitols();
	vector<DTOVisualitzacioCapitol> CapitolsVisualitzats = visu.ObteCapitolsVisualitzats();
	if (CapitolsVisualitzats.size() > 0) {
		cout << "\n" << "**  Visualitzacions series  **" << endl;
		cout << "*******************************" << endl;
		for (int i = 0; i < CapitolsVisualitzats.size(); i++) {
			data_visualitzada = dataFormatter(CapitolsVisualitzats[i].getDataVisualitzacio());

			cout << "- " << data_visualitzada << ": " << CapitolsVisualitzats[i].getTitolSerie();
			cout << "; " << capitols[i].getQualificacio() << "; Temporada " << CapitolsVisualitzats[i].getNumeroTemporada() << ", capitulo " << CapitolsVisualitzats[i].getNumeroCapitol();
			cout << "; nombre de visualizacions: " << CapitolsVisualitzats[i].getNumeroVisualitzacio() << endl;
		}
	}
	if (CapitolsVisualitzats.size() == 0 && pelicules.size() == 0) {
		cout << "No as visualitzat cap contingut de moment. \n";
	}
}