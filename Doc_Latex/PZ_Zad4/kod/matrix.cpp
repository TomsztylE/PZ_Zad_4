#include "matrix.h"
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

matrix::matrix() : n(0), pojemnosc(0), dane(nullptr) {}

matrix::matrix(int n) : n(0), pojemnosc(0), dane(nullptr) {
    alokuj(n);
}

matrix::matrix(int n, int* t) : n(0), pojemnosc(0), dane(nullptr) {
    alokuj(n);
    if (t != nullptr && this->n > 0) {
        for (int i = 0; i < this->n * this->n; ++i) {
            dane[i] = t[i];
        }
    }
}

matrix::matrix(const matrix& m) : n(0), pojemnosc(0), dane(nullptr) {
    if (m.n > 0 && m.dane) {
        alokuj(m.n);
        for (int i = 0; i < n * n; ++i) {
            dane[i] = m.dane[i];
        }
    }
}

matrix& matrix::operator=(const matrix& m) {
    if (this == &m) {
        return *this;
    }
    if (m.n <= 0 || !m.dane) {
        n = 0;
        return *this;
    }
    alokuj(m.n);
    for (int i = 0; i < n * n; ++i) {
        dane[i] = m.dane[i];
    }
    return *this;
}

matrix::~matrix() = default;

matrix& matrix::alokuj(int nowy_n) {
    if (nowy_n <= 0) {
        this->n = 0;
        return *this;
    }
    int wymagana_pojemnosc = nowy_n * nowy_n;
    if (!dane) {
        dane = std::make_unique<int[]>(wymagana_pojemnosc);
        pojemnosc = wymagana_pojemnosc;
    }
    else if (pojemnosc < wymagana_pojemnosc) {
        dane.reset();
        dane = std::make_unique<int[]>(wymagana_pojemnosc);
        pojemnosc = wymagana_pojemnosc;
    }
    // Gdy pojemnosc >= wymagana_pojemnosc, alokacja pozostaje bez zmian
    this->n = nowy_n;
    for (int i = 0; i < wymagana_pojemnosc; ++i) {
        dane[i] = 0;
    }
    return *this;
}

matrix& matrix::wstaw(int x, int y, int wartosc) {
    if (x >= 0 && x < n && y >= 0 && y < n && dane) {
        dane[x * n + y] = wartosc;
    }
    return *this;
}

int matrix::pokaz(int x, int y) const {
    if (x < 0 || x >= n || y < 0 || y >= n || !dane) {
        throw std::out_of_range("Indeks poza zakresem macierzy!");
    }
    return dane[x * n + y];
}

matrix& matrix::dowroc() {
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            std::swap(dane[i * n + j], dane[j * n + i]);
        }
    }
    return *this;
}

matrix& matrix::losuj() {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 9);
    for (int i = 0; i < n * n; ++i) {
        dane[i] = dist(gen);
    }
    return *this;
}

matrix& matrix::losuj(int x) {
    if (n <= 0 || !dane) return *this;
    for (int i = 0; i < n * n; ++i) {
        dane[i] = 0;
    }
    int ile = std::min(x, n * n);
    if (ile <= 0) return *this;

    std::vector<int> indeksy(n * n);
    std::iota(indeksy.begin(), indeksy.end(), 0);

    static std::mt19937 gen(std::random_device{}());
    std::shuffle(indeksy.begin(), indeksy.end(), gen);
    std::uniform_int_distribution<int> dist(0, 9);

    for (int i = 0; i < ile; ++i) {
        dane[indeksy[i]] = dist(gen);
    }
    return *this;
}

matrix& matrix::diagonalna(int* t) {
    if (!t || !dane) return *this;
    for (int i = 0; i < n * n; ++i) dane[i] = 0;
    for (int i = 0; i < n; ++i) {
        wstaw(i, i, t[i]);
    }
    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t) {
    if (!t || !dane) return *this;
    for (int i = 0; i < n * n; ++i) dane[i] = 0;

    if (k == 0) {
        for (int i = 0; i < n; ++i) {
            wstaw(i, i, t[i]);
        }
    }
    else if (k > 0) {
        for (int i = 0; i < n - k; ++i) {
            wstaw(i, i + k, t[i]);
        }
    }
    else {
        int przesuniecie = -k;
        for (int i = 0; i < n - przesuniecie; ++i) {
            wstaw(i + przesuniecie, i, t[i]);
        }
    }
    return *this;
}

matrix& matrix::kolumna(int x, int* t) {
    if (!t || x < 0 || x >= n || !dane) return *this;
    for (int i = 0; i < n; ++i) {
        wstaw(i, x, t[i]);
    }
    return *this;
}

matrix& matrix::wiersz(int y, int* t) {
    if (!t || y < 0 || y >= n || !dane) return *this;
    for (int i = 0; i < n; ++i) {
        wstaw(y, i, t[i]);
    }
    return *this;
}

matrix& matrix::przekatna() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wstaw(i, j, (i == j) ? 1 : 0);
        }
    }
    return *this;
}

