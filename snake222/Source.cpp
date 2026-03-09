#include <allegro5/allegro.h>                // Biblioteka Allegro 5
#include <allegro5/allegro_primitives.h>     // Rozszerzenie Allegro 5 do rysowania
#include <stdio.h>                           // Standardowe operacje wejœcia/wyjœcia
#include <stdlib.h>                          // Standardowe funkcje biblioteki C
#include <time.h>                            // Operacje dotycz¹ce czasu
#include <allegro5/allegro_color.h>          // Rozszerzenie Allegro 5 do obs³ugi kolorów
#include <allegro5/allegro_font.h>           // Rozszerzenie Allegro 5 do obs³ugi czcionek
#include <allegro5/allegro_ttf.h>            // Rozszerzenie Allegro 5 do obs³ugi TrueType fonts
#include <allegro5/allegro_image.h>          // Rozszerzenie Allegro 5 do obs³ugi obrazów

#define SZEROKOSC 30                         // Szerokoœæ planszy
#define DLUGOSC 30                           // D³ugoœæ planszy
#define ROZMIAR_KWADRATU 20                  // Rozmiar pojedynczego kwadratu na planszy

typedef struct {
    int x;
    int y;
} cialo;                                    // Struktura do przechowywania segmentów cia³a wê¿a

int Xowoc, Yowoc, punkty, kierunek;           // Wspó³rzêdne owocu(X,Y), punkty, kierunek ruchu wê¿a
int koniec = 0;                              // Flaga oznaczaj¹ca koniec gry
int pauza = 0;                               // Flaga oznaczaj¹ca pauzê w grze
cialo waz[100];                              // Tablica segmentów cia³a wê¿a
int dlugoscWeza = 1;                         // Aktualna d³ugoœæ wê¿a

ALLEGRO_DISPLAY* display = NULL;              // Zmienna na okno aplikacji
ALLEGRO_EVENT_QUEUE* event_queue = NULL;      // Kolejka zdarzeñ Allegro
ALLEGRO_TIMER* timer = NULL;                  // Timer Allegro

ALLEGRO_BITMAP* bitmapCialo = NULL;           // Bitmapa reprezentuj¹ca cia³o wê¿a
ALLEGRO_BITMAP* bitmapJedzenie = NULL;        // Bitmapa reprezentuj¹ca owoc
ALLEGRO_BITMAP* bitmapGlowaGora = NULL;       // Bitmapa reprezentuj¹ca g³owê wê¿a 
ALLEGRO_BITMAP* bitmapGlowaDol = NULL;        // Bitmapa reprezentuj¹ca g³owê wê¿a 
ALLEGRO_BITMAP* bitmapGlowaPrawo = NULL;      // Bitmapa reprezentuj¹ca g³owê wê¿a 
ALLEGRO_BITMAP* bitmapGlowaLewo = NULL;       // Bitmapa reprezentuj¹ca g³owê wê¿a 

void LoadBitmaps() {
    bitmapCialo = al_load_bitmap("cialo.bmp");        // Wczytanie bitmapy dla cia³a wê¿a
    bitmapJedzenie = al_load_bitmap("jedzenie.bmp");  // Wczytanie bitmapy dla owocu
    bitmapGlowaGora = al_load_bitmap("glowa_gora.bmp");   // Wczytanie bitmapy dla g³owy wê¿a 
    bitmapGlowaDol = al_load_bitmap("glowa_dol.bmp");     // Wczytanie bitmapy dla g³owy wê¿a 
    bitmapGlowaPrawo = al_load_bitmap("glowa_prawo.bmp"); // Wczytanie bitmapy dla g³owy wê¿a 
    bitmapGlowaLewo = al_load_bitmap("glowa_lewo.bmp");   // Wczytanie bitmapy dla g³owy wê¿a
}

void UnloadBitmaps() {
    al_destroy_bitmap(bitmapCialo);         // Zwolnienie bitmapy dla cia³a wê¿a
    al_destroy_bitmap(bitmapJedzenie);      // Zwolnienie bitmapy dla owocu
    al_destroy_bitmap(bitmapGlowaGora);     // Zwolnienie bitmapy dla g³owy wê¿a 
    al_destroy_bitmap(bitmapGlowaDol);      // Zwolnienie bitmapy dla g³owy wê¿a 
    al_destroy_bitmap(bitmapGlowaPrawo);    // Zwolnienie bitmapy dla g³owy wê¿a 
    al_destroy_bitmap(bitmapGlowaLewo);     // Zwolnienie bitmapy dla g³owy wê¿a 
}

