#pragma once
#pragma once

#include <iostream>
#include <memory>

/**
 * @class matrix
 * @brief Klasa reprezentująca macierz kwadratową o wymiarach n x n.
 *
 * Pamięć zarządzana jest dynamicznie przy użyciu inteligentnego wskaźnika std::unique_ptr.
 */
class matrix {
private:
    int n;                          ///< Aktualny wymiar macierzy (n x n)
    int pojemnosc;                  ///< Faktyczna liczba zaalokowanych elementów w pamięci
    std::unique_ptr<int[]> dane;    ///< Inteligentny wskaźnik na tablicę elementów macierzy

public:
    /** @brief Konstruktor domyślny bez alokacji pamięci. */
    matrix();

    /** @brief Konstruktor alokujący macierz o wymiarach n x n wypełnioną zerami. */
    matrix(int n);

    /** @brief Konstruktor alokujący pamięć i przepisujący dane z tablicy t. */
    matrix(int n, int* t);

    /** @brief Konstruktor kopiujący (wykonuje głęboką kopię). */
    matrix(const matrix& m);

    /** @brief Operator przypisania kopiującego. */
    matrix& operator=(const matrix& m);

    /** @brief Destruktor klasy matrix. */
    ~matrix();

    /** @brief Alokuje pamięć dla macierzy n x n zgodnie z regułami pojemności. */
    matrix& alokuj(int n);

    /** @brief Wstawia wartość do wiersza x i kolumny y. */
    matrix& wstaw(int x, int y, int wartosc);

    /** @brief Zwraca wartość elementu z wiersza x i kolumny y. */
    int pokaz(int x, int y) const;

    /** @brief Zamienia wiersze z kolumnami (transpozycja macierzy). */
    matrix& dowroc();

    /** @brief Wypełnia wszystkie elementy macierzy losowymi cyframi od 0 do 9. */
    matrix& losuj();

    /** @brief Wypełnia x losowych miejsc w macierzy losowymi cyframi od 0 do 9. */
    matrix& losuj(int x);

    /** @brief Wpisuje dane z tablicy t na główną przekątną, zerując resztę. */
    matrix& diagonalna(int* t);

    /** @brief Wpisuje dane z tablicy t na przekątną przesuniętą o k (0 - środek, >0 - góra, <0 - dół). */
    matrix& diagonalna_k(int k, int* t);

    /** @brief Przepisuje dane z tablicy t do kolumny o indeksie x. */
    matrix& kolumna(int x, int* t);

    /** @brief Przepisuje dane z tablicy t do wiersza o indeksie y. */
    matrix& wiersz(int y, int* t);

    /** @brief Uzupełnia macierz: 1 na przekątnej, 0 poza nią. */
    matrix& przekatna();

    /** @brief Uzupełnia macierz: 1 pod przekątną, 0 na i nad nią. */
    matrix& pod_przekatna();

    /** @brief Uzupełnia macierz: 1 nad przekątną, 0 na i pod nią. */
    matrix& nad_przekatna();

    /** @brief Uzupełnia macierz wzorem szachownicy (0 i 1). */
    matrix& szachownica();

    // --- Operatory arytmetyczne ---
    matrix& operator+(matrix& m);
    matrix& operator*(matrix& m);
    matrix& operator+(int a);
    matrix& operator*(int a);
    matrix& operator-(int a);

    friend matrix operator+(int a, matrix& m);
    friend matrix operator*(int a, matrix& m);
    friend matrix operator-(int a, matrix& m);

    // --- Operatory inkrementacji, dekrementacji i złożone ---
    matrix& operator++(int);
    matrix& operator--(int);
    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);
    matrix& operator()(double d);

    // --- Strumień i porównania ---
    friend std::ostream& operator<<(std::ostream& o, const matrix& m);
    bool operator==(const matrix& m) const;
    bool operator>(const matrix& m) const;
    bool operator<(const matrix& m) const;

    /** @brief Pomocnicza metoda zwracająca aktualny rozmiar n. */
    int pobierz_rozmiar() const { return n; }
};