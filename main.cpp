#include <cstdio>
#include "lista_dynamiczna.h"
#include "lista_jednokierunkowa.h"
#include "lista_dwukierunkowa.h"
#include "pomocnik.h"

using namespace std;

const char* LICZBY = "liczby.txt";

void menuOperacji(const string& nazwaStruktury) {
    std::cout << "\n--- " << nazwaStruktury << " ---" << endl;
    std::cout << "1. Dodaj na poczatek" << endl;
    std::cout << "2. Dodaj na koniec" << endl;
    std::cout << "3. Dodaj na pozycji" << endl;
    std::cout << "4. Usun z poczatku" << endl;
    std::cout << "5. Usun z konca" << endl;
    std::cout << "6. Usun z pozycji" << endl;
    std::cout << "7. Wyszukaj element" << endl;
    std::cout << "8. Wyswietl" << endl;
    std::cout << "9. zaladuj x liczb z pliku " << endl;
    std::cout << "0. Powrot do menu glownego" << endl;
    std::cout << "Wybierz opcje: ";
}

void testyWydajnosciowe() {

    unsigned int TESTY[] = {5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 45000, 50000, 55000, 60000, 65000, 70000, 75000, 80000, 85000, 90000, 95000, 100000};

    const int liczbaTestow = sizeof(TESTY) / sizeof(TESTY[0]);

    std::ofstream dodajNaKoniec("wyniki/dodajNaKoniec.csv");
    std::ofstream dodajNaPoczatek("wyniki/dodajNaPoczatek.csv");
    std::ofstream dodajNaPozycji("wyniki/dodajNaPozycji.csv");
    std::ofstream usunZKonca("wyniki/usunZKonca.csv");
    std::ofstream usunZPoczatku("wyniki/usunZPoczatku.csv");
    std::ofstream usunZPozycji("wyniki/usunZPozycji.csv");
    std::ofstream wyszukaj("wyniki/wyszukaj.csv");

    auto zapiszWynik = [&](std::ofstream& plik, int n, auto&& f1, auto&& f2, auto&& f3) {
        plik << n << ","
             << zmierzCzas(f1) << ","
             << zmierzCzas(f2) << ","
             << zmierzCzas(f3) << std::endl;
    };

    for (int i = 0; i < liczbaTestow; i++) {
        int n = TESTY[i];
        std::cout << "Test " << n << " elementow..." << std::endl;

        TablicaDynamiczna td;
        ListaJednokierunkowa lj;
        ListaDwukierunkowa ld;

        generujLiczby(n, LICZBY);
        wypelnijStrukture(td, LICZBY, n);
        wypelnijStrukture(lj, LICZBY, n);
        wypelnijStrukture(ld, LICZBY, n);

        zapiszWynik(dodajNaKoniec, n,
            [&]() { td.dodajNaKoniec(42); },
            [&]() { lj.dodajNaKoniec(42); },
            [&]() { ld.dodajNaKoniec(42); });

        zapiszWynik(dodajNaPoczatek, n,
            [&]() { td.dodajNaPoczatek(42); },
            [&]() { lj.dodajNaPoczatek(42); },
            [&]() { ld.dodajNaPoczatek(42); });

        zapiszWynik(dodajNaPozycji, n,
            [&]() { td.dodajNaPozycji(0, 42); },
            [&]() { lj.dodajNaPozycji(0, 42); },
            [&]() { ld.dodajNaPozycji(0, 42); });

        zapiszWynik(usunZKonca, n,
            [&]() { td.usunZKonca(); },
            [&]() { lj.usunZKonca(); },
            [&]() { ld.usunZKonca(); });

        zapiszWynik(usunZPoczatku, n,
            [&]() { td.usunZPoczatku(); },
            [&]() { lj.usunZPoczatku(); },
            [&]() { ld.usunZPoczatku(); });

        zapiszWynik(usunZPozycji, n,
            [&]() { td.usunZPozycji(0); },
            [&]() { lj.usunZPozycji(0); },
            [&]() { ld.usunZPozycji(0); });

        zapiszWynik(wyszukaj, n,
            [&]() { td.wyszukaj(42); },
            [&]() { lj.wyszukaj(42); },
            [&]() { ld.wyszukaj(42); });
    }

    dodajNaKoniec.close();
    dodajNaPoczatek.close();
    dodajNaPozycji.close();
    usunZKonca.close();
    usunZPoczatku.close();
    usunZPozycji.close();
    wyszukaj.close();
}

void obslugaTablicyDynamicznej() {
    TablicaDynamiczna td;
    int wybor, wartosc, index;

    do {
        menuOperacji("Tablica dynamiczna");
        std::cin >> wybor;

        switch (wybor) {
            case 1:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                td.dodajNaPoczatek(wartosc);
                break;
            case 2:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                td.dodajNaKoniec(wartosc);
                break;
            case 3:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                td.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                td.usunZPoczatku();
                break;
            case 5:
                td.usunZKonca();
                break;
            case 6:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                td.usunZPozycji(index);
                break;
            case 7:
                std::cout << "Podaj wartosc do wyszukania: ";
                std::cin >> wartosc;
                index = td.wyszukaj(wartosc);
                if (index != -1)
                    std::cout << "Znaleziono na pozycji: " << index << std::endl;
                else
                    std::cout << "Nie znaleziono elementu." << std::endl;
                break;
            case 8:
                td.wyswietl();
                break;
            case 9:
                {
                    int n;
                    std::cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    std::cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(td, LICZBY, n);
                } break;

            case 0:
                break;
            default:
                std::cout << "Nieprawidlowa opcja!" << std::endl;
        }
    } while (wybor != 0);
}

void obslugaListyJednokierunkowej() {
    ListaJednokierunkowa lj;
    int wybor, wartosc, index;

    do {
        menuOperacji("Lista jednokierunkowa");
        std::cin >> wybor;

        switch (wybor) {
            case 1:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                lj.dodajNaPoczatek(wartosc);
                break;
            case 2:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                lj.dodajNaKoniec(wartosc);
                break;
            case 3:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                lj.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                lj.usunZPoczatku();
                break;
            case 5:
                lj.usunZKonca();
                break;
            case 6:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                lj.usunZPozycji(index);
                break;
            case 7:
                std::cout << "Podaj wartosc do wyszukania: ";
                std::cin >> wartosc;
                index = lj.wyszukaj(wartosc);
                if (index != -1)
                    std::cout << "Znaleziono na pozycji: " << index << std::endl;
                else
                    std::cout << "Nie znaleziono elementu." << std::endl;
                break;
            case 8:
                lj.wyswietl();
                break;
            case 9:
                {
                    int n;
                    std::cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    std::cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(lj, LICZBY, n);
                }break;
            case 0:
                break;
            default:
                std::cout << "Nieprawidlowa opcja!" << std::endl;
        }
    } while (wybor != 0);
}

void obslugaListyDwukierunkowej() {
    ListaDwukierunkowa ld;
    int wybor, wartosc, index;

    do {
        menuOperacji("Lista dwukierunkowa");
        std::cin >> wybor;

        switch (wybor) {
            case 1:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                ld.dodajNaPoczatek(wartosc);
                break;
            case 2:
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                ld.dodajNaKoniec(wartosc);
                break;
            case 3:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                std::cout << "Podaj wartosc: ";
                std::cin >> wartosc;
                ld.dodajNaPozycji(index, wartosc);
                break;
            case 4:
                ld.usunZPoczatku();
                break;
            case 5:
                ld.usunZKonca();
                break;
            case 6:
                std::cout << "Podaj indeks: ";
                std::cin >> index;
                ld.usunZPozycji(index);
                break;
            case 7:
                std::cout << "Podaj wartosc do wyszukania: ";
                std::cin >> wartosc;
                index = ld.wyszukaj(wartosc);
                if (index != -1)
                    std::cout << "Znaleziono na pozycji: " << index << std::endl;
                else
                    std::cout << "Nie znaleziono elementu." << std::endl;
                break;
            case 8:
                ld.wyswietl();
                break;
            case 9:
                {
                    int n;
                    std::cout << "Podaj liczbe elementow do zaladowania z pliku: ";
                    std::cin >> n;
                    generujLiczby(n, LICZBY); // Generuje liczby do pliku liczby.txt
                    wypelnijStrukture(ld, LICZBY, n);
                }break;
            case 0:
                break;
            default:
                std::cout << "Nieprawidlowa opcja!" << std::endl;
        }
    } while (wybor != 0);
}

int main() {

    
    int wybor;

    do {
        std::cout << "\n===== MENU GLOWNE =====" << std::endl;
        std::cout << "1. Tablica dynamiczna (ArrayList)" << std::endl;
        std::cout << "2. Lista jednokierunkowa (Singly Linked List)" << std::endl;
        std::cout << "3. Lista dwukierunkowa (Doubly Linked List)" << std::endl;
        std::cout << "4. Testy wydajnosciowe" << std::endl;
        std::cout << "0. Wyjscie" << std::endl;
        std::cout << "Wybierz strukture: ";
        std::cin >> wybor;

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
                std::cout << "Do widzenia!" << std::endl;
                break;
            default:
                std::cout << "Nieprawidlowa opcja!" << std::endl;
        }
    } while (wybor != 0);
 
    if(remove(LICZBY) != 0) {
        perror("Blad usuwania pliku");
    }

    return 0;
}
