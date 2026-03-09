# Snake (C & Allegro 5) 🐍

Klasyczna gra Snake napisana w języku C z wykorzystaniem biblioteki graficznej Allegro 5. 
Jest to mój pierwszy projekt akademicki (1. semestr studiów), stworzony w całości w jednym pliku źródłowym w celach edukacyjnych, aby zapoznać się z podstawami programowania strukturalnego oraz obsługą zewnętrznych bibliotek graficznych.


## 🎮 O grze
Celem gry jest zjedzenie jak największej liczby owoców, co powoduje wydłużenie węża oraz zdobycie punktów. Gra kończy się w momencie uderzenia w ścianę lub we własne ciało.

### Funkcjonalności:
* Płynne poruszanie się w 4 kierunkach.
* System zdobywania punktów (10 pkt za owoc).
* Detekcja kolizji ze ścianami oraz z własnym ciałem.
* Funkcja aktywnej pauzy.
* Proste menu startowe z instrukcją.

## ⚙️ Wymagania i uruchomienie
Projekt został stworzony w środowisku Visual Studio. Do poprawnej kompilacji i działania wymagane są:
1. Środowisko obsługujące kompilację C/C++ (np. Visual Studio).
2. Zainstalowana biblioteka **Allegro 5** (obsługa grafiki, czcionek, eventów i timerów).
3. Pliki graficzne w formacie `.bmp` (znajdujące się w repozytorium) umieszczone w folderze roboczym projektu.

## ⌨️ Sterowanie
* **W** - Góra
* **S** - Dół
* **A** - Lewo
* **D** - Prawo
* **P** - Pauza / Wznowienie gry
* **K** - Wymuszenie zakończenia gry
* **ESC** - Wyjście z programu (w menu startowym)


## 📸 Zrzuty ekranu

*Ekran startowy z instrukcją dla gracza*

![Ekran startowy](screenshots/start.png)

*Klasyczna rozgrywka i zbieranie punktów*

![Rozgrywka](screenshots/gra.png)

*Ekran końcowy z podsumowaniem wyniku*

![Ekran końcowy](screenshots/koniec.png)
