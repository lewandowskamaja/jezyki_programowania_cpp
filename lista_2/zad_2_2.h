//
// autor: Maja Lewandowska
// Podczas tworzenia kodu i komentarzy dokumentacyjnych wykorzystano model Gemini 4 Hydrogen i GPT-6.
//

#pragma once //zapobiega ponownej definicji klasy

#include <string>

using namespace std;

/**
 * @brief Deklaracja wstepna klasy RNASequence.
 * Pozwala uzywac nazwy klasy przed jej pelna definicja.
 */
class RNASequence;

/**
 * @brief Deklaracja wstepna klasy ProteinSequence.
 * Pozwala uzywac nazwy klasy przed jej pelna definicja.
 */
class ProteinSequence;

/**
 * @brief Klasa bazowa reprezentujaca ogolna sekwencje biologiczna.
 *
 * Przechowuje wspolne wlasciwosci i metody wykorzystywane
 * przez klasy DNASequence, RNASequence i ProteinSequence.
 */
class Sequence {
protected:
    string identifier;       ///< Identyfikator sekwencji.
    string data;             ///< Dane zawierajace sekwencje zasad lub aminokwasow.
    const string VALID_CHARS; ///< Zbior dozwolonych znakow w sekwencji.

public:

    /**
     * @brief Konstruktor klasy Sequence.
     *
     * @param id Identyfikator sekwencji.
     * @param sequence Sekwencja zasad lub aminokwasow.
     * @param validChars Zbior dozwolonych znakow.
     */
    Sequence(string id, string sequence, string validChars);

    /**
     * @brief Zwraca dlugosc sekwencji.
     *
     * @return Dlugosc sekwencji.
     */
    int length() const;

    /**
     * @brief Zwraca tekstowa reprezentacje sekwencji w formacie FASTA.
     *
     * @return Tekst zawierajacy identyfikator i sekwencje.
     */
    string toString() const;

    /**
     * @brief Zmienia znak na podanej pozycji sekwencji.
     *
     * @param position Pozycja znaku do zmiany.
     * @param value Nowy znak.
     */
    void mutate(int position, char value);

    /**
     * @brief Wyszukuje podany motyw w sekwencji.
     *
     * @param motif Motyw, ktorego szukamy.
     * @return Pozycja znalezionego motywu lub string::npos,
     *         jesli motyw nie zostal znaleziony.
     */
    int findMotif(const string& motif) const;
};

/**
 * @brief Klasa reprezentujaca sekwencje DNA.
 *
 * Dziedziczy wspolne wlasciwosci i metody z klasy Sequence.
 * Dodatkowo udostepnia metody komplementacji i transkrypcji.
 */
class DNASequence : public Sequence {
public:

    /**
     * @brief Konstruktor klasy DNASequence.
     *
     * @param id Identyfikator sekwencji DNA.
     * @param sequence Sekwencja DNA.
     */
    DNASequence(string id, string sequence);

    /**
     * @brief Tworzy nic komplementarna do sekwencji DNA.
     *
     * @return Nowy obiekt DNASequence zawierajacy nic komplementarna.
     */
    DNASequence complement() const;

    /**
     * @brief Przeprowadza transkrypcje DNA do RNA.
     *
     * @return Nowy obiekt RNASequence zawierajacy wynik transkrypcji.
     */
    RNASequence transcribe() const;
};

/**
 * @brief Klasa reprezentujaca sekwencje RNA.
 *
 * Dziedziczy wspolne wlasciwosci i metody z klasy Sequence.
 * Udostepnia metody komplementacji i translacji.
 */
class RNASequence : public Sequence {
public:

    /**
     * @brief Konstruktor klasy RNASequence.
     *
     * @param id Identyfikator sekwencji RNA.
     * @param sequence Sekwencja RNA.
     */
    RNASequence(string id, string sequence);

    /**
     * @brief Tworzy nic komplementarna do sekwencji RNA.
     *
     * @return Nowy obiekt RNASequence zawierajacy nic komplementarna.
     */
    RNASequence complement() const;

    /**
     * @brief Przeprowadza translacje RNA na sekwencje bialka.
     *
     * @return Nowy obiekt ProteinSequence zawierajacy wynik translacji.
     */
    ProteinSequence transcribe() const;
};

/**
 * @brief Klasa reprezentujaca sekwencje bialka.
 *
 * Dziedziczy wspolne wlasciwosci i metody z klasy Sequence.
 * Przechowuje sekwencje aminokwasow.
 */
class ProteinSequence : public Sequence {
public:

    /**
     * @brief Konstruktor klasy ProteinSequence.
     *
     * @param id Identyfikator sekwencji bialka.
     * @param sequence Sekwencja aminokwasow.
     */
    ProteinSequence(string id, string sequence);
};