void Start() {
    srand(time(NULL));                 // Inicjalizacja generatora liczb losowych na podstawie czasu
    waz[0].x = SZEROKOSC / 2;         // Pozycja startowa g³owy wê¿a 
    waz[0].y = DLUGOSC / 2;
    do {
        Xowoc = rand() % SZEROKOSC;         // Losowanie pozycji owocu na planszy
    } while (Xowoc == 0 || Xowoc == SZEROKOSC - 1);  // Ponowne losowanie pozycji owocu, jeœli znajduje siê on na krawêdzi planszy
    do {
        Yowoc = rand() % DLUGOSC;            // Losowanie pozycji owocu na planszy
    } while (Yowoc == 0 || Yowoc == DLUGOSC - 1);// Ponowne losowanie pozycji owocu, jeœli znajduje siê on na krawêdzi planszy
    punkty = 0;                             // Ustawienie punktów na 0 na pocz¹tku gry
}

void Szkic() {// Rysowanie elementów gry
    al_clear_to_color(al_map_rgb(0, 0, 0));  // Wyczyszczenie ekranu do koloru czarnego

    // Rysowanie krawêdzi planszy
    for (int i = 0; i < DLUGOSC; i++) {   //Przechodzenie przez wszystkie wiersze  planszy
        for (int j = 0; j < SZEROKOSC; j++) { //Przechodzenie przez wszystkie kolumny planszy
            if (i == 0 || i == DLUGOSC - 1 || j == 0 || j == SZEROKOSC - 1) {  //Sprawdzenie czy sprawdzania pozycja jest na krawêdzi planszy
                al_draw_filled_rectangle(j * ROZMIAR_KWADRATU, i * ROZMIAR_KWADRATU,
                    (j + 1) * ROZMIAR_KWADRATU, (i + 1) * ROZMIAR_KWADRATU,
                    al_map_rgb(0, 0, 255));  // Narysowanie niebieskiego kwadratu dla krawêdzi
            }
        }
    }

    // Rysowanie cia³a wê¿a
    for (int i = 0; i < dlugoscWeza; i++) {
        al_draw_bitmap(bitmapCialo, waz[i].x * ROZMIAR_KWADRATU, waz[i].y * ROZMIAR_KWADRATU, 0);
    }

    // Rysowanie g³owy wê¿a w zale¿noœci od kierunku
    switch (kierunek) {
    case 1:// Jeœli w¹¿ porusza siê w górê
        al_draw_bitmap(bitmapGlowaGora, waz[0].x * ROZMIAR_KWADRATU, waz[0].y * ROZMIAR_KWADRATU, 0);
        break;
    case 3:// Jeœli w¹¿ porusza siê w dó³
        al_draw_bitmap(bitmapGlowaDol, waz[0].x * ROZMIAR_KWADRATU, waz[0].y * ROZMIAR_KWADRATU, 0);
        break;
    case 4:// Jeœli w¹¿ porusza siê w lewo
        al_draw_bitmap(bitmapGlowaLewo, waz[0].x * ROZMIAR_KWADRATU, waz[0].y * ROZMIAR_KWADRATU, 0);
        break;
    case 2:// Jeœli w¹¿ porusza siê w prawo
        al_draw_bitmap(bitmapGlowaPrawo, waz[0].x * ROZMIAR_KWADRATU, waz[0].y * ROZMIAR_KWADRATU, 0);
        break;
    default:   // gdy kierunek nie nale¿y do ¿adengo z wy¿ej wymienionych przypadków
        break;
    }

    // Rysowanie owocu
    al_draw_bitmap(bitmapJedzenie, Xowoc * ROZMIAR_KWADRATU, Yowoc * ROZMIAR_KWADRATU, 0);

    al_flip_display();  // Prze³¹czenie buforów, aby odœwie¿yæ ekran
}


void Sterowanie() {// Obs³uga sterowania
    al_rest(0.1); // Wstrzymuje program na 0.1 sekundy

    ALLEGRO_EVENT event;
    while (al_get_next_event(event_queue, &event)) { // Pobieranie nastêpnego zdarzenia z kolejki
        if (event.type == ALLEGRO_EVENT_KEY_DOWN) { // Sprawdzenie, czy naciœniêto klawisz
            switch (event.keyboard.keycode) { // Sprawdzenie kodu naciœniêtego klawisza
            case ALLEGRO_KEY_W:
                if (kierunek != 3) // poruszanie w górê, zablokowane jeœli w¹¿ porusza³ sie wczesniej w dó³
                    kierunek = 1;
                break;
            case ALLEGRO_KEY_S:
                if (kierunek != 1) // poruszanie w dó³, zablokowane jeœli w¹¿ porusza³ sie wczesniej w górê
                    kierunek = 3;
                break;
            case ALLEGRO_KEY_A:
                if (kierunek != 2) // poruszanie w lewo, zablokowane jeœli w¹¿ porusza³ sie wczesniej w prawo
                    kierunek = 4;
                break;
            case ALLEGRO_KEY_D:
                if (kierunek != 4) // poruszanie w prawo, zablokowane jeœli w¹¿ porusza³ sie wczesniej w lewo
                    kierunek = 2;
                break;
            case ALLEGRO_KEY_K: // zakonczenie gry
                koniec = 1;// Ustawienie flagi koñca gry(1 to zakonczenie gry)
                break;
            case ALLEGRO_KEY_P: // zatrzymanie/wznowienie gry
                pauza = !pauza;
                break;
            }
        }
    }
}

