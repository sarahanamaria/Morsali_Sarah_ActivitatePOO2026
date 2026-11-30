#include <iostream>
using namespace std;

class Comanda {
private:
    static int numarComenzi;
    const int idComanda;
    int nrProduse;
    float* preturiProduse;

public:
    // Constructor fara parametri
    Comanda() : idComanda(++numarComenzi) {
        this->nrProduse = 0;
        this->preturiProduse = nullptr;
    }

    // Constructor cu parametri
    Comanda(int nrProduse, const float* preturiProduse)
        : idComanda(++numarComenzi) {

        if (nrProduse > 0 && preturiProduse != nullptr) {
            this->nrProduse = nrProduse;
            this->preturiProduse = new float[nrProduse];

            // Copiem preturile si inlocuim valorile negative cu 0
            for (int i = 0; i < nrProduse; i++) {
                if (preturiProduse[i] >= 0) {
                    this->preturiProduse[i] = preturiProduse[i];
                }
                else {
                    this->preturiProduse[i] = 0;
                }
            }
        }
        else {
            this->nrProduse = 0;
            this->preturiProduse = nullptr;
        }
    }

    // Destructor
    ~Comanda() {
        delete[] this->preturiProduse;
    }

    // Constructor de copiere: obiect nou, ID nou
    Comanda(const Comanda& c) : idComanda(++numarComenzi) {
        this->nrProduse = c.nrProduse;

        if (c.nrProduse > 0) {
            this->preturiProduse = new float[c.nrProduse];

            // Copiem fiecare element in memorie separata
            for (int i = 0; i < c.nrProduse; i++) {
                this->preturiProduse[i] = c.preturiProduse[i];
            }
        }
        else {
            this->preturiProduse = nullptr;
        }
    }

    // Operator =: obiect existent, ID neschimbat
    Comanda& operator=(const Comanda& c) {
        if (this != &c) {
            float* copie = nullptr;

            // Facem copia inainte sa stergem tabloul vechi
            if (c.nrProduse > 0) {
                copie = new float[c.nrProduse];

                for (int i = 0; i < c.nrProduse; i++) {
                    copie[i] = c.preturiProduse[i];
                }
            }

            delete[] this->preturiProduse;

            this->preturiProduse = copie;
            this->nrProduse = c.nrProduse;
        }

        return *this;
    }

    // Operator de afisare
    friend ostream& operator<<(ostream& out, const Comanda& c) {
        out << "ID: " << c.idComanda
            << " | Nr produse: " << c.nrProduse
            << " | Preturi: ";

        if (c.nrProduse == 0) {
            out << "comanda goala";
        }
        else {
            for (int i = 0; i < c.nrProduse; i++) {
                out << c.preturiProduse[i] << " ";
            }
        }

        return out;
    }
};

// Initializam contorul static
int Comanda::numarComenzi = 0;

int main() {
    // Constructor fara parametri
    Comanda c1;
    cout << "Implicit: " << c1 << endl;

    // Constructor cu parametri: -20 devine 0
    float preturi[] = { 12, 5.5f, -20 };
    Comanda c2(3, preturi);
    cout << "Cu parametri: " << c2 << endl;

    // Constructor de copiere
    Comanda c3(c2);
    cout << "Copie: " << c3 << endl;

    // Operator =
    c1 = c2;
    cout << "Atribuire: " << c1 << endl;

    // Autoatribuire
    c1 = c1;
    cout << "Autoatribuire: " << c1 << endl;

    // Copierea unei comenzi goale
    Comanda goala;
    Comanda c4(goala);
    cout << "Copie goala: " << c4 << endl;

    // Atribuirea unei comenzi goale
    c2 = goala;
    cout << "Sursa golita: " << c2 << endl;

    // Copiile pastreaza preturile initiale
    cout << "Copie independenta: " << c3 << endl;
    cout << "Atribuire independenta: " << c1 << endl;

    // Destructorii se apeleaza automat la final
    return 0;
}