
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

// Klasa 1 - Zlecenie serwisowe

class ZlecenieSerwisowe
{
private:
    string numerZlecenia;
    string klient;
    string modelSprzetu;
    bool czyFirma;
    int priorytet;
    double kosztBazowy;

public:
    // Konstruktor parametryczny
    ZlecenieSerwisowe(string numer, string nazwaKlienta, string model, bool firma, int poziomPriorytetu, double koszt):
        numerZlecenia(numer),
        klient(nazwaKlienta),
        modelSprzetu(model),
        czyFirma(firma),
        priorytet(poziomPriorytetu),
        kosztBazowy(koszt)
    {}

    // Obliczanie kosztu koncowego
    double obliczKosztKoncowy() const
    {
        double koszt=kosztBazowy;

        if(priorytet==2)
        {
            koszt*=1.2;
        }
        else if(priorytet==3)
        {
            koszt*=1.5;
        }

        if(czyFirma)
        {
            koszt*=0.9;
        }

        return koszt;
    }

    // Wyswietlanie informacji o zleceniu
    void wyswietlInformacje() const
    {
        cout<<endl;
        cout<<"----------------------------------------"<<endl;
        cout<<"Numer zlecenia: "<<numerZlecenia<<endl;
        cout<<"Klient: "<<klient<<endl;
        cout<<"Model sprzetu: "<<modelSprzetu<<endl;

        cout<<"Typ klienta: "<<(czyFirma ? "Firma" : "Osoba prywatna")<<endl;

        cout<<"Priorytet: ";

        switch(priorytet)
        {
            case 1:
                cout<<"Standard";
                break;

            case 2:
                cout<<"Pilny";
                break;

            case 3:
                cout<<"Ekspres";
                break;
        }

        cout<<endl;

        cout<<fixed<<setprecision(2);
        cout<<"Koszt bazowy: "<<kosztBazowy<<" zl"<<endl;
        cout<<"Koszt koncowy: "<<obliczKosztKoncowy()<<" zl"<<endl;
        cout<<"----------------------------------------"<<endl;
    }

    // Przygotowanie wiersza do raportu
    string pobierzLinieDoRaportu() const
    {
        stringstream raport;

        raport<<fixed<<setprecision(2);

        raport<<numerZlecenia<<" | "
              <<klient<<" | "
              <<modelSprzetu<<" | "
              <<(czyFirma ? "Firma" : "Osoba prywatna")<<" | "
              <<priorytet<<" | "
              <<kosztBazowy<<" zl | "
              <<obliczKosztKoncowy()<<" zl";

        return raport.str();
    }
};


// Klasa 2 - Menadzer serwisu

class MenadzerSerwisu
{
private:
    vector<ZlecenieSerwisowe> listaZlecen;
    int licznikZlecen;

public:
    // Konstruktor
    MenadzerSerwisu() : licznikZlecen(1)
    {}

    // Dodawanie nowego zlecenia
    void dodajZlecenie(string klient, string model, bool firma, int priorytet, double kosztBazowy)
    {
        stringstream numer;

        numer<<"ZLEC/2026/"<<setw(3)<<setfill('0')<<licznikZlecen;

        ZlecenieSerwisowe noweZlecenie(
            numer.str(),
            klient,
            model,
            firma,
            priorytet,
            kosztBazowy
        );

        listaZlecen.push_back(noweZlecenie);

        licznikZlecen++;

        cout<<"Zlecenie zostalo pomyslnie dodane"<<endl;
        cout<<"Numer zlecenia: "<<numer.str()<<endl;
    }

    // Wyswietlanie wszystkich zlecen
    void wyswietlWszystkie() const
    {
        if(listaZlecen.empty())
        {
            cout<<"Brak zlecen w systemie"<<endl;
            return;
        }

        cout<<"========== Lista zlecen =========="<<endl;

        for(const auto& zlecenie : listaZlecen)
        {
            zlecenie.wyswietlInformacje();
        }
    }

    // Zapis raportu do pliku
    bool zapiszRaportDoPliku() const
    {
        ofstream plik("raport_konsola.txt");

        if(!plik.is_open())
        {
            cout<<"Blad podczas otwierania pliku"<<endl;
            return false;
        }

        plik<<"============================================"<<endl;
        plik<<"       Raport zlecen serwisowych"<<endl;
        plik<<"============================================"<<endl;

        plik<<left
            <<"Numer | Klient | Model | Typ klienta | Priorytet | Koszt bazowy | Koszt koncowy"<<endl;

        plik<<"------------------------------------------------------------"<<endl;

        for(const auto& zlecenie : listaZlecen)
        {
            plik<<zlecenie.pobierzLinieDoRaportu()<<endl;
        }

        plik<<endl;
        plik<<"Liczba zlecen: "<<listaZlecen.size()<<endl;

        plik.flush();

        if(!plik)
        {
            cout<<"Blad podczas zapisywania raportu"<<endl;
            return false;
        }

        plik.close();

        cout<<"Raport zostal zapisany do pliku raport_konsola.txt"<<endl;

        return true;
    }
};


// Funkcja pomocnicza - pobieranie liczby z walidacja

int pobierzLiczbe(string komunikat, int min, int max)
{
    int wartosc;

    while(true)
    {
        cout<<komunikat;

        if(cin>>wartosc && wartosc>=min && wartosc<=max)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return wartosc;
        }

        cout<<"Niepoprawna wartosc! Sprobuj ponownie."<<endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


// Funkcja pomocnicza - dodawanie nowego zlecenia

void obsluzDodawanie(MenadzerSerwisu& menadzer)
{
    string klient;
    string model;

    int firma;
    int priorytet;

    double kosztBazowy=0.0;

    cout<<endl;
    cout<<"========== NOWE ZLECENIE =========="<<endl;

    // Pobieranie nazwy klienta
    cout<<"Podaj nazwe klienta: ";
    getline(cin, klient);

    while(klient.empty())
    {
        cout<<"Nazwa klienta nie moze byc pusta. Podaj ponownie: ";
        getline(cin, klient);
    }

    // Pobieranie modelu sprzetu
    cout<<"Podaj model sprzetu: ";
    getline(cin, model);

    while(model.empty())
    {
        cout<<"Model nie moze byc pusty. Podaj ponownie: ";
        getline(cin, model);
    }

    // Pobieranie informacji o kliencie
    firma=pobierzLiczbe("\nCzy klient jest firma? (1 - Tak, 0 - Nie): ", 0, 1);

    // Wybor priorytetu
    cout<<endl;
    cout<<"Dostepne priorytety:"<<endl;
    cout<<"1. Standard (+0%)"<<endl;
    cout<<"2. Pilny (+20%)"<<endl;
    cout<<"3. Ekspres (+50%)"<<endl;

    priorytet=pobierzLiczbe("Wybierz priorytet: ", 1, 3);

    // Cennik uslug
    cout<<endl;
    cout<<"========== CENNIK USLUG =========="<<endl;
    cout<<"1. Czyszczenie chlodzenia - 80 zl"<<endl;
    cout<<"2. Instalacja systemu - 120 zl"<<endl;
    cout<<"3. Odzyskiwanie danych - 200 zl"<<endl;
    cout<<"4. Diagnostyka - 50 zl"<<endl;
    cout<<"0. Zakoncz wybieranie uslug"<<endl;

    cout<<endl;
    cout<<"Wybierz przynajmniej jedna usluge."<<endl;

    int wybor;
    bool wybranoUsluge=false;

    // Wybieranie uslug
    do
    {
        wybor=pobierzLiczbe("Wybierz numer uslugi: ", 0, 4);

        switch(wybor)
        {
            case 1:
                kosztBazowy+=80;
                wybranoUsluge=true;
                cout<<"Dodano: Czyszczenie chlodzenia (80 zl)"<<endl;
                break;

            case 2:
                kosztBazowy+=120;
                wybranoUsluge=true;
                cout<<"Dodano: Instalacja systemu (120 zl)"<<endl;
                break;

            case 3:
                kosztBazowy+=200;
                wybranoUsluge=true;
                cout<<"Dodano: Odzyskiwanie danych (200 zl)"<<endl;
                break;

            case 4:
                kosztBazowy+=50;
                wybranoUsluge=true;
                cout<<"Dodano: Diagnostyka (50 zl)"<<endl;
                break;

            case 0:
                if(!wybranoUsluge)
                {
                    cout<<"Musisz wybrac przynajmniej jedna usluge!"<<endl;
                }
                break;
        }

    }while(wybor!=0 || !wybranoUsluge);

    // Wyswietlenie kosztu bazowego
    cout<<fixed<<setprecision(2);
    cout<<endl;
    cout<<"Koszt bazowy uslug: "<<kosztBazowy<<" zl"<<endl;

    // Dodawanie zlecenia do menadzera
    menadzer.dodajZlecenie(
        klient,
        model,
        firma==1,
        priorytet,
        kosztBazowy
    );
}


// Funkcja glowna programu

int main()
{
    MenadzerSerwisu menadzer;

    int wybor;

    cout<<"========================================"<<endl;
    cout<<"     SERWIS KOMPUTEROWY - SYSTEM"<<endl;
    cout<<"========================================"<<endl;

    // Menu glowne programu
    do
    {
        cout<<endl;
        cout<<"============== MENU GLOWNE =============="<<endl;
        cout<<"1. Dodaj nowe zlecenie serwisowe"<<endl;
        cout<<"2. Wyswietl wszystkie przyjete zlecenia"<<endl;
        cout<<"3. Zapisz raport do pliku tekstowego"<<endl;
        cout<<"0. Zakoncz program"<<endl;
        cout<<"========================================"<<endl;

        wybor=pobierzLiczbe("Wybierz opcje: ", 0, 3);

        // Obsluga wyboru uzytkownika
        switch(wybor)
        {
            case 1:
                obsluzDodawanie(menadzer);
                break;

            case 2:
                menadzer.wyswietlWszystkie();
                break;

            case 3:
                menadzer.zapiszRaportDoPliku();
                break;

            case 0:
                cout<<endl;
                cout<<"Dziekujemy za skorzystanie z programu!"<<endl;
                cout<<"Do widzenia!"<<endl;
                break;
        }

    }while(wybor!=0);

    return 0;
}
