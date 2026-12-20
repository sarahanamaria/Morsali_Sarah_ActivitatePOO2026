#include <iostream>
#include <string>
using namespace std;

class Grupa {
private:
    static int nrGrupe;
    string denumire;
    int sala;
    int nrStudenti;
    int* varste;

public:
    Grupa() {
        nrGrupe++;
        this->denumire = "Necunoscuta";
        this->sala = 0;
        this->nrStudenti = 0;
        this->varste = NULL;
    }

    Grupa(string denumire, int sala, int nrStudenti, int* varste) {
        nrGrupe++;

        if (denumire != "") {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscuta";
        }

        if (sala >= 0) {
            this->sala = sala;
        }
        else {
            this->sala = 0;
        }

        if (nrStudenti > 0 && varste != NULL) {
            this->nrStudenti = nrStudenti;
            this->varste = new int[this->nrStudenti];

            for (int i = 0; i < this->nrStudenti; i++) {
                if (varste[i] >= 0) {
                    this->varste[i] = varste[i];
                }
                else {
                    this->varste[i] = 0;
                }
            }
        }
        else {
            this->nrStudenti = 0;
            this->varste = NULL;
        }
    }

    ~Grupa() {
        delete[] this->varste;
    }

    Grupa(const Grupa& g) {
        nrGrupe++;
        this->denumire = g.denumire;
        this->sala = g.sala;
        this->nrStudenti = g.nrStudenti;
        this->varste = NULL;

        if (this->nrStudenti > 0) {
            this->varste = new int[this->nrStudenti];

            for (int i = 0; i < this->nrStudenti; i++) {
                this->varste[i] = g.varste[i];
            }
        }
    }

    string getDenumire() {
        return this->denumire;
    }

    void setDenumire(string denumire) {
        if (denumire != "") {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscuta";
        }
    }

    int getSala() {
        return this->sala;
    }

    void setSala(int sala) {
        if (sala >= 0) {
            this->sala = sala;
        }
        else {
            this->sala = 0;
        }
    }

    Grupa& operator=(const Grupa& g) {
        if (this != &g) {
            delete[] this->varste;

            this->denumire = g.denumire;
            this->sala = g.sala;
            this->nrStudenti = g.nrStudenti;
            this->varste = NULL;

            if (this->nrStudenti > 0) {
                this->varste = new int[this->nrStudenti];

                for (int i = 0; i < this->nrStudenti; i++) {
                    this->varste[i] = g.varste[i];
                }
            }
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const Grupa& g) {
        out << g.denumire << " - "
            << g.sala << " - "
            << g.nrStudenti;

        for (int i = 0; i < g.nrStudenti; i++) {
            out << " - " << g.varste[i];
        }

        return out;
    }
};

int Grupa::nrGrupe = 0;

int main() {
    Grupa g1;

    int varste[] = { 20, 21, 22 };
    Grupa g2("Grupa 101", 15, 3, varste);

    Grupa g3(g2);

    cout << g1 << endl;
    cout << g2 << endl;
    cout << g3 << endl;

    g3.setDenumire("Grupa 102");
    g3.setSala(25);

    cout << g3.getDenumire() << endl;
    cout << g3.getSala() << endl;

    cout << g2 << endl;
    cout << g3 << endl;

    g1 = g2;
    cout << g1 << endl;

    g1 = g1;
    cout << g1 << endl;

    int varsteInvalide[] = { 20, -5 };
    Grupa g4("", -1, 2, varsteInvalide);
    cout << g4 << endl;

    Grupa g5("Grupa 103", 10, 3, NULL);
    cout << g5 << endl;

    g3.setDenumire("");
    g3.setSala(-10);
    cout << g3 << endl;

    return 0;
}