void Warunki() { // Sprawdzanie warunków gry
    if (pauza == 1) { // Sprawdzenie czy gra jest w trybie pauzy
        return; // Powrót jeœli gra jest w trybie pauzy
    }

    // Poprzednia pozycja g³owy
    int poprzednia_x = waz[0].x;  // Zapamiêtanie poprzedniej pozycji g³owy we¿a (x)
    int poprzednia_y = waz[0].y; // Zapamiêtanie poprzedniej pozycji g³owy we¿a (y)

    switch (kierunek) { // Okreœlenie kierunku ruchu g³owy wê¿a
    case 1:
        waz[0].y--; // poruszanie w górê
        break;
    case 3:
        waz[0].y++; // poruszanie w dó³
        break;
    case 4:
        waz[0].x--; // poruszanie w lewo
        break;
    case 2:
        waz[0].x++; // poruszanie w prawo
        break;
    default:// gdy kierunek nie nale¿y do ¿adengo z wy¿ej wymienionych przypadków
        break;
    }

    // Zakoñczenie gry przy uderzeniu w œcianê
    if (waz[0].x == 0 || waz[0].x == SZEROKOSC - 1 || waz[0].y == 0 || waz[0].y == DLUGOSC - 1) {
        koniec = 1;// Ustawienie flagi koñca gry
    }

    // Po zjedzeniu owocu dodanie punktów, wylosowanie nowego owocu i zwiêkszenie d³ugoœci wê¿a
    if (waz[0].x == Xowoc && waz[0].y == Yowoc) { //sprawdzenie czy g³owa wê¿a jest w tym samym miejscu co owoc
        punkty += 10;  //dodanie punktów
        dlugoscWeza++;  //zwiêkszenie d³ugoœci wê¿a

        do {
            Xowoc = rand() % SZEROKOSC; // Losowanie nowej pozycji X owocu
        } while (Xowoc == 0 || Xowoc == SZEROKOSC - 1);// Ponowne losowanie pozycji owoca, jeœli znajduje siê on na krawêdzi planszy
        do {
            Yowoc = rand() % DLUGOSC; // Losowanie nowej pozycji Y owocu
        } while (Yowoc == 0 || Yowoc == DLUGOSC - 1);// Ponowne losowanie pozycji owoca, jeœli znajduje siê on na krawêdzi planszy
    }

    // W¹¿ zjadaj¹cy samego siebie koñczy grê
    for (int i = 1; i < dlugoscWeza; i++) {
        if (waz[0].x == waz[i].x && waz[0].y == waz[i].y) {// Sprawdzenie czy g³owa wê¿a znajduje siê w tym samym miejscu co fragment jego cia³a
            koniec = 1;// Ustawienie flagi koñca gry
            break;
        }
    }

    // Przesuwanie pozycji cia³a wê¿a
    for (int i = dlugoscWeza - 1; i > 0; i--) {
        waz[i].x = waz[i - 1].x; // Przypisanie poprzedniej pozycji X elementu cia³a wê¿a
        waz[i].y = waz[i - 1].y; // Przypisanie poprzedniej pozycji Y elementu cia³a wê¿a
    }

    // Zmiana cia³a wê¿a (1) na poprzedni¹ pozycjê g³owy
    if (dlugoscWeza > 1) {
        waz[1].x = poprzednia_x; // Przypisanie poprzedniej pozycji X cia³a wê¿a
        waz[1].y = poprzednia_y; // Przypisanie poprzedniej pozycji Y cia³a wê¿a
    }
}


