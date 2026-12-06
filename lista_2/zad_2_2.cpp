//
// autor: Maja Lewandowska
// Podczas tworzenia kodu i komentarzy dokumentacyjnych wykorzystano model Gemini 4 Hydrogen i GPT-6.
//

#include "zad_2_2.h"

#include <iostream> //obsluga wejscia i wyjscia
#include <stdexcept>
#include <cassert>

/**
 * @brief Konstruktor klasy bazowej Sequence.
 *
 * Inicjalizuje identyfikator, sekwencje oraz zbior dozwolonych znakow.
 * Sprawdza, czy wszystkie znaki sekwencji sa dozwolone.
 *
 * @param id Identyfikator sekwencji.
 * @param sequence Sekwencja zasad lub aminokwasow.
 * @param valid_chars Zbior dozwolonych znakow.
 *
 * @throw invalid_argument Gdy sekwencja zawiera niedozwolony znak.
 */
Sequence::Sequence(string id, string sequence, string valid_chars)
    : identifier(id), data(sequence), VALID_CHARS(valid_chars) {

    for (int i = 0; i < data.length(); i++) {
        if (VALID_CHARS.find(data[i]) == string::npos) {
            throw invalid_argument("Niepoprawny znak!");
        }
    }
}

/**
 * @brief Zwraca dlugosc sekwencji.
 *
 * @return Dlugosc sekwencji.
 */
int Sequence::length() const {
    return data.length();
}

/**
 * @brief Tworzy tekstowa reprezentacje sekwencji w formacie FASTA.
 *
 * @return Tekst zawierajacy identyfikator i sekwencje.
 */
string Sequence::toString() const {
    return ">" + identifier + "\n" + data;
}

/**
 * @brief Zmienia znak na podanej pozycji sekwencji.
 *
 * Najpierw sprawdza poprawnosc pozycji, a nastepnie
 * sprawdza, czy nowy znak nalezy do dozwolonego zbioru.
 *
 * @param position Pozycja znaku do zmiany.
 * @param value Nowy znak.
 *
 * @throw out_of_range Gdy podana pozycja nie istnieje.
 * @throw invalid_argument Gdy nowy znak jest niedozwolony.
 */
void Sequence::mutate(int position, char value) {
    if (position < 0 || position >= data.length()) {
        throw out_of_range("Niepoprawna pozycja!");
    }

    if (VALID_CHARS.find(value) == string::npos) {
        throw invalid_argument("Niepoprawny znak!");
    }

    data[position] = value;
}

/**
 * @brief Wyszukuje podany motyw w sekwencji.
 *
 * @param motif Motyw, ktorego szukamy.
 * @return Pozycja znalezionego motywu lub string::npos, gdy go nie znaleziono.
 */
int Sequence::findMotif(const string& motif) const {
    return data.find(motif);
}

/**
 * @brief Konstruktor klasy DNASequence.
 *
 * Przekazuje do klasy bazowej dozwolone znaki DNA: A, T, C, G.
 *
 * @param id Identyfikator sekwencji DNA.
 * @param sequence Sekwencja DNA.
 */
DNASequence::DNASequence(string id, string sequence)
    : Sequence(id, sequence, "ATCG") {
}

/**
 * @brief Tworzy nic komplementarna do podanej sekwencji DNA.
 *
 * Zamienia zasady wedlug reguly:
 * A - T, T - A, C - G, G - C.
 *
 * @return Nowy obiekt DNASequence zawierajacy nic komplementarna.
 */
DNASequence DNASequence::complement() const {
    string result = data;

    for (int i = 0; i < result.length(); i++) {
        if (result[i] == 'A') result[i] = 'T';
        else if (result[i] == 'T') result[i] = 'A';
        else if (result[i] == 'C') result[i] = 'G';
        else if (result[i] == 'G') result[i] = 'C';
    }

    return DNASequence(identifier, result);
}

