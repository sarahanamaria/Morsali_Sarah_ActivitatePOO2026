#include <iostream>
#include <string>
using namespace std;

class Corabie {
private:
    static int nrCorabii;
    int capacitate;
    int nrPersoaneImbarcate;
    int* varstePasageri;
    string nume;

public:
    Corabie() {
        nrCorabii++;

        this->capacitate = 0;
        this->nrPersoaneImbarcate = 0;
        this->varstePasageri = NULL;
        this->nume = "Necunoscuta";
    }

    Corabie(int capacitate, int nrPersoaneImbarcate,
        int* varstePasageri, string nume) {

        nrCorabii++;

        if (capacitate >= 0) {
            this->capacitate = capacitate;
        }
        else {
            this->capacitate = 0;
        }

        if (nrPersoaneImbarcate >= 0) {
            this->nrPersoaneImbarcate = nrPersoaneImbarcate;
        }
        else {
            this->nrPersoaneImbarcate = 0;
        }

        if (this->nrPersoaneImbarcate > this->capacitate) {
            this->nrPersoaneImbarcate = this->capacitate;
        }

        if (varstePasageri != NULL && this->nrPersoaneImbarcate > 0) {
            this->varstePasageri = new int[this->nrPersoaneImbarcate];

            for (int i = 0; i < this->nrPersoaneImbarcate; i++) {
                if (varstePasageri[i] >= 0) {
                    this->varstePasageri[i] = varstePasageri[i];
                }
                else {
                    this->varstePasageri[i] = 0;
                }
            }
        }
        else {
            this->varstePasageri = NULL;
            this->nrPersoaneImbarcate = 0;
        }

        if (nume != "") {
            this->nume = nume;
        }
        else {
            this->nume = "Necunoscuta";
        }
    }

    ~Corabie() {
        if (this->varstePasageri != NULL) {
            delete[] this->varstePasageri;
        }
    }

    Corabie(const Corabie& c) {
        nrCorabii++;

        this->capacitate = c.capacitate;
        this->nrPersoaneImbarcate = c.nrPersoaneImbarcate;
        this->nume = c.nume;

        if (c.varstePasageri != NULL && c.nrPersoaneImbarcate > 0) {
            this->varstePasageri = new int[this->nrPersoaneImbarcate];

            for (int i = 0; i < this->nrPersoaneImbarcate; i++) {
                this->varstePasageri[i] = c.varstePasageri[i];
            }
        }
        else {
            this->varstePasageri = NULL;
            this->nrPersoaneImbarcate = 0;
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
            this->nume = "Necunoscuta";
        }
    }

    int getCapacitate() {
        return this->capacitate;
    }

    void setCapacitate(int capacitate) {
        if (capacitate >= 0 &&
            capacitate >= this->nrPersoaneImbarcate) {

            this->capacitate = capacitate;
        }

    }

    Corabie& operator=(const Corabie& c) {
        if (this != &c) {

            delete[] this->varstePasageri;

            this->capacitate = c.capacitate;
            this->nrPersoaneImbarcate = c.nrPersoaneImbarcate;
            this->nume = c.nume;

            if (c.varstePasageri != NULL &&
                c.nrPersoaneImbarcate > 0) {

                this->varstePasageri = new int[this->nrPersoaneImbarcate];

                for (int i = 0; i < this->nrPersoaneImbarcate; i++) {
                    this->varstePasageri[i] = c.varstePasageri[i];
                }
            }
            else {
                this->varstePasageri = NULL;
                this->nrPersoaneImbarcate = 0;
            }

        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const Corabie& c) {
        out << c.nume << " - "
            << c.capacitate << " - "
            << c.nrPersoaneImbarcate;

        for (int i = 0; i < c.nrPersoaneImbarcate; i++) {
            out << " - " << c.varstePasageri[i];
        }

        return out;
    }
};

int Corabie::nrCorabii = 0;

int main() {
    Corabie c1;
    cout << "Constructor fara parametri:" << endl;
    cout << c1 << endl;

    int varste[] = { 20, 35, 40 };
    Corabie c2(10, 3, varste, "Speranta");

    cout << "Constructor cu parametri:" << endl;
    cout << c2 << endl;

    Corabie c3(c2);

    cout << "Constructor de copiere:" << endl;
    cout << c3 << endl;

    c3.setNume("Victoria");
    c3.setCapacitate(20);

    cout << "Numele copiei: " << c3.getNume() << endl;
    cout << "Capacitatea copiei: " << c3.getCapacitate() << endl;

    cout << "Original: " << c2 << endl;
    cout << "Copie modificata: " << c3 << endl;

    c1 = c2;
    cout << "Dupa atribuire: " << c1 << endl;

    c1 = c1;
    cout << "Dupa autoatribuire: " << c1 << endl;

    Corabie c4(-10, 3, varste, "");
    cout << "Date invalide: " << c4 << endl;

    int alteVarste[] = { 25, -5, 30 };
    Corabie c5(2, 3, alteVarste, "Steaua");
    cout << "Capacitate limitata: " << c5 << endl;

    Corabie c6(10, 3, NULL, "Aurora");
    cout << "Fara vector: " << c6 << endl;

    c3.setNume("");
    c3.setCapacitate(1);
    cout << "Dupa settere: " << c3 << endl;

    return 0;
}