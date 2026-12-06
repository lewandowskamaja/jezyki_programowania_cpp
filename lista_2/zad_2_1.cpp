//
// autor: Maja Lewandowska
// Podczas tworzenia kodu i komentarzy dokumentacyjnych wykorzystano model Gemini 4 Hydrogen i GPT-6.
//

#include "zad_2_1.h"
#include <iostream> //obsluga wejscia i wyjscia
#include <cmath>
#include <algorithm>
#include <sstream> //do ostringstream
#include <cassert>
#include <iomanip> //do setprecision()

using namespace std;

/**
 * @brief Usuwa zerowe wspolczynniki z konca wektora.
 *
 */
void Wielomian::normalize() {
    while (wsp_.size() > 1 && abs(wsp_.back()) < 1e-12) {
        wsp_.pop_back(); //usuwa ostatni element
    }
}

/**
 * @brief Tworzy wielomian zerowy.
 */
Wielomian::Wielomian() : wsp_{0.0} {}

/**
 * @brief Tworzy wielomian na podstawie podanych wspolczynnikow.
 *
 * @param wsp Wektor wspolczynnikow wielomianu.
 *
 */
Wielomian::Wielomian(vector<double> wsp) : wsp_(move(wsp)) {
    if (wsp_.empty()) {
        wsp_.push_back(0.0);
    }
    normalize();
}

/**
 * @brief Zwraca stopien wielomianu.
 *
 * @return Indeks najwyzszego niezerowego wspolczynnika.
 */
int Wielomian::degree() const {
    return wsp_.size() - 1;
}

/**
 * @brief Tworzy tekstowa reprezentacje wielomianu.
 *
 * Wspolczynniki wypisywane sa od najwyzszej potegi do wyrazu wolnego.
 *
 * @return Tekstowa postac wielomianu.
 */
string Wielomian::toString() const {
    ostringstream stream; //zamiana liczby na napis
    string result = "W(x) = ";
    bool first = true;

    for (int i = degree(); i >= 0; i--) {
        if (wsp_[i] != 0) {
            if (!first && wsp_[i] > 0) {
                result += " + ";
            }
            else if (wsp_[i] < 0) {
                result += " - ";
            }

            double value = abs(wsp_[i]);

            stream.str("");
            stream.clear();
            stream << setprecision(10) << defaultfloat << value;

            result += stream.str();

            if (i > 0) {
                result += "x";

                if (i > 1) {
                    result += "^" + to_string(i);
                }
            }
            first = false;
        }
    }
    if (first) {
        result += "0";
    }

    return result;
}

/**
 * @brief Oblicza wartosc wielomianu dla argumentu x.
 *
 * Wykorzystuje schemat Hornera.
 *
 * @param x Argument, dla ktorego obliczana jest wartosc wielomianu.
 * @return Wartosc wielomianu W(x).
 */
double Wielomian::operator()(double x) const {
    double result = 0;
    for (auto it = wsp_.rbegin(); it != wsp_.rend(); ++it) {
        result = result * x + (*it);
    }
    return result;
}

/**
 * @brief Dodaje drugi wielomian do aktualnego.
 *
 * @param other Wielomian dodawany do aktualnego obiektu.
 * @return Referencja do aktualnego obiektu po wykonaniu dodawania.
 */
Wielomian& Wielomian::operator+=(const Wielomian& other) {
    if (other.wsp_.size() > wsp_.size()) {
        wsp_.resize(other.wsp_.size(), 0.0);
    }

    for (size_t i = 0; i < other.wsp_.size(); ++i) {
        wsp_[i] += other.wsp_[i];
    }

    normalize();
    return *this;
}

/**
 * @brief Zwraca sume dwoch wielomianow bez zmiany argumentow.
 *
 * @param other Drugi skladnik sumy.
 * @return Nowy wielomian bedacy suma.
 */
Wielomian Wielomian::operator+(const Wielomian& other) const {
    Wielomian result(*this);
    result += other;
    return result;
}

/**
 * @brief Odejmuje drugi wielomian od aktualnego.
 *
 * @param other Wielomian odejmowany.
 * @return Referencja do aktualnego obiektu po odejmowaniu.
 */