/**
 * @brief Przeprowadza transkrypcje DNA do RNA.
 *
 * Zamienia tyminę (T) na uracyl (U).
 *
 * @return Nowy obiekt RNASequence zawierajacy sekwencje RNA.
 */
RNASequence DNASequence::transcribe() const {
    string result = data;

    for (int i = 0; i < result.length(); i++) {
        if (result[i] == 'T') {
            result[i] = 'U';
        }
    }

    return RNASequence(identifier, result);
}

/**
 * @brief Konstruktor klasy RNASequence.
 *
 * Przekazuje do klasy bazowej dozwolone znaki RNA: A, U, C, G.
 *
 * @param id Identyfikator sekwencji RNA.
 * @param sequence Sekwencja RNA.
 */
RNASequence::RNASequence(string id, string sequence)
    : Sequence(id, sequence, "AUCG") {
}

/**
 * @brief Tworzy nic komplementarna do podanej sekwencji RNA.
 *
 * Zamienia zasady wedlug reguly:
 * A - U, U - A, C - G, G - C.
 *
 * @return Nowy obiekt RNASequence zawierajacy nic komplementarna.
 */
RNASequence RNASequence::complement() const {
    string result = data;

    for (int i = 0; i < result.length(); i++) {
        if (result[i] == 'A') result[i] = 'U';
        else if (result[i] == 'U') result[i] = 'A';
        else if (result[i] == 'C') result[i] = 'G';
        else if (result[i] == 'G') result[i] = 'C';
    }

    return RNASequence(identifier, result);
}

/**
 * @brief Przeprowadza translacje RNA na sekwencje bialka.
 *
 * Odczytuje sekwencje RNA po trzy znaki (kodony) i zamienia kazdy kodon na odpowiedni aminokwas.
 * Translacja konczy sie po napotkaniu kodonu STOP.
 *
 * @return Nowy obiekt ProteinSequence zawierajacy sekwencje aminokwasow.
 */
ProteinSequence RNASequence::transcribe() const {
    string result = "";

    for (int i = 0; i + 2 < data.length(); i += 3) {
        string kodon = data.substr(i, 3);

        if (kodon == "UUU" || kodon == "UUC") result += "F";
        else if (kodon == "UUA" || kodon == "UUG" || kodon == "CUU" || kodon == "CUC" || kodon == "CUA" || kodon == "CUG") result += "L";
        else if (kodon == "AUU" || kodon == "AUC" || kodon == "AUA") result += "I";
        else if (kodon == "AUG") result += "M";
        else if (kodon == "GUU" || kodon == "GUC" || kodon == "GUA" || kodon == "GUG") result += "V";
        else if (kodon == "UCU" || kodon == "UCC" || kodon == "UCA" || kodon == "UCG" || kodon == "AGU" || kodon == "AGC") result += "S";
        else if (kodon == "CCU" || kodon == "CCC" || kodon == "CCA" || kodon == "CCG") result += "P";
        else if (kodon == "ACU" || kodon == "ACC" || kodon == "ACA" || kodon == "ACG") result += "T";
        else if (kodon == "GCU" || kodon == "GCC" || kodon == "GCA" || kodon == "GCG") result += "A";
        else if (kodon == "UAU" || kodon == "UAC") result += "Y";
        else if (kodon == "CAU" || kodon == "CAC") result += "H";
        else if (kodon == "CAA" || kodon == "CAG") result += "Q";
        else if (kodon == "AAU" || kodon == "AAC") result += "N";
        else if (kodon == "AAA" || kodon == "AAG") result += "K";
        else if (kodon == "GAU" || kodon == "GAC") result += "D";
        else if (kodon == "GAA" || kodon == "GAG") result += "E";
        else if (kodon == "UGU" || kodon == "UGC") result += "C";
        else if (kodon == "UGG") result += "W";
        else if (kodon == "CGU" || kodon == "CGC" || kodon == "CGA" || kodon == "CGG" || kodon == "AGA" || kodon == "AGG") result += "R";
        else if (kodon == "GGU" || kodon == "GGC" || kodon == "GGA" || kodon == "GGG") result += "G";

        // Zakonczenie translacji po napotkaniu kodonu STOP
        else if (kodon == "UAA" || kodon == "UAG" || kodon == "UGA") {
            break;
        }
    }

    return ProteinSequence(identifier, result);
}

