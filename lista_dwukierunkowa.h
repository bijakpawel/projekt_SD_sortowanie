#pragma once
#include <iostream>
using namespace std;

class ListaDwukierunkowa {
    struct Wezel {
        int dane;
        Wezel* nastepny;
        Wezel* poprzedni;
        Wezel(int d) : dane(d), nastepny(nullptr), poprzedni(nullptr) {}
    };

    Wezel* head;
    Wezel* tail;
    int rozmiar;

public:
    ListaDwukierunkowa() : head(nullptr), tail(nullptr), rozmiar(0) {}

    ~ListaDwukierunkowa() {
        Wezel* aktualny = head;
        while (aktualny != nullptr) {
            Wezel* temp = aktualny;
            aktualny = aktualny->nastepny;
            delete temp;
        }
    }

    void dodajNaPoczatek(int wartosc) {
        Wezel* nowy = new Wezel(wartosc);
        if (head == nullptr) {
            head = tail = nowy;
        } else {
            nowy->nastepny = head;
            head->poprzedni = nowy;
            head = nowy;
        }
        rozmiar++;
    }

    void dodajNaKoniec(int wartosc) {
        Wezel* nowy = new Wezel(wartosc);
        if (tail == nullptr) {
            head = tail = nowy;
        } else {
            nowy->poprzedni = tail;
            tail->nastepny = nowy;
            tail = nowy;
        }
        rozmiar++;
    }

    void dodajNaPozycji(int index, int wartosc) {
        if (index < 0 || index > rozmiar) {
            cout << "Nieprawidlowy indeks!" << endl;
            return;
        }
        if (index == 0) {
            dodajNaPoczatek(wartosc);
            return;
        }
        if (index == rozmiar) {
            dodajNaKoniec(wartosc);
            return;
        }
        Wezel* nowy = new Wezel(wartosc);
        Wezel* aktualny = head;
        for (int i = 0; i < index; i++) {
            aktualny = aktualny->nastepny;
        }
        nowy->poprzedni = aktualny->poprzedni;
        nowy->nastepny = aktualny;
        aktualny->poprzedni->nastepny = nowy;
        aktualny->poprzedni = nowy;
        rozmiar++;
    }

    void usunZPoczatku() {
        if (head == nullptr) {
            cout << "Lista jest pusta!" << endl;
            return;
        }
        Wezel* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->nastepny;
            head->poprzedni = nullptr;
        }
        delete temp;
        rozmiar--;
    }

    void usunZKonca() {
        if (tail == nullptr) {
            cout << "Lista jest pusta!" << endl;
            return;
        }
        Wezel* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->poprzedni;
            tail->nastepny = nullptr;
        }
        delete temp;
        rozmiar--;
    }

    void usunZPozycji(int index) {
        if (index < 0 || index >= rozmiar) {
            cout << "Nieprawidlowy indeks!" << endl;
            return;
        }
        if (index == 0) {
            usunZPoczatku();
            return;
        }
        if (index == rozmiar - 1) {
            usunZKonca();
            return;
        }
        Wezel* aktualny = head;
        for (int i = 0; i < index; i++) {
            aktualny = aktualny->nastepny;
        }
        aktualny->poprzedni->nastepny = aktualny->nastepny;
        aktualny->nastepny->poprzedni = aktualny->poprzedni;
        delete aktualny;
        rozmiar--;
    }

    int wyszukaj(int wartosc) {
        Wezel* aktualny = head;
        int index = 0;
        while (aktualny != nullptr) {
            if (aktualny->dane == wartosc) {
                return index;
            }
            aktualny = aktualny->nastepny;
            index++;
        }
        return -1;
    }

    void wyswietl() {
        if (head == nullptr) {
            cout << "Lista jest pusta!" << endl;
            return;
        }
        cout << "Elementy: ";
        Wezel* aktualny = head;
        while (aktualny != nullptr) {
            cout << aktualny->dane;
            if (aktualny->nastepny != nullptr) cout << ", ";
            aktualny = aktualny->nastepny;
        }
        cout << endl;
        cout << "Rozmiar: " << rozmiar << endl;
    }
};