matrix& matrix::pod_przekatna() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wstaw(i, j, (i > j) ? 1 : 0);
        }
    }
    return *this;
}

matrix& matrix::nad_przekatna() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wstaw(i, j, (i < j) ? 1 : 0);
        }
    }
    return *this;
}

matrix& matrix::szachownica() {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wstaw(i, j, (i + j) % 2);
        }
    }
    return *this;
}

matrix& matrix::operator+(matrix& m) {
    if (this->n != m.n) {
        throw std::invalid_argument("Blad: Rozne wymiary macierzy przy dodawaniu!");
    }
    static matrix bufor[4];
    static int idx = 0;
    matrix& wynik = bufor[idx++ % 4];
    wynik.alokuj(this->n);
    for (int i = 0; i < n * n; ++i) {
        wynik.dane[i] = this->dane[i] + m.dane[i];
    }
    return wynik;
}

matrix& matrix::operator*(matrix& m) {
    if (this->n != m.n || this->n <= 0) {
        throw std::invalid_argument("Blad: Nie mozna pomnozyc macierzy o roznych wymiarach!");
    }
    static matrix bufor[4];
    static int idx = 0;
    matrix& wynik = bufor[idx++ % 4];
    wynik.alokuj(this->n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int suma = 0;
            for (int k = 0; k < n; ++k) {
                suma += this->dane[i * n + k] * m.dane[k * n + j];
            }
            wynik.dane[i * n + j] = suma;
        }
    }
    return wynik;
}

matrix& matrix::operator+(int a) {
    static matrix bufor[4];
    static int idx = 0;
    matrix& wynik = bufor[idx++ % 4];
    wynik.alokuj(this->n);
    for (int i = 0; i < n * n; ++i) {
        wynik.dane[i] = this->dane[i] + a;
    }
    return wynik;
}

matrix& matrix::operator*(int a) {
    static matrix bufor[4];
    static int idx = 0;
    matrix& wynik = bufor[idx++ % 4];
    wynik.alokuj(this->n);
    for (int i = 0; i < n * n; ++i) {
        wynik.dane[i] = this->dane[i] * a;
    }
    return wynik;
}

matrix& matrix::operator-(int a) {
    static matrix bufor[4];
    static int idx = 0;
    matrix& wynik = bufor[idx++ % 4];
    wynik.alokuj(this->n);
    for (int i = 0; i < n * n; ++i) {
        wynik.dane[i] = this->dane[i] - a;
    }
    return wynik;
}

matrix operator+(int a, matrix& m) {
    matrix wynik(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        wynik.dane[i] = a + m.dane[i];
    }
    return wynik;
}

matrix operator*(int a, matrix& m) {
    matrix wynik(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        wynik.dane[i] = a * m.dane[i];
    }
    return wynik;
}

matrix operator-(int a, matrix& m) {
    matrix wynik(m.n);
    for (int i = 0; i < m.n * m.n; ++i) {
        wynik.dane[i] = a - m.dane[i];
    }
    return wynik;
}

matrix& matrix::operator++(int) {
    for (int i = 0; i < n * n; ++i) {
        dane[i] += 1;
    }
    return *this;
}

matrix& matrix::operator--(int) {
    for (int i = 0; i < n * n; ++i) {
        dane[i] -= 1;
    }
    return *this;
}

matrix& matrix::operator+=(int a) {
    for (int i = 0; i < n * n; ++i) {
        dane[i] += a;
    }
    return *this;
}

matrix& matrix::operator-=(int a) {
    for (int i = 0; i < n * n; ++i) {
        dane[i] -= a;
    }
    return *this;
}

matrix& matrix::operator*=(int a) {
    for (int i = 0; i < n * n; ++i) {
        dane[i] *= a;
    }
    return *this;
}

matrix& matrix::operator()(double d) {
    int czesc_calkowita = static_cast<int>(d);
    for (int i = 0; i < n * n; ++i) {
        dane[i] += czesc_calkowita;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& o, const matrix& m) {
    for (int i = 0; i < m.n; ++i) {
        for (int j = 0; j < m.n; ++j) {
            o << m.dane[i * m.n + j] << "\t";
        }
        o << "\n";
    }
    return o;
}

bool matrix::operator==(const matrix& m) const {
    if (this->n != m.n) return false;
    for (int i = 0; i < n * n; ++i) {
        if (this->dane[i] != m.dane[i]) return false;
    }
    return true;
}

bool matrix::operator>(const matrix& m) const {
    if (this->n != m.n || this->n <= 0) return false;
    for (int i = 0; i < n * n; ++i) {
        if (!(this->dane[i] > m.dane[i])) return false;
    }
    return true;
}

bool matrix::operator<(const matrix& m) const {
    if (this->n != m.n || this->n <= 0) return false;
    for (int i = 0; i < n * n; ++i) {
        if (!(this->dane[i] < m.dane[i])) return false;
    }
    return true;
}