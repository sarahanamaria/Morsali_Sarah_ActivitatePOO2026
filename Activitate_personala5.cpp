#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string nume;
    int nrNote;
    float* note;

public:
    Student() {
        this->nume = "Necunoscut";
        this->nrNote = 0;
        this->note = nullptr;
    }

    Student(string nume, int nrNote, const float* note) {
        this->nume = nume;
        this->nrNote = 0;
        this->note = nullptr;

        if (nrNote > 0 && note != nullptr) {
            this->note = new float[nrNote];
            this->nrNote = nrNote;
            for (int i = 0; i < nrNote; i++) {
                this->note[i] = note[i];
            }
        }
    }

    Student(const Student& s) {
        this->nume = s.nume;
        this->nrNote = s.nrNote;
        this->note = nullptr;

        if (this->nrNote > 0) {
            this->note = new float[this->nrNote];
            for (int i = 0; i < this->nrNote; i++) {
                this->note[i] = s.note[i];
            }
        }
    }

    Student& operator=(const Student& s) {
        if (this != &s) {
            float* noteNoi = nullptr;
            if (s.nrNote > 0) {
                noteNoi = new float[s.nrNote];
                for (int i = 0; i < s.nrNote; i++) {
                    noteNoi[i] = s.note[i];
                }
            }

            this->nume = s.nume;
            delete[] this->note;
            this->note = noteNoi;
            this->nrNote = s.nrNote;
        }
        return *this;
    }

    string getNume() const {
        return this->nume;
    }

    void setNume(string nume) {
        if (!nume.empty()) {
            this->nume = nume;
        }
    }

    float calculeazaMedie() const {
        if (this->nrNote == 0) {
            return 0;
        }

        float suma = 0;
        for (int i = 0; i < this->nrNote; i++) {
            suma += this->note[i];
        }
        return suma / this->nrNote;
    }

    Student& operator+=(float nota) {
        if (nota >= 1 && nota <= 10) {
            float* noteNoi = new float[this->nrNote + 1];
            for (int i = 0; i < this->nrNote; i++) {
                noteNoi[i] = this->note[i];
            }
            noteNoi[this->nrNote] = nota;

            delete[] this->note;
            this->note = noteNoi;
            this->nrNote++;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& out, const Student& s) {
        out << "Nume: " << s.nume << '\n';
        out << "Numar note: " << s.nrNote << '\n';
        out << "Note: ";
        for (int i = 0; i < s.nrNote; i++) {
            out << s.note[i] << ' ';
        }
        out << "\nMedie: " << s.calculeazaMedie() << '\n';
        return out;
    }

    ~Student() {
        delete[] this->note;
    }
};

int main() {
    Student s1;
    cout << "Student implicit:\n" << s1 << '\n';

    float note[] = { 8, 9, 10 };
    Student s2("Ana", 3, note);
    cout << "Student cu parametri:\n" << s2 << '\n';

    Student s3 = s2;
    s3.setNume("Maria");
    s3 += 7;
    cout << "Copia modificata:\n" << s3 << '\n';
    cout << "Studentul original:\n" << s2 << '\n';

    s1 = s2;
    cout << "Dupa atribuire:\n" << s1;

    return 0;
}
