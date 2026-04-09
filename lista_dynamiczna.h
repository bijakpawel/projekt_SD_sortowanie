#pragma once
#include <iostream>
using namespace std;

class TablicaDynamiczna {
    int* tablica;
    int rozmiar;
    int pojemnosc;

    void powieksz() {
        pojemnosc *= 2;
        int* nowa = new int[pojemnosc];
        for (int i = 0; i < rozmiar; i++) {
            nowa[i] = tablica[i];
        }
        delete[] tablica;
        tablica = nowa;
    }

public:
    TablicaDynamiczna() {
        rozmiar = 0;
        pojemnosc = 2;
        tablica = new int[pojemnosc];
    }

    ~TablicaDynamiczna() {
        delete[] tablica;
    }

    void dodajNaKoniec(int wartosc) {
        if (rozmiar == pojemnosc) {
            powieksz();
        }
        tablica[rozmiar] = wartosc;
        rozmiar++;
    }

    void dodajNaPoczatek(int wartosc) {
        if (rozmiar == pojemnosc) {
            powieksz();
        }
        for (int i = rozmiar; i > 0; i--) {
            tablica[i] = tablica[i - 1];
        }
        tablica[0] = wartosc;
        rozmiar++;
    }

    void dodajNaPozycji(int index, int wartosc) {
        if (index < 0 || index > rozmiar) {
            cout << "Nieprawidlowy indeks!" << endl;
            return;
        }
        if (rozmiar == pojemnosc) {
            powieksz();
        }
        for (int i = rozmiar; i > index; i--) {
            tablica[i] = tablica[i - 1];
        }
        tablica[index] = wartosc;
        rozmiar++;
    }

    void usunZKonca() {
        if (rozmiar == 0) {
            cout << "Tablica jest pusta!" << endl;
            return;
        }
        rozmiar--;
    }

    void usunZPoczatku() {
        if (rozmiar == 0) {
            cout << "Tablica jest pusta!" << endl;
            return;
        }
        for (int i = 0; i < rozmiar - 1; i++) {
            tablica[i] = tablica[i + 1];
        }
        rozmiar--;
    }

    void usunZPozycji(int index) {
        if (index < 0 || index >= rozmiar) {
            cout << "Nieprawidlowy indeks!" << endl;
            return;
        }
        for (int i = index; i < rozmiar - 1; i++) {
            tablica[i] = tablica[i + 1];
        }
        rozmiar--;
    }

    int wyszukaj(int wartosc) {
        for (int i = 0; i < rozmiar; i++) {
            if (tablica[i] == wartosc) {
                return i;
            }
        }
        return -1;
    }

    void wyswietl() {
        if (rozmiar == 0) {
            cout << "Tablica jest pusta!" << endl;
            return;
        }
        cout << "Elementy: ";
        for (int i = 0; i < rozmiar; i++) {
            cout << tablica[i];
            if (i < rozmiar - 1) cout << ", ";
        }
        cout << endl;
        cout << "Rozmiar: " << rozmiar << ", Pojemnosc: " << pojemnosc << endl;
    }
};
