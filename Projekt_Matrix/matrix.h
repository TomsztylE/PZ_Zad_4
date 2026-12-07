#pragma once

#include <iostream>
#include <memory>

/**
 * @file matrix.h
 * @brief Deklaracja klasy reprezentującej macierz kwadratową.
 */

/**
 * @class matrix
 * @brief Reprezentuje macierz kwadratową o wymiarach n x n.
 *
 * Pamięć macierzy jest zarządzana dynamicznie przy użyciu inteligentnego
 * wskaźnika std::unique_ptr.
 */
class matrix {
private:
    /** @brief Aktualny wymiar macierzy, czyli liczbę wierszy i kolumn. */
    int n;

    /** @brief Faktyczną liczbę zaalokowanych elementów w pamięci. */
    int pojemnosc;

    /** @brief Inteligentny wskaźnik na liniową tablicę elementów macierzy. */
    std::unique_ptr<int[]> dane;

public:
    /**
     * @brief Tworzy pustą macierz bez alokowania pamięci.
     */
    matrix();

    /**
     * @brief Tworzy macierz o wymiarach n x n wypełnioną zerami.
     * @param n Wymiar tworzonej macierzy.
     */
    matrix(int n);

    /**
     * @brief Tworzy macierz i kopiuje do niej dane z tablicy.
     * @param n Wymiar tworzonej macierzy.
     * @param t Tablica zawierająca n*n elementów do skopiowania.
     */
    matrix(int n, int* t);

    /**
     * @brief Tworzy głęboką kopię innej macierzy.
     * @param m Macierz źródłowa.
     */
    matrix(const matrix& m);

    /**
     * @brief Przypisuje macierzy głęboką kopię innej macierzy.
     * @param m Macierz źródłowa.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator=(const matrix& m);

    /**
     * @brief Niszczy macierz i zwalnia zarządzaną pamięć.
     */
    ~matrix();

    /**
     * @brief Ustawia wymiar macierzy i zapewnia odpowiednią pojemność pamięci.
     * @param n Nowy wymiar macierzy.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& alokuj(int n);

    /**
     * @brief Wstawia wartość do wskazanego elementu macierzy.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @param wartosc Wartość do zapisania.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Zwraca wartość wskazanego elementu macierzy.
     * @param x Indeks wiersza.
     * @param y Indeks kolumny.
     * @return Wartość elementu o podanych indeksach.
     * @throws std::out_of_range Gdy indeks wykracza poza zakres macierzy.
     */
    int pokaz(int x, int y) const;

    /**
     * @brief Transponuje macierz, zamieniając wiersze z kolumnami.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& dowroc();

    /**
     * @brief Wypełnia wszystkie elementy losowymi cyframi od 0 do 9.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& losuj();

    /**
     * @brief Wypełnia x losowych elementów cyframi od 0 do 9, a pozostałe zerami.
     * @param x Liczba losowych elementów do wypełnienia.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& losuj(int x);

    /**
     * @brief Wpisuje dane na główną przekątną i zeruje pozostałe elementy.
     * @param t Tablica zawierająca wartości przekątnej.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Wpisuje dane na przekątną przesuniętą o k i zeruje resztę.
     * @param k Przesunięcie przekątnej: 0 oznacza główną, wartość dodatnia
     *          przekątną nad nią, a ujemna przekątną pod nią.
     * @param t Tablica zawierająca wartości przekątnej.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Kopiuje dane z tablicy do wskazanej kolumny.
     * @param x Indeks kolumny.
     * @param t Tablica zawierająca wartości kolumny.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& kolumna(int x, int* t);

    /**
     * @brief Kopiuje dane z tablicy do wskazanego wiersza.
     * @param y Indeks wiersza.
     * @param t Tablica zawierająca wartości wiersza.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& wiersz(int y, int* t);

    /**
     * @brief Wypełnia macierz jedynkami na przekątnej i zerami poza nią.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& przekatna();

    /**
     * @brief Wypełnia macierz jedynkami pod przekątną i zerami na niej oraz nad nią.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& pod_przekatna();

    /**
     * @brief Wypełnia macierz jedynkami nad przekątną i zerami na niej oraz pod nią.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& nad_przekatna();

    /**
     * @brief Wypełnia macierz wzorem szachownicy z wartości 0 i 1.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& szachownica();

    /**
     * @brief Dodaje element po elemencie inną macierz.
     * @param m Macierz składnikowa o takim samym wymiarze.
     * @return Referencję do tymczasowego wyniku działania.
     * @throws std::invalid_argument Gdy macierze mają różne wymiary.
     */
    matrix& operator+(matrix& m);

