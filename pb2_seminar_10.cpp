#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

class ClinicaMedicala {
private:
	string denumire = "Nedefinita";
	char* specializare = nullptr;
	int nrCabinete = 0;
	bool areLaborator = true;

public:
	ClinicaMedicala() {}

	ClinicaMedicala(string denumire, const char* specializare, int nrCabinete, bool areLaborator) {
		this->denumire = denumire;
		this->nrCabinete = nrCabinete;
		this->areLaborator = areLaborator;

		if (specializare != nullptr) {
			this->specializare = new char[strlen(specializare) + 1];
			strcpy_s(this->specializare, strlen(specializare) + 1, specializare);
		}
	}

	~ClinicaMedicala() {
		if (this->specializare != nullptr) {
			delete[] this->specializare;
			this->specializare = nullptr;
		}
	}

	ClinicaMedicala(const ClinicaMedicala& copie) {
		this->denumire = copie.denumire;
		this->nrCabinete = copie.nrCabinete;
		this->areLaborator = copie.areLaborator;

		if (copie.specializare != nullptr) {
			this->specializare = new char[strlen(copie.specializare) + 1];
			memcpy(this->specializare, copie.specializare, strlen(copie.specializare) + 1);
		}
		else {
			this->specializare = nullptr;
		}
	}

	friend void operator<<(ostream& out, ClinicaMedicala cm) {
		out << endl << "Denumire clinica: " << cm.denumire;
		out << endl << "Nr cabinete: " << cm.nrCabinete;
		out << endl << (cm.areLaborator ? "Are laborator propriu" : "Nu are laborator propriu");
		out << endl << (cm.specializare != nullptr ? "Specializare: " + string(cm.specializare) : "Specializare default");
	}

	friend void operator<<(fstream& outFile, ClinicaMedicala cm) {
		outFile << cm.nrCabinete << endl;
		outFile << cm.denumire << endl;
		outFile << cm.areLaborator << endl;
		outFile << (cm.specializare != nullptr ? cm.specializare : "General") << endl;
	}

	friend void operator>>(ifstream& inFile, ClinicaMedicala& cm) {
		inFile >> cm.nrCabinete;
		inFile >> cm.denumire;
		inFile >> cm.areLaborator;

		if (cm.specializare != nullptr) {
			delete[] cm.specializare;
			cm.specializare = nullptr;
		}

		char buffer[50];
		inFile >> buffer;

		cm.specializare = new char[strlen(buffer) + 1];
		strcpy_s(cm.specializare, strlen(buffer) + 1, buffer);
	}
};

void main() {
	ClinicaMedicala med("MedLife", "Cardiologie", 18, true);

	fstream fileStream("Clinica.txt", ios::out);
	fileStream << med;
	fileStream.close();

	ClinicaMedicala medCopie;
	cout << medCopie;

	ifstream inputFileStream("Clinica.txt", ios::in);
	inputFileStream >> medCopie;
	inputFileStream.close();

	cout << medCopie;
}