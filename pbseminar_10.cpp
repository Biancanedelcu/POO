#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;

class Cafenea {
private:
	string nume = "Necunoscut";
	char* adresa = nullptr;
	int nrMese = 0;
	bool areTerasa = false;

public:
	Cafenea() {}

	Cafenea(string nume, const char* adresa, int nrMese, bool areTerasa) {
		this->nume = nume;
		this->nrMese = nrMese;
		this->areTerasa = areTerasa;

		if (adresa != nullptr) {
			this->adresa = new char[strlen(adresa) + 1];
			strcpy_s(this->adresa, strlen(adresa) + 1, adresa);
		}
	}

	~Cafenea() {
		if (this->adresa != nullptr) {
			delete[] this->adresa;
			this->adresa = nullptr;
		}
	}

	Cafenea(const Cafenea& copie) {
		this->nume = copie.nume;
		this->nrMese = copie.nrMese;
		this->areTerasa = copie.areTerasa;

		if (copie.adresa != nullptr) {
			this->adresa = new char[strlen(copie.adresa) + 1];
			memcpy(this->adresa, copie.adresa, strlen(copie.adresa) + 1);
		}
		else {
			this->adresa = nullptr;
		}
	}

	friend void operator<<(ostream& out, Cafenea c) {
		out << endl << "Nume cafenea: " << c.nume;
		out << endl << "Nr mese: " << c.nrMese;
		out << endl << (c.areTerasa ? "Are terasa" : "Nu are terasa");
		out << endl << (c.adresa != nullptr ? "Adresa: " + string(c.adresa) : "Adresa default");
	}

	friend void operator<<(fstream& outFile, Cafenea c) {
		outFile << c.nrMese << endl;
		outFile << c.nume << endl;
		outFile << c.areTerasa << endl;
		outFile << (c.adresa != nullptr ? c.adresa : "FaraAdresa") << endl;
	}

	friend void operator>>(ifstream& inFile, Cafenea& c) {
		inFile >> c.nrMese;
		inFile >> c.nume;
		inFile >> c.areTerasa;

		if (c.adresa != nullptr) {
			delete[] c.adresa;
			c.adresa = nullptr;
		}

		char buffer[50];
		inFile >> buffer;

		c.adresa = new char[strlen(buffer) + 1];
		strcpy_s(c.adresa, strlen(buffer) + 1, buffer);
	}
};

void main() {
	Cafenea c1("Starbucks", "CaleaVictoriei", 24, true);

	fstream fileStream("Cafenea.txt", ios::out);
	fileStream << c1;
	fileStream.close();

	Cafenea cCopie;
	cout << cCopie;

	ifstream inputFileStream("Cafenea.txt", ios::in);
	inputFileStream >> cCopie;
	inputFileStream.close();

	cout << cCopie;
}