int main() {
    al_init(); // Inicjalizacja biblioteki Allegro
    al_install_keyboard(); // Instalacja obs³ugi klawiatury
    al_init_primitives_addon(); // Inicjalizacja dodatku do rysowania podstawowych kszta³tów
    al_init_font_addon(); // Inicjalizacja dodatku do obs³ugi czcionek
    al_init_image_addon(); // Inicjalizacja dodatku do obs³ugi obrazków

    display = al_create_display(SZEROKOSC * ROZMIAR_KWADRATU, DLUGOSC * ROZMIAR_KWADRATU); // Utworzenie okna o okreœlonych wymiarach
    event_queue = al_create_event_queue(); // Utworzenie kolejki zdarzeñ
    timer = al_create_timer(0.1); // Utworzenie timera

    ALLEGRO_FONT* font = al_create_builtin_font(); // Utworzenie wbudowanej czcionki

    al_register_event_source(event_queue, al_get_display_event_source(display)); // Rejestracja Ÿród³a zdarzeñ dla okna
    al_register_event_source(event_queue, al_get_timer_event_source(timer)); // Rejestracja Ÿród³a zdarzeñ dla timera
    al_register_event_source(event_queue, al_get_keyboard_event_source()); // Rejestracja Ÿród³a zdarzeñ dla klawiatury

    al_start_timer(timer); // Uruchomienie timera

    LoadBitmaps(); // Wczytanie bitmap do pamiêci

    int menu = 1; // Zmienna steruj¹ca menu g³ównym
    while (menu == 1) { // Pêtla obs³uguj¹ca menu g³ówne
        al_clear_to_color(al_map_rgb(0, 0, 0)); // Wyczyszczenie ekranu na czarno
        // Wyœwietlenie instrukcji 
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 250, ALLEGRO_ALIGN_CENTER, "INSTRUKCJA DO GRY");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 220, ALLEGRO_ALIGN_CENTER, "STEROWANIE:");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 190, ALLEGRO_ALIGN_CENTER, "W-GORA");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 170, ALLEGRO_ALIGN_CENTER, "S-DOL ");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 150, ALLEGRO_ALIGN_CENTER, "A-LEWO ");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 130, ALLEGRO_ALIGN_CENTER, "D-PRAWO");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 110, ALLEGRO_ALIGN_CENTER, "K-ZAKONCZENIE GRY");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 90, ALLEGRO_ALIGN_CENTER, "P-PAUZA/WZNOWIENIE GRY");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 70, ALLEGRO_ALIGN_CENTER, "START GRY - NACISIJ DOWOLNY KLAWISZ");
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 50, ALLEGRO_ALIGN_CENTER, "WYJDZ - Escape");
        al_flip_display(); // Prze³¹czenie buforu ekranu

        ALLEGRO_EVENT event;
        al_wait_for_event(event_queue, &event); // Oczekiwanie na zdarzenie

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) { // Obs³uga naciœniêcia klawisza
            if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                UnloadBitmaps(); // Zwolnienie za³adowanych bitmap
                al_destroy_display(display); // Zniszczenie okna
                al_destroy_event_queue(event_queue); // Zniszczenie kolejki zdarzeñ
                al_destroy_timer(timer); // Zniszczenie timera
                return 0; // Wyjœcie z programu
            }
            else {
                menu = 0; // Rozpoczêcie gry
            }
        }
    }

    Start(); // Rozpoczêcie gry

    while (koniec == 0) { // Pêtla gry 
        Szkic(); // Rysowanie elementów gry
        Sterowanie(); // Obs³uga sterowania
        Warunki(); // Sprawdzanie warunków gry
    }

    // Ekran koñcowy gry
    while (koniec == 1) {
        al_clear_to_color(al_map_rgb(0, 0, 0)); // Wyczyszczenie ekranu na czarno
        al_draw_textf(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2 - 50, ALLEGRO_ALIGN_CENTER, "ZDOBYLES %d punktow", punkty); // Wyœwietlenie liczby zdobytych punktów
        al_draw_text(font, al_map_rgb(255, 255, 255), SZEROKOSC * ROZMIAR_KWADRATU / 2, DLUGOSC * ROZMIAR_KWADRATU / 2, ALLEGRO_ALIGN_CENTER, "NACISIJ DOWOLNY KLAWISZ ABY WYJSC."); // Instrukcja wyjœcia
        al_flip_display(); // Prze³¹czenie bufora ekranu

        ALLEGRO_EVENT event;
        al_wait_for_event(event_queue, &event); // Oczekiwanie na zdarzenie

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) { // Obs³uga naciœniêcia klawisza
            UnloadBitmaps(); // Zwolnienie za³adowanych bitmap
            al_destroy_display(display); // Zniszczenie okna
            al_destroy_event_queue(event_queue); // Zniszczenie kolejki zdarzeñ
            al_destroy_timer(timer); // Zniszczenie timera
            return 0; // Wyjœcie z programu
        }
    }
}