Wielomian& Wielomian::operator-=(const Wielomian& other) {
    if (other.wsp_.size() > wsp_.size()) {
        wsp_.resize(other.wsp_.size(), 0.0);
    }

    for (size_t i = 0; i < other.wsp_.size(); ++i) {
        wsp_[i] -= other.wsp_[i];
    }

    normalize();
    return *this;
}

/**
 * @brief Zwraca roznice dwoch wielomianow bez zmiany argumentow.
 *
 * @param other Wielomian odejmowany.
 * @return Nowy wielomian bedacy roznica.
 */
Wielomian Wielomian::operator-(const Wielomian& other) const {
    Wielomian result(*this);
    result -= other;
    return result;
}

/**
 * @brief Mnozy aktualny wielomian przez drugi wielomian.
 *
 * @param other Drugi czynnik mnozenia.
 * @return Referencja do aktualnego obiektu po mnozeniu.
 */
Wielomian& Wielomian::operator*=(const Wielomian& other) {
    vector<double> product(wsp_.size() + other.wsp_.size() - 1, 0.0);

    for (size_t i = 0; i < wsp_.size(); ++i) {
        for (size_t j = 0; j < other.wsp_.size(); ++j) {
            product[i + j] += wsp_[i] * other.wsp_[j];
        }
    }

    wsp_ = move(product);
    normalize();
    return *this;
}

/**
 * @brief Zwraca iloczyn dwoch wielomianow bez zmiany argumentow.
 *
 * @param other Drugi czynnik mnozenia.
 * @return Nowy wielomian bedacy iloczynem.
 */
Wielomian Wielomian::operator*(const Wielomian& other) const {
    Wielomian result(*this);
    result *= other;
    return result;
}

void testy() {
    // prawidlowy wielomian
    Wielomian w_2({1, 2, 3, 4});
    assert(w_2.degree() == 3);
    assert(w_2(2) == 49);

    // pusty
    Wielomian w_3(vector<double>{});
    assert(w_3.degree() == 0);

    // usuwanie zer
    Wielomian w_4({1, 2, 3, 4, 0, 0});
    assert(w_4.degree() == 3);

    // dodawanie, dodawanie i mnozenie
    Wielomian w_6({1, 2});
    Wielomian w_7({3, 4, 5});
    Wielomian w_8 = w_6 + w_7;
    assert(w_8(2) == 36);
    Wielomian w_9 = w_7 - w_6;
    assert(w_9(2) == 26);
    Wielomian w_10 = w_6 * w_7;
    assert(w_10(2) == 155);

    // operatory zlozone
    Wielomian w_11({1, 2});
    w_11 += Wielomian({3, 4, 5});
    assert(w_11(2) == 36);
    w_11 -= Wielomian({3, 4, 5});
    assert(w_11(2) == 5);
    w_11 *= Wielomian({3, 4, 5});
    assert(w_11(2) == 155);

    cout << "TESTY ZAKONCZONE POWODZENIEM!" << endl << endl;
}



int main() {
    testy();

    Wielomian w_1({1, 2, 3, 4});
    Wielomian w_2({5, 6});

    cout << "Pierwszy wielomian: " << w_1.toString() << endl;
    cout << "Drugi wielomian: " << w_2.toString() << endl;
    cout << "Stopien pierwszego wielomianu: " << w_1.degree() << endl;
    cout << "W1(2) = " << w_1(2) << endl;

    Wielomian suma = w_1 + w_2;
    Wielomian roznica = w_1 - w_2;
    Wielomian iloczyn = w_1 * w_2;
    cout << "Wynik dodawania: " << suma.toString() << endl;
    cout << "Wynik odejmowania: " << roznica.toString() << endl;
    cout << "Wynik mnozenia: " << iloczyn.toString() << endl;

    w_1 += w_2;
    cout << "Wynik += : " << w_1.toString() << endl;
    w_1 -= w_2;
    cout << "Wynik -= : " << w_1.toString() << endl;
    w_1 *= w_2;
    cout << "Wynik *= : " << w_1.toString() << endl;

    return 0;
}