    /**
     * @brief Mnoży macierze metodą wiersz-kolumna.
     * @param m Macierz mnożnik o takim samym wymiarze.
     * @return Referencję do tymczasowego wyniku działania.
     * @throws std::invalid_argument Gdy macierze mają różne lub niepoprawne wymiary.
     */
    matrix& operator*(matrix& m);

    /**
     * @brief Dodaje skalar do każdego elementu macierzy.
     * @param a Skalar dodawany do elementów.
     * @return Referencję do tymczasowego wyniku działania.
     */
    matrix& operator+(int a);

    /**
     * @brief Mnoży każdy element macierzy przez skalar.
     * @param a Skalar mnożący elementy.
     * @return Referencję do tymczasowego wyniku działania.
     */
    matrix& operator*(int a);

    /**
     * @brief Odejmuje skalar od każdego elementu macierzy.
     * @param a Skalar odejmowany od elementów.
     * @return Referencję do tymczasowego wyniku działania.
     */
    matrix& operator-(int a);

    /**
     * @brief Dodaje macierz do skalaru element po elemencie.
     * @param a Skalar.
     * @param m Macierz.
     * @return Nową macierz będącą wynikiem działania.
     */
    friend matrix operator+(int a, matrix& m);

    /**
     * @brief Mnoży skalar przez macierz element po elemencie.
     * @param a Skalar.
     * @param m Macierz.
     * @return Nową macierz będącą wynikiem działania.
     */
    friend matrix operator*(int a, matrix& m);

    /**
     * @brief Odejmuje każdy element macierzy od skalaru.
     * @param a Skalar.
     * @param m Macierz.
     * @return Nową macierz będącą wynikiem działania.
     */
    friend matrix operator-(int a, matrix& m);

    /**
     * @brief Zwiększa każdy element macierzy o jeden.
     * @param unused Znacznik składni operatora postinkrementacji.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator++(int unused);

    /**
     * @brief Zmniejsza każdy element macierzy o jeden.
     * @param unused Znacznik składni operatora postdekrementacji.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator--(int unused);

    /**
     * @brief Dodaje skalar do każdego elementu macierzy.
     * @param a Skalar dodawany do elementów.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator+=(int a);

    /**
     * @brief Odejmuje skalar od każdego elementu macierzy.
     * @param a Skalar odejmowany od elementów.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator-=(int a);

    /**
     * @brief Mnoży każdy element macierzy przez skalar.
     * @param a Skalar mnożący elementy.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator*=(int a);

    /**
     * @brief Dodaje całkowitą część liczby do każdego elementu macierzy.
     * @param d Liczba, której część całkowita jest dodawana.
     * @return Referencję do zmodyfikowanej macierzy.
     */
    matrix& operator()(double d);

    /**
     * @brief Zapisuje macierz do strumienia wyjściowego.
     * @param o Strumień wyjściowy.
     * @param m Macierz do zapisania.
     * @return Referencję do strumienia wyjściowego.
     */
    friend std::ostream& operator<<(std::ostream& o, const matrix& m);

    /**
     * @brief Porównuje macierze element po elemencie.
     * @param m Macierz porównywana.
     * @return true, jeśli macierze mają ten sam wymiar i elementy; w przeciwnym razie false.
     */
    bool operator==(const matrix& m) const;

    /**
     * @brief Sprawdza, czy każdy element tej macierzy jest większy od odpowiadającego elementu m.
     * @param m Macierz porównywana.
     * @return true, jeśli warunek jest spełniony dla wszystkich elementów; w przeciwnym razie false.
     */
    bool operator>(const matrix& m) const;

    /**
     * @brief Sprawdza, czy każdy element tej macierzy jest mniejszy od odpowiadającego elementu m.
     * @param m Macierz porównywana.
     * @return true, jeśli warunek jest spełniony dla wszystkich elementów; w przeciwnym razie false.
     */
    bool operator<(const matrix& m) const;

    /**
     * @brief Zwraca aktualny wymiar macierzy.
     * @return Liczbę wierszy i kolumn macierzy.
     */
    int pobierz_rozmiar() const { return n; }
};