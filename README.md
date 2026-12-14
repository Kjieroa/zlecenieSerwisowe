# Serwis komputerowy – System zarządzania zleceniami serwisowymi

## Opis projektu
Program konsolowy napisany w języku C++, służący do zarządzania zleceniami serwisowymi w serwisie komputerowym.

Aplikacja umożliwia dodawanie zleceń, wybieranie usług, obliczanie kosztów, wyświetlanie zleceń oraz zapisywanie raportów do pliku tekstowego.

## Funkcjonalności
- Dodawanie nowych zleceń serwisowych.
- Automatyczne generowanie numerów zleceń.
- Wprowadzanie danych klienta i modelu sprzętu.
- Wybór rodzaju klienta (firma lub osoba prywatna).
- Wybór priorytetu zlecenia.
- Wybór usług z dostępnego cennika.
- Automatyczne obliczanie kosztu bazowego.
- Naliczanie dodatkowych opłat za priorytet.
- Naliczanie rabatu 10% dla klientów firmowych.
- Wyświetlanie wszystkich przyjętych zleceń.
- Zapisywanie raportu do pliku tekstowego.
- Walidacja danych wprowadzanych przez użytkownika.

## Cennik usług
1. Czyszczenie chłodzenia – 80 zł.
2. Instalacja systemu – 120 zł.
3. Odzyskiwanie danych – 200 zł.
4. Diagnostyka – 50 zł.

## Priorytety zleceń
- Standard – 0% dopłaty.
- Pilny – 20% dopłaty.
- Ekspres – 50% dopłaty.

## Struktura programu

### Klasa ZlecenieSerwisowe
Odpowiada za przechowywanie danych pojedynczego zlecenia oraz obliczanie jego kosztu końcowego.

### Klasa MenadzerSerwisu
Odpowiada za zarządzanie listą zleceń, dodawanie nowych zleceń, wyświetlanie ich oraz zapisywanie raportów.

### Funkcje pomocnicze
- `pobierzLiczbe()` – pobieranie i walidacja danych liczbowych.
- `obsluzDodawanie()` – obsługa procesu dodawania nowego zlecenia.
- `main()` – główna funkcja programu i obsługa menu.

## Zapis raportu
Raport zapisywany jest w pliku `raport_konsola.txt`.

Zawiera:
- Numer zlecenia.
- Nazwę klienta.
- Model sprzętu.
- Typ klienta.
- Priorytet.
- Koszt bazowy.
- Koszt końcowy.
- Liczbę wszystkich zleceń.

## Wykorzystane technologie
- C++
- Programowanie obiektowe (OOP).
- Biblioteka standardowa STL.
- Kontener `vector`.
- Obsługa plików (`fstream`).
- Obsługa strumieni (`stringstream`).

## Kompilacja
```bash
g++ main.cpp -o serwis
```

## Uruchomienie

Windows:
```bash
serwis.exe
```

Linux:
```bash
./serwis
```