/**
 * @brief Konstruktor klasy ProteinSequence.
 *
 * Przekazuje do klasy bazowej zestaw 20 standardowych aminokwasow.
 *
 * @param id Identyfikator sekwencji bialka.
 * @param sequence Sekwencja aminokwasow.
 */
ProteinSequence::ProteinSequence(string id, string sequence)
    : Sequence(id, sequence, "ACDEFGHIKLMNPQRSTVWY") {
}

void testy() {

    // konstruktor DNA
    DNASequence dna("test_DNA", "ATGCTACATTAA");
    assert(dna.length() == 12);

    // zamiana na tekst format FASTA
    assert(dna.toString() == ">test_DNA\nATGCTACATTAA");

    // nic komplementarna DNA
    assert(dna.complement().toString() == ">test_DNA\nTACGATGTAATT");

    // transkrypcja DNA na RNA
    RNASequence rna = dna.transcribe();
    assert(rna.toString() == ">test_DNA\nAUGCUACAUUAA");

    // nic komplementarna RNA
    assert(rna.complement().toString() == ">test_DNA\nUACGAUGUAAUU");

    // translacja RNA na bialko
    ProteinSequence protein = rna.transcribe();
    assert(protein.toString() == ">test_DNA\nMLH");

    // mutacja
    dna.mutate(0, 'C');
    assert(dna.toString() == ">test_DNA\nCTGCTACATTAA");

    // niepoprawna pozycja mutacji
    try {
        dna.mutate(20, 'A');
        assert(false);
    }
    catch (const out_of_range&) {
        assert(true);
    }

    // szukanie motywu
    assert(dna.findMotif("TAC") == 4);

    // nieistniejacy motyw
    assert(dna.findMotif("XYZ") == -1);

    // niepoprawny znak w DNA
    try {
        DNASequence badDNA("seq_01", "ACW");
        assert(false);
    }
    catch (const invalid_argument&) {
        assert(true);
    }

    cout << "TESTY ZAKONCZONE POWODZENIEM!" << endl<<endl;
}

int main() {
    testy();

    try {
        DNASequence dna("seq_01", "ATGCTACATTAA");

        cout << "Sekwencja DNA:" << endl;
        cout << dna.toString() << endl << endl;

        cout << "Dlugosc sekwencji: " << dna.length() << endl << endl;

        cout << "Nic komplementarna DNA:" << endl;
        cout << dna.complement().toString() << endl << endl;

        RNASequence rna = dna.transcribe();

        cout << "Sekwencja RNA:" << endl;
        cout << rna.toString() << endl << endl;

        cout << "Nic komplementarna RNA:" << endl;
        cout << rna.complement().toString() << endl << endl;

        ProteinSequence protein = rna.transcribe();

        cout << "Sekwencja bialka:" << endl;
        cout << protein.toString() << endl << endl;

        dna.mutate(0, 'G');

        cout << "DNA po mutacji:" << endl;
        cout << dna.toString() << endl << endl;

        int position = dna.findMotif("TAC");

        if (position == -1) {
            cout << "Nie znaleziono motywu!" << endl;
        }
        else {
            cout << "Pozycja motywu: " << position << endl;
        }
    }
    catch (const invalid_argument& e) {
        cout << "Blad: " << e.what() << endl;
    }
    catch (const out_of_range& e) {
        cout << "Blad: " << e.what() << endl;
    }

    return 0;
}