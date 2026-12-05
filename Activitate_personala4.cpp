#include <iostream>
#include <string>
using namespace std;

class Hotel {
private:
    static int nrHoteluri;
    const int idHotel;
    string nume;
    string oras;
    int nrCamere;
    double* tarife;

public:
    Hotel() : idHotel(++nrHoteluri) {
        this->nume = "Necunoscut";
        this->oras = "Necunoscut";
        this->nrCamere = 0;
        this->tarife = NULL;
    }

    Hotel(string nume, string oras, int nrCamere, double* tarife) : idHotel(++nrHoteluri) {

        if (nume != "") {
            this->nume = nume;
        }
        else {
            this->nume = "Necunoscut";
        }

        if (oras != "") {
            this->oras = oras;
        }
        else {
            this->oras = "Necunoscut";
        }

        if (nrCamere > 0) {
            this->nrCamere = nrCamere;
        }
        else {
            this->nrCamere = 0;
        }

        if (tarife != NULL && this->nrCamere > 0) {
            this->tarife = new double[this->nrCamere];

            for (int i = 0; i < this->nrCamere; i++) {
                if (tarife[i] >= 0) {
                    this->tarife[i] = tarife[i];
                }
                else {
                    this->tarife[i] = 0;
                }
            }
        }
        else {
            this->tarife = NULL;
            this->nrCamere = 0;
        }
    }

    ~Hotel() {
        delete[] this->tarife;
    }

    Hotel(const Hotel& h) : idHotel(++nrHoteluri) {
        this->nume = h.nume;
        this->oras = h.oras;
        this->nrCamere = h.nrCamere;
        this->tarife = NULL;

        if (h.nrCamere > 0) {
            this->tarife = new double[this->nrCamere];

            for (int i = 0; i < this->nrCamere; i++) {
                this->tarife[i] = h.tarife[i];
            }
        }
    }

    string getNume() {
        return this->nume;
    }

    void setNume(string nume) {
        if (nume != "") {
            this->nume = nume;
        }
        else {
            this->nume = "Necunoscut";
        }
    }

    string getOras() {
        return this->oras;
    }

    void setOras(string oras) {
        if (oras != "") {
            this->oras = oras;
        }
        else {
            this->oras = "Necunoscut";
        }
    }

    Hotel& operator=(const Hotel& h) {
        if (this != &h) {
            delete[] this->tarife;

            this->nume = h.nume;
            this->oras = h.oras;
            this->nrCamere = h.nrCamere;
            this->tarife = NULL;

            if (h.nrCamere > 0) {
                this->tarife = new double[this->nrCamere];

                for (int i = 0; i < this->nrCamere; i++) {
                    this->tarife[i] = h.tarife[i];
                }
            }
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const Hotel& h) {
        out << h.idHotel << " - "
            << h.nume << " - "
            << h.oras << " - "
            << h.nrCamere;

        for (int i = 0; i < h.nrCamere; i++) {
            out << " - " << h.tarife[i];
        }

        return out;
    }
};

int Hotel::nrHoteluri = 0;

int main() {
    Hotel h1;

    double tarife[] = { 250.50, 300, 450.75 };
    Hotel h2("Central", "Bucuresti", 3, tarife);

    Hotel h3(h2);

    cout << h1 << endl;
    cout << h2 << endl;
    cout << h3 << endl;

    h3.setNume("Royal");
    h3.setOras("Brasov");

    cout << h3.getNume() << endl;
    cout << h3.getOras() << endl;

    cout << h2 << endl;
    cout << h3 << endl;

    h1 = h2;
    cout << h1 << endl;

    h1 = h1;
    cout << h1 << endl;

    Hotel h4("", "", -2, NULL);
    cout << h4 << endl;

    double tarifeInvalide[] = { 200, -50 };
    Hotel h5("Victoria", "Sibiu", 2, tarifeInvalide);
    cout << h5 << endl;

    h3.setNume("");
    h3.setOras("");
    cout << h3 << endl;

    return 0;
}