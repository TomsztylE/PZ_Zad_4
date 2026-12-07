#include "matrix.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Funkcja pomocnicza generująca plik dane.txt, jeśli jeszcze nie istnieje
void przygotuj_plik_danych(const std::string& nazwa, int ilosc) {
    std::ifstream check(nazwa);
    if (check.good()) return;

    std::ofstream out(nazwa);
    for (int i = 0; i < ilosc; ++i) {
        out << (i % 10) << " ";
    }
}

int main() {
    const int N_DUZE = 30; // Wymagane minimum n = 30
    const std::string plik = "dane.txt";

    przygotuj_plik_danych(plik, N_DUZE * N_DUZE + 50);

    // Wczytanie danych z pliku do tablicy
    std::ifstream in(plik);
    std::vector<int> tablica_z_pliku(N_DUZE * N_DUZE);
    for (int i = 0; i < N_DUZE * N_DUZE; ++i) {
        in >> tablica_z_pliku[i];
    }
    in.close();

    std::cout << "=== 1. TEST KONSTRUKTOROW I METOD NA MACIERZY 4x4 (PODGLAD) ===\n";
    int t4[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    matrix m1;                  // konstruktor domyslny
    m1.alokuj(4);               // alokacja
    matrix m2(4, t4);           // konstruktor z tablica
    matrix m3(m2);              // konstruktor kopiujacy

    std::cout << "Macierz m2 z tablicy:\n" << m2 << "\n";
    m2.dowroc();
    std::cout << "Macierz m2 po transpozycji (dowroc):\n" << m2 << "\n";

    m1.szachownica();
    std::cout << "Szachownica:\n" << m1 << "\n";

    m1.przekatna();
    std::cout << "Przekatna:\n" << m1 << "\n";

    m1.pod_przekatna();
    std::cout << "Pod przekatna:\n" << m1 << "\n";

    m1.nad_przekatna();
    std::cout << "Nad przekatna:\n" << m1 << "\n";

    int diag[4] = { 9, 8, 7, 6 };
    m1.diagonalna(diag);
    std::cout << "Diagonalna (k=0):\n" << m1 << "\n";

    m1.diagonalna_k(1, diag);
    std::cout << "Diagonalna_k (k=1, w gore):\n" << m1 << "\n";

    m1.diagonalna_k(-1, diag);
    std::cout << "Diagonalna_k (k=-1, w dol):\n" << m1 << "\n";

    m1.wiersz(2, diag);
    m1.kolumna(3, diag);
    m1.wstaw(0, 0, 99);
    std::cout << "Po wstawieniu wiersza 2, kolumny 3 i elementu (0,0)=99:\n" << m1;
    std::cout << "Element pokaz(0,0): " << m1.pokaz(0, 0) << "\n\n";

    m1.losuj();
    std::cout << "Losuj calosc:\n" << m1 << "\n";
    m1.losuj(5);
    std::cout << "Losuj 5 elementow:\n" << m1 << "\n";

    std::cout << "=== 2. TEST OPERATOROW ===\n";
    matrix A(3), B(3);
    A.przekatna();
    B.szachownica();

    matrix C = A + B;
    matrix D = A * B;
    matrix E = A + 5;
    matrix F = 5 + A;
    matrix G = A * 3;
    matrix H = 3 * A;
    matrix I = A - 1;
    matrix J = 10 - A;

    A++;
    A--;
    A += 2;
    A -= 1;
    A *= 2;
    A(3.75); // doda 3 (czesc calkowita)

    std::cout << "Wynik A po serii operatorow (+=, -=, *=, ++, --, (3.75)):\n" << A << "\n";
    std::cout << "Porownania (A == A): " << (A == A)
        << ", (A > B): " << (A > B)
        << ", (B < A): " << (B < A) << "\n\n";

    std::cout << "=== 3. TEST DUZEJ MACIERZY (n = 30) Z PLIKU dane.txt ===\n";
    matrix duza1(N_DUZE, tablica_z_pliku.data());
    matrix duza2(N_DUZE);
    duza2.losuj();

    matrix wynik_duzy = duza1 * duza2;
    std::cout << "Pomnozono poprawnie dwie macierze 30x30! Element [0][0] wyniku = "
        << wynik_duzy.pokaz(0, 0) << "\n";
    std::cout << "Element [29][29] wyniku = " << wynik_duzy.pokaz(29, 29) << "\n\n";

    std::cout << "=== 4. TEST ZABEZPIECZENIA MNOZENIA ROZNYCH WYMIAROW ===\n";
    matrix inna_wielkosc(35);
    inna_wielkosc.losuj();
    try {
        matrix blad = duza1 * inna_wielkosc;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Zabezpieczenie zadzialalo poprawnie -> " << e.what() << "\n";
    }

    return 0;
}