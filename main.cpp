#include <iostream>
#include <cstdio>
#include "lista_dynamiczna.h"
#include "lista_jednokierunkowa.h"
#include "lista_dwukierunkowa.h"
#include "pomocnik.h"

using namespace std;

const char* LICZBY = "liczby.txt";

void menuOperacji(const string& nazwaStruktury) {
    cout << "\n--- " << nazwaStruktury << " ---" << endl;
    cout << "1. Dodaj na poczatek" << endl;
    cout << "2. Dodaj na koniec" << endl;
    cout << "3. Dodaj na pozycji" << endl;
    cout << "4. Usun z poczatku" << endl;
    cout << "5. Usun z konca" << endl;
    cout << "6. Usun z pozycji" << endl;
    cout << "7. Wyszukaj element" << endl;
    cout << "8. Wyswietl" << endl;
    cout << "9. zaladuj x liczb z pliku " << endl;
    cout << "0. Powrot do menu glownego" << endl;
    cout << "Wybierz opcje: ";
}

void testyWydajnosciowe() {
    // Tutaj można zaimplementować testy wydajnościowe dla każdej struktury danych
    // i zapisać wyniki do pliku CSV.
}

void obslugaTablicyDynamicznej() {
    TablicaDynamiczna td;
    int wybor, wartosc, index;

    do {
        menuOperacji("Tablica dynamiczna");
        cin >> wybor;

        switch (wybor) {
            case 1:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                td.dodajNaPoczatek(wartosc);
                break;
            case 2:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                td.dodajNaKoniec(wartosc);
                break;
            case 3:
                cout << "Podaj indeks: ";
                cin >> index;
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                td.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                td.usunZPoczatku();
                break;
            case 5:
                td.usunZKonca();
                break;
            case 6:
                cout << "Podaj indeks: ";
                cin >> index;
                td.usunZPozycji(index);
                break;
            case 7:
                cout << "Podaj wartosc do wyszukania: ";
                cin >> wartosc;
                index = td.wyszukaj(wartosc);
                if (index != -1)
                    cout << "Znaleziono na pozycji: " << index << endl;
                else
                    cout << "Nie znaleziono elementu." << endl;
                break;
            case 8:
                td.wyswietl();
                break;
            case 9:
                {
                    int n;
                    cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(td, LICZBY, n);
                } break;

            case 0:
                break;
            default:
                cout << "Nieprawidlowa opcja!" << endl;
        }
    } while (wybor != 0);
}

void obslugaListyJednokierunkowej() {
    ListaJednokierunkowa lj;
    int wybor, wartosc, index;

    do {
        menuOperacji("Lista jednokierunkowa");
        cin >> wybor;

        switch (wybor) {
            case 1:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                lj.dodajNaPoczatek(wartosc);
                break;
            case 2:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                lj.dodajNaKoniec(wartosc);
                break;
            case 3:
                cout << "Podaj indeks: ";
                cin >> index;
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                lj.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                lj.usunZPoczatku();
                break;
            case 5:
                lj.usunZKonca();
                break;
            case 6:
                cout << "Podaj indeks: ";
                cin >> index;
                lj.usunZPozycji(index);
                break;
            case 7:
                cout << "Podaj wartosc do wyszukania: ";
                cin >> wartosc;
                index = lj.wyszukaj(wartosc);
                if (index != -1)
                    cout << "Znaleziono na pozycji: " << index << endl;
                else
                    cout << "Nie znaleziono elementu." << endl;
                break;
            case 8:
                lj.wyswietl();
                break;
            case 9:
                {
                    int n;
                    cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(lj, LICZBY, n);
                }break;
            case 0:
                break;
            default:
                cout << "Nieprawidlowa opcja!" << endl;
        }
    } while (wybor != 0);
}

void obslugaListyDwukierunkowej() {
    ListaDwukierunkowa ld;
    int wybor, wartosc, index;

    do {
        menuOperacji("Lista dwukierunkowa");
        cin >> wybor;

        switch (wybor) {
            case 1:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                ld.dodajNaPoczatek(wartosc);
                break;
            case 2:
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                ld.dodajNaKoniec(wartosc);
                break;
            case 3:
                cout << "Podaj indeks: ";
                cin >> index;
                cout << "Podaj wartosc: ";
                cin >> wartosc;
                ld.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                ld.usunZPoczatku();
                break;
            case 5:
                ld.usunZKonca();
                break;
            case 6:
                cout << "Podaj indeks: ";
                cin >> index;
                ld.usunZPozycji(index);
                break;
            case 7:
                cout << "Podaj wartosc do wyszukania: ";
                cin >> wartosc;
                index = ld.wyszukaj(wartosc);
                if (index != -1)
                    cout << "Znaleziono na pozycji: " << index << endl;
                else
                    cout << "Nie znaleziono elementu." << endl;
                break;
            case 8:
                ld.wyswietl();
                break;
            case 9:
                {
                    int n;
                    cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(ld, LICZBY, n);
                }break;
            case 0:
                break;
            default:
                cout << "Nieprawidlowa opcja!" << endl;
        }
    } while (wybor != 0);
}

int main() {
    
    Zegar zegar;

    char* daneDoCSV[] = {"Struktura", "Operacja", "Czas (ns)"};

    unsigned int TESTY[] = {5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 45000, 50000, 55000, 60000, 65000, 70000, 75000, 80000, 85000, 90000, 95000, 100000};

    int wybor;

    do {
        cout << "\n===== MENU GLOWNE =====" << endl;
        cout << "1. Tablica dynamiczna (ArrayList)" << endl;
        cout << "2. Lista jednokierunkowa (Singly Linked List)" << endl;
        cout << "3. Lista dwukierunkowa (Doubly Linked List)" << endl;
        cout << "4. Testy wydajnosciowe" << endl;
        cout << "0. Wyjscie" << endl;
        cout << "Wybierz strukture: ";
        cin >> wybor;

        switch (wybor) {
            case 1:
                obslugaTablicyDynamicznej();
                break;
            case 2:
                obslugaListyJednokierunkowej();
                break;
            case 3:
                obslugaListyDwukierunkowej();
                break;
            case 4:
                testyWydajnosciowe();
                break;
            case 0:
                cout << "Do widzenia!" << endl;
                break;
            default:
                cout << "Nieprawidlowa opcja!" << endl;
        }
    } while (wybor != 0);
 
    if(remove(LICZBY) != 0) {
        perror("Blad usuwania pliku");
    }

    return 0;
}
