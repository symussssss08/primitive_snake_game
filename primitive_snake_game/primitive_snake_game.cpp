

#include <iostream>
#include <conio.h>
#include <Windows.h>

using namespace std; 

const int szerokosc = 40; 
const int wysokosc = 25; 

enum Kierunek {STOP = 0, LEWO, PRAWO, GORA, DOL };

struct Segment
{
    int x;
    int y;
    Segment* next;
};

Segment* glowa = nullptr; 
bool koniecGry = false; 
int owocX = 5; 
int owocY = 5; 
int przeszkodaX = 12; 
int przeszkodaY = 6; 
int wynik = 0; 
Kierunek kierunek = STOP; 

void dodajGlowe(int x, int y)
{
    Segment* nowy = new Segment; 
    nowy->x = x; 
    nowy->y = y; 
    nowy->next = glowa;
    glowa = nowy; 
}

void usunOgon()
{
    if(glowa == nullptr || glowa->next == nullptr) return; 
    Segment* obecny = glowa; 

    while (obecny->next->next != nullptr)
    {
        obecny = obecny->next; 
    }
    delete obecny->next; 
    obecny->next = nullptr; 
}
void wyczyscListe()
{
    while (glowa != nullptr)
    {
        Segment* temp = glowa; 
        glowa = glowa->next; 
        delete temp;
    }
     
}
bool czyJestOgon(int x, int y)
{
    if(glowa == nullptr) return false; 

    Segment* obecny = glowa->next; 
    while (obecny != nullptr)
    {
        if(obecny->x == x && obecny->y == y) return true; 
        obecny = obecny->next;
    }
    return false; 
}


void konsola()
{
    COORD kursor = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), kursor);

    for(int i = 0; i < szerokosc + 2; i++) cout << "#";
    cout << endl; 

    for (int y = 0; y < wysokosc; y++)
    {
        cout << "#";
        for (int x = 0; x < szerokosc; x++)
        {
            if (x == glowa->x && y == glowa->y)
            {
                cout << "O";
            }
            else if (czyJestOgon(x, y))
            {
                cout << "o";
            }
            else if (x == owocX && y == owocY)
            {
                cout << "*";
            }
            else if (x == przeszkodaX && y == przeszkodaY)
            {
                cout << "X";
            }
            else
            {
                cout << " ";
            }
        }
        cout << "#" << endl; 
    }
    for (int i = 0; i < szerokosc + 2; i++) cout << "#";
    cout << endl; 

    cout << "Wynik: " << wynik << "| Sterowanie: W A S D | Wyjscie: X" << endl; 
    cout << "(*) Owoc (+1 dlugosc, +10 pkt) | (X) Przeszkoda (-1 dlugosc, -5 pkt)" << endl; 
}
void sterowanie()
{
    if (_kbhit())
    {
        switch (_getch())
        {
        case 'a': case 'A': kierunek = LEWO; 
            break; 
        case 'd': case 'D': kierunek = PRAWO;
            break; 
        case 's': case 'S': kierunek = DOL; 
            break; 
        case 'w': case 'W': kierunek = GORA; 
            break; 
        case 'x': case 'X': koniecGry = true; break; 
        }
    }
}

void zasady()
{
    if(kierunek == STOP) return; 

    int nowyX = glowa->x; 
    int nowyY = glowa->y;

    switch (kierunek)
    {
    case LEWO: 
        nowyX--; 
        break; 
    case PRAWO:
        nowyX++;
        break; 
    case GORA:
        nowyY--;
        break; 
    case DOL:
        nowyY++;
        break; 
    default:
        break; 
    }

    if (nowyX < 0 || nowyX >= szerokosc || nowyY < 0 || nowyY >= wysokosc)
    {
        koniecGry = true; 
        return;
    }
    if (czyJestOgon(nowyX, nowyY))
    {
        koniecGry = true; 
        return; 
    }
    if (nowyX == owocX && nowyY == owocY)
    {
        dodajGlowe(nowyX, nowyY);
        wynik += 10; 
        owocX = rand() % szerokosc;
        owocY = rand() % wysokosc; 
    }
    else
    {
        int popX = nowyX;
        int popY = nowyY; 
        Segment* obecny = glowa; 

        while (obecny != nullptr)
        {
            int tempX = obecny->x; 
            int tempY = obecny->y; 

            obecny->x = popX; 
            obecny->y = popY; 

            popX = tempX; 
            popY = tempY; 

            obecny = obecny->next; 

        }
    }
    if (nowyX == przeszkodaX && nowyY == przeszkodaY)
    {
        wynik -=5;
        przeszkodaX = rand() % szerokosc; 
        przeszkodaY = rand() % wysokosc; 

        if (glowa->next == nullptr)
        {
            koniecGry = true; 
        }
        else
        {
            usunOgon(); 
        }
    }
}

void resetujGre()
{
    wyczyscListe(); 
    koniecGry = false; 
    dodajGlowe(szerokosc / 2, wysokosc / 2);
    owocX = rand() % szerokosc; 
    owocY = rand() % wysokosc; 
    przeszkodaX = rand() % szerokosc;
    przeszkodaY = rand() % wysokosc; 
    wynik = 0; 
    kierunek = STOP; 
    
}


int main()
{
    char decyzja; 
    
    do
    {
        resetujGre();
        system("cls");
        while (!koniecGry)
        {
            konsola();
            sterowanie();
            zasady();
            Sleep(150);
        }

        cout << "Koniec gry! twoj wynik: " << wynik << endl;
        cout << "Nacisnij R (lub dowolny klawisz), aby zagrac ponownie lub Q aby zakonczyc" << endl;

        decyzja = _getch();

    }while (decyzja != 'q' && decyzja != 'Q');

    wyczyscListe(); 
    return 0; 

}

