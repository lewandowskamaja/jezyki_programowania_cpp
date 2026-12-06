//
// autor: Maja Lewandowska
// Podczas tworzenia kodu i komentarzy dokumentacyjnych wykorzystano model Gemini 4 Hydrogen i GPT-6.
//


#pragma once //zapobiega ponownej definicji klasy

#include <vector>
#include <string>

using namespace std;

/**
 * @brief Klasa reprezentujaca wielomian dowolnego stopnia.
 */
class Wielomian {
//ochrona przed zewnetrzna modyfikacja
private:
    /** Wektor przechowujacy wspolczynniki wielomianu. */
    vector<double> wsp_;

    /**
     * @brief Normalizuje reprezentacje wielomianu.
     *
     * Usuwa zerowe wspolczynniki z konca wektora, pozostawiajac co najmniej jeden wspolczynnik.
     */
    void normalize();

public:
    /**
     * @brief Konstruktor domyslny.
     *
     * Tworzy wielomian zerowy W(x) = 0.
     */
    Wielomian();

    /**
     * @brief Konstruktor przyjmujacy wektor wspolczynnikow.
     *
     * @param wsp Wektor wspolczynnikow wielomianu, zapisanych od wyrazu wolnego do najwyzszej potegi.
     *
     * Jesli wektor jest pusty, tworzony jest wielomian zerowy.
     * Konstruktor normalizuje otrzymany wielomian.
     */
    explicit Wielomian(vector<double> wsp);

    /**
     * @brief Zwraca stopien wielomianu.
     *
     * @return Stopien wielomianu.
     */
    int degree() const;

    /**
     * @brief Zwraca tekstowa reprezentacje wielomianu.
     *
     * @return Wielomian w postaci tekstowej.
     */
    string toString() const;

    /**
     * @brief Oblicza wartosc wielomianu dla podanego argumentu.
     *
     * @param x Argument wielomianu.
     * @return Wartosc wielomianu dla podanego x.
     */
    double operator()(double x) const;

    /**
     * @brief Dodaje dwa wielomiany.
     *
     * @param other Wielomian, ktory zostanie dodany.
     * @return Nowy wielomian bedacy suma obu wielomianow.
     */
    Wielomian operator+(const Wielomian& other) const;

    /**
     * @brief Odejmuje jeden wielomian od drugiego.
     *
     * @param other Wielomian, ktory zostanie odjety.
     * @return Nowy wielomian bedacy roznica wielomianow.
     */
    Wielomian operator-(const Wielomian& other) const;

    /**
     * @brief Mnozy dwa wielomiany.
     *
     * @param other Wielomian, przez ktory zostanie wykonane mnozenie.
     * @return Nowy wielomian bedacy iloczynem obu wielomianow.
     */
    Wielomian operator*(const Wielomian& other) const;

    /**
     * @brief Dodaje wielomian do aktualnego obiektu.
     *
     * @param other Wielomian, ktory zostanie dodany.
     * @return Referencja do aktualnego obiektu.
     */
    Wielomian& operator+=(const Wielomian& other);

    /**
     * @brief Odejmuje wielomian od aktualnego obiektu.
     *
     * @param other Wielomian, ktory zostanie odjety.
     * @return Referencja do aktualnego obiektu.
     */
    Wielomian& operator-=(const Wielomian& other);

    /**
     * @brief Mnozy aktualny wielomian przez inny wielomian.
     *
     * @param other Wielomian, przez ktory zostanie wykonane mnozenie.
     * @return Referencja do aktualnego obiektu.
     */
    Wielomian& operator*=(const Wielomian& other);
};
