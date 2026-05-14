#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

struct kontakt
{
    char imie[100];
    char nazwisko[100];
    char numer[20];
    char grupa[100];
};

//struktura elementu listy dwukierunkowej
struct element
{
    struct element* poprzedni;    
    struct kontakt dane;
    struct element* nastepny;
};

void wyswietlMenu()
{
    printf("*********************************************************\n");
    printf("                  KSIAZKA TELEFONICZNA                   \n");
    printf("*********************************************************\n");
    printf("\n                    MENU          \n");
    printf("1. Dodaj kontakt                    \n");
    printf("2. Wyswietl liste kontaktow         \n");
    printf("3. Usun kontakt                     \n");
    printf("4. Posotruj liste kontaktow         \n");
    printf("5. Wyszukaj kontakt                 \n");
    printf("6. Wyczysc liste                    \n");
    printf("7. Exit                             \n");
    printf("Wybierz opcje (1-7): ");
}

void wyswietlMenuSortowanie()
{
    printf("*********************************************************\n");
    printf("                     SORTOWANIE                          \n");
    printf("*********************************************************\n");
    printf("\n                    MENU              \n");
    printf("1. Sortowanie kontaktow wedlug imienia  \n");
    printf("2. Sortowanie kontaktow wedlug nazwiska \n");
    printf("3. Sortowanie kontaktow wedlug grupy    \n");
    printf("Wybierz opcje (1-3): ");
}

void wyswietlMenuWyszukajKontakt()
{
    printf("*********************************************************\n");
    printf("                     WYSZUKAJ KONTAKT                    \n");
    printf("*********************************************************\n");
    printf("\n                    MENU                 \n");
    printf("1. Wyszukaj kontakt po imieniu i nazwisku  \n");
    printf("2. Wyszukaj kontakt po grupie              \n");
    printf("Wybierz opcje (1-2): ");
}


void wprowadzDaneKontaktu(struct kontakt* nowyKontakt)
{
    printf("Podaj dane kontaktu:\n");

    printf("Imie: ");
    scanf("%s", nowyKontakt->imie);

    printf("Nazwisko: ");
    scanf("%s", nowyKontakt->nazwisko);

    printf("Numer: ");
    scanf("%s", nowyKontakt->numer);

    printf("Grupa: ");
    scanf("%s", nowyKontakt->grupa);
}

void dodajNaKoniec(struct element** poczatek, struct kontakt tempKontakt)
{
        struct element* nowyElement = malloc(sizeof(struct element));

        nowyElement->poprzedni = *poczatek;
        nowyElement->dane = tempKontakt;
        nowyElement->nastepny = NULL;

        if (*poczatek != NULL)
        {
            nowyElement->poprzedni->nastepny = nowyElement;
        }
        *poczatek = nowyElement;
}

void dodajPosortowany(struct element** poczatek, struct element* temp, struct element* nowy, int flaga)
{
    if (flaga == 0)
    {
        //temp nie jest pierwszym elementem
        if (temp->poprzedni != NULL)
        {
            nowy->poprzedni = temp->poprzedni;
            temp->poprzedni->nastepny = nowy;
        }
        else
        {
            //temp jest pierwszym elementem, aktualizacja wskaznika
            *poczatek = nowy;
        }
        nowy->nastepny = temp;
        temp->poprzedni = nowy;
    }
    else 
    {
        nowy->poprzedni = temp;       
        temp->nastepny = nowy;
        nowy->nastepny = NULL;
    }
}

void dodajKontakt(struct element** poczatek, struct kontakt tempKontakt, int typSortowanie)
{
    int flaga = 0;
        struct element* nowy = (struct element*)malloc(sizeof(struct element));
        nowy->dane = tempKontakt;
        nowy->nastepny = NULL;
        nowy->poprzedni = NULL;

        struct element* temp = *poczatek;

        switch (typSortowanie)
        {
        case 0:
        {
            dodajNaKoniec(poczatek, tempKontakt);
        }
        break;
        case 1: // Sortowanie po imieniu
        {
            while (temp != NULL && _stricoll(temp->dane.imie, nowy->dane.imie) < 0)
            {
                if (temp->nastepny != NULL)
                {
                    temp = temp->nastepny;
                }
                else
                {
                    flaga = 1;
                    break;
                }
            }
            dodajPosortowany(poczatek, temp, nowy, flaga);
        }
            break;
        case 2: // Sortowanie po nazwisku
        {
            while (temp != NULL && _stricoll(temp->dane.nazwisko, nowy->dane.nazwisko) < 0)
            {
                if (temp->nastepny != NULL)
                {
                    temp = temp->nastepny;
                }
                else
                {
                    flaga = 1;
                    break;
                }
            }
            dodajPosortowany(poczatek, temp, nowy, flaga);
        }
            break;
        case 3: // Sortowanie po grupie
        {
            while (temp != NULL && _stricoll(temp->dane.grupa, nowy->dane.grupa) < 0)
            {
                if (temp->nastepny != NULL)
                {
                    temp = temp->nastepny;
                }
                else
                {
                    flaga = 1;
                    break;
                }
            }
            dodajPosortowany(poczatek, temp, nowy, flaga);
        }
            break;
        default:
            // Nieprawid³owy typ sortowania
            free(nowy);
            printf("Nieprawidlowy typ sortowania.\n");
            return;
        }
}

void wczytajListeKontaktow(struct element** poczatek, int typSortowanie)
{
    char nazwa[20];
    printf("Podaj nazwe pliku: ");
    scanf("%19s", nazwa);
    char buf[0x26]; // To ma przyj¹æ nazwê +csv
    // Do bufforu nastêpuje przypisanie pamiêci nazwa + 5 jednostek pamiêci na .csvEOF
    snprintf(buf, sizeof(nazwa) + 5, "%s.csv", nazwa);
    FILE* plik = fopen(buf, "r");
    if (plik == NULL)
    {
        printf("\nBlad otwarcia pliku.\n");
        return;
    }

    char linia[200];
    struct kontakt nowyKontakt;
    while (fgets(linia, sizeof(linia), plik) != NULL)
    {
        sscanf(linia, "%[^;];%[^;];%[^;];%[^\n]", nowyKontakt.imie, nowyKontakt.nazwisko, nowyKontakt.numer, nowyKontakt.grupa);
        dodajKontakt(poczatek, nowyKontakt, typSortowanie);
    }

    fclose(plik);
}

void wyswietlListe(struct element* poczatek)
{
    struct element* aktualny = poczatek;
    if (aktualny != NULL)
    {
        while (aktualny->poprzedni != NULL)
        {
            aktualny = aktualny->poprzedni;
        }
    }
    if (poczatek == NULL)
    {
    printf("Lista kontaktow jest pusta.\n");
    return;
    }

    printf("Lista kontaktow: \n");
    printf("\n");
    while (aktualny != NULL)
    {
        printf("Imie: %s\n", aktualny->dane.imie);
        printf("Nazwisko: %s\n", aktualny->dane.nazwisko);
        printf("Numer: %s\n", aktualny->dane.numer);
        printf("Grupa: %s\n", aktualny->dane.grupa);
        printf("\n");

        aktualny = aktualny->nastepny;
    }
}

void zamienElementy (struct element* a, struct element* b)
{
    struct element* nazwa = b->nastepny;
    if (a->poprzedni != NULL)
    {
    a->poprzedni->nastepny = b;
    }
    a->nastepny = b->nastepny;
    b->nastepny = a;
    if (nazwa != NULL)
    {
    nazwa->poprzedni = a;
    }
    b->poprzedni = a->poprzedni;
    a->poprzedni = b;
}

int sortowanie(struct element** poczatek)
{
    int wyswietlSortowanie = 0;
    struct element* temp = *poczatek;
    int zmienna = 1;

        wyswietlMenuSortowanie();
        while (scanf("%d", &wyswietlSortowanie) != 1)
        {
            printf("!!! BLAD !!!\nWybierz opcje (1-3): ");
            scanf("%*[^\n]");
            printf("\n");
        }
        switch (wyswietlSortowanie)
        {
        case 1: //sortowanie imie
        {
            printf("Sortowanie kontaktow wedlug imion: \n");
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            while (zmienna != 0)
            {
                zmienna = 0;
                while (temp != NULL && temp->nastepny != NULL)
                {
                    //porownanie elementow
                    if (_stricoll(temp->dane.imie, temp->nastepny->dane.imie) > 0)
                    {
                        zmienna = 1;
                        zamienElementy(temp, temp->nastepny);
                    }
                    temp = temp->nastepny;
                }
                temp = *poczatek;
                while (temp->poprzedni != NULL)
                {
                    temp = temp->poprzedni;
                }
            }
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            *poczatek = temp;
            wyswietlListe(*poczatek);
        }
        break;
        case 2:
        {
            printf("Sortowanie kontaktow wedlug nazwisk: \n");
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            while (zmienna != 0)
            {
                zmienna = 0;
                while (temp != NULL && temp->nastepny != NULL)
                {
                    if (_stricoll(temp->dane.nazwisko, temp->nastepny->dane.nazwisko) > 0)
                    {
                        zmienna = 1;
                        zamienElementy(temp, temp->nastepny);
                    }
                    temp = temp->nastepny;
                }
                temp = *poczatek;
                while (temp->poprzedni != NULL)
                {
                    temp = temp->poprzedni;
                }
            }
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            *poczatek = temp;
            wyswietlListe(*poczatek);
        }
        break;

        case 3: // sortowanie wd grupy
        {
            printf("Sortowanie kontaktow wedlug grupy: \n");
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            while (zmienna != 0)
            {
                zmienna = 0;
                while (temp != NULL && temp->nastepny != NULL)
                {
                    if (_stricoll(temp->dane.grupa, temp->nastepny->dane.grupa) > 0)
                    {
                        zmienna = 1;
                        zamienElementy(temp, temp->nastepny);
                    }
                    temp = temp->nastepny;
                }
                temp = *poczatek;
                while (temp->poprzedni != NULL)
                {
                    temp = temp->poprzedni;
                }
            }
            while (temp->poprzedni != NULL)
            {
                temp = temp->poprzedni;
            }
            *poczatek = temp;
            wyswietlListe(*poczatek);
        }
        break;
        default:
            printf("Nieprawidlowy wybor.\n");
            printf("\n");
            break;
        }
    return wyswietlSortowanie;
}

void toLowerCase(char* str)
{
    while (*str)
    {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

void wyszukajKontaktImieNazwisko(struct element** poczatek, char* tekst)
{
    toLowerCase(tekst);
    struct element* temp = *poczatek;
    while (temp->poprzedni != NULL)
    {
        temp = temp->poprzedni;
    }

    int znaleziono = 0;
    while (temp != NULL)
    {
        char tempImie[100], tempNazwisko[100];
        strcpy(tempImie, temp->dane.imie);
        strcpy(tempNazwisko, temp->dane.nazwisko);

        toLowerCase(tempImie);
        toLowerCase(tempNazwisko);

        char* imie = strstr(tempImie, tekst);
        char* nazwisko = strstr(tempNazwisko, tekst);
        // Wyszukiwanie w imieniu
        if (imie !=NULL || nazwisko != NULL)
        {
            znaleziono = 1;
            printf("Znaleziono kontakt:\n");
            printf("Imie: %s\n", temp->dane.imie);
            printf("Nazwisko: %s\n", temp->dane.nazwisko);
            printf("Numer: %s\n", temp->dane.numer);
            printf("Grupa: %s\n", temp->dane.grupa);
            printf("\n");
        }
        temp = temp->nastepny;
    }

    if (!znaleziono)
    {
        printf("Nie znaleziono kontaktu.\n");
    }
}

void wyszukajKontaktGrupa(struct element** poczatek, char* tekst)
{
    toLowerCase(tekst);
    struct element* temp = *poczatek;
    while (temp->poprzedni != NULL)
    {
        temp = temp->poprzedni;
    }
    int znaleziono = 0;
    while (temp != NULL)
    {
        char tempGrupa[100];
        strcpy(tempGrupa, temp->dane.grupa);
;
        toLowerCase(tempGrupa);

        char* grupa = strstr(temp->dane.grupa, tekst);
        // Wyszukiwanie w imieniu
        if (grupa != NULL)
        {
            znaleziono = 1;
            printf("Znaleziono kontakt:\n");
            printf("Imie: %s\n", temp->dane.imie);
            printf("Nazwisko: %s\n", temp->dane.nazwisko);
            printf("Numer: %s\n", temp->dane.numer);
            printf("Grupa: %s\n", temp->dane.grupa);
            printf("\n");
        }
        temp = temp->nastepny;
    }
    if (!znaleziono)
    {
        printf("Nie znaleziono kontaktu.\n");
    }
}

void wyszukajKontaktMenu(struct element** poczatek, char* tekst)
{
    int wyszukajKontakt = 0;

        wyswietlMenuWyszukajKontakt();
        while (scanf("%d", &wyszukajKontakt) != 1)
        {
            printf("!!! BLAD !!!\nWybierz opcje (1-3): ");
            scanf("%*[^\n]");
            printf("\n");
        }
        switch (wyszukajKontakt)
        {
        case 1: //sortowanie imie i nazwisko
        {
            printf("Wyszukaj po imieniu i nazwisku: \n");
            wyszukajKontaktImieNazwisko(&poczatek, tekst);
        }
        break;
        case 2:
        {
            printf("Wyszukaj kontaktu po grupie: \n"); 
            wyszukajKontaktGrupa(&poczatek, tekst);
        }
        break;
        case 3:
        {
            printf("Wróæ do menu");
            printf("\n");
        }
        default:
            printf("Nieprawidlowy wybor. Wybierz opcje od 1 do 2.\n");
            printf("\n");
            break;
        }
}

int wyszukajKontaktImieNazwiskoGrupa(struct element** poczatek, char* tekst, int* znaleziono)
{
    toLowerCase(tekst);
    struct element* temp = &(*poczatek);

    while (temp->poprzedni != NULL)
    {
        temp = temp->poprzedni;
    }

    *znaleziono = 0;
    while (temp != NULL)
    {
        char tempImie[100], tempNazwisko[100], tempGrupa[100];
        strcpy(tempImie, temp->dane.imie);
        strcpy(tempNazwisko, temp->dane.nazwisko);
        strcpy(tempGrupa, temp->dane.grupa);

        toLowerCase(tempImie);
        toLowerCase(tempNazwisko);
        toLowerCase(tempGrupa);

        char* imie = strstr(tempImie, tekst);
        char* nazwisko = strstr(tempNazwisko, tekst);
        char* grupa = strstr(temp->dane.grupa, tekst);

        // Wyszukiwanie w imieniu
        if (imie != NULL || nazwisko != NULL || grupa != NULL)
        {
            *znaleziono = 1;
            printf("Znaleziono kontakt:\n");
            printf("Imie: %s\n", temp->dane.imie);
            printf("Nazwisko: %s\n", temp->dane.nazwisko);
            printf("Numer: %s\n", temp->dane.numer);
            printf("Grupa: %s\n", temp->dane.grupa);
            printf("\n");
        }
        temp = temp->nastepny;


    }

    if (!(*znaleziono))
    {
        printf("Nie znaleziono kontaktu.\n");
    }
}

void usunKontakt(struct element** poczatek, char* tekst)
{
    int znaleziono = 0;
    wyszukajKontaktImieNazwiskoGrupa(*poczatek, tekst, &znaleziono);
    if (!znaleziono)
    {
        printf("Brak kontaktow\n");
        return; //brak kontaktów, wiêc wracamy do g³ównego menu
    }
    if (*poczatek == NULL)
    {
        printf("Lista kontaktow jest pusta.\n");
        return;
    }

    struct element* temp = *poczatek;

    printf("Podaj numer telefonu kontaktu do usuniecia: ");
    char numerTelefonu[100];
    scanf("%99s", numerTelefonu);

    while (temp->poprzedni != NULL && temp != NULL)
        temp = temp->poprzedni;
    
    while (temp != NULL)
    {
            // Tutaj porównujemy numer telefonu
            if (_stricoll(temp->dane.numer, numerTelefonu) == 0)
            {
                if (temp->poprzedni != NULL)
                    temp->poprzedni->nastepny = temp->nastepny;
                else
                    *poczatek = temp->nastepny;

                if (temp->nastepny != NULL)
                    temp->nastepny->poprzedni = temp->poprzedni;


                if (temp->nastepny == NULL)
                {
                    *poczatek = temp->poprzedni;
                }
                free(temp);
                printf("Kontakt usuniety.\n");
                return;
            }

            temp = temp->nastepny;
    }
    if (znaleziono == 1)
    {
        printf("Nie znaleziono kontaktu o podanym numerze telefonu.\n");
    }
    
}

void czyscListe(struct element** poczatek)
{
    struct element* obecny = *poczatek;
    struct element* nastepny;

    while (obecny != NULL)
    {
        nastepny = obecny->nastepny;
        free(obecny);
        obecny = nastepny;
    }
    *poczatek = NULL;
}

int main()
{
    setlocale(LC_ALL, "polish_poland");
    int wybor = 0;
    int wyborMenu = 0;
    int typSortowanie = 0;

    struct element* poczatek = NULL;

    do
    {
        wyswietlMenu();
        while (scanf("%d", &wyborMenu) != 1)
        {
            printf("!!! BLAD !!!\nWybierz opcje (1-7): ");
            scanf("%*[^\n]");
            printf("\n");
        }

            switch (wyborMenu)
            {
            case 1: // dodaj kontakt
                printf("Czy chcesz: \n");
                do
                {
                    printf("dodac kontakt wpisujac dane: 1.\nwczytac liste kontaktow z pliku csv: 2 \n");

                    while (scanf("%d", &wybor) != 1)
                    {
                        printf("!!! BLAD !!!\nWybierz opcje 1 lub 2");
                        scanf("%*[^\n]");
                    }
                    if (!(wybor == 1 || wybor == 2))
                        printf("\nBLAD Sproboj ponownie\n");

                    if (wybor == 1)
                    {
                        struct kontakt tempKontakt;
                        wprowadzDaneKontaktu(&tempKontakt);
                        dodajKontakt(&poczatek, tempKontakt, typSortowanie);
                    }
                    if (wybor == 2)
                    {
                        wczytajListeKontaktow(&poczatek, typSortowanie);
                    }
                } while (!(wybor == 1 || wybor == 2));
                break;
            case 2: //wyswietl liste kontaktow  
                printf("\n");
                if (poczatek == NULL)
                {
                    printf("Lista kontaktow jest pusta.\n");
                }
                else
                {
                    wyswietlListe(poczatek);
                }
                printf("\n");
                break;

            case 3: //usuwanie
                if (poczatek == NULL)
                {
                    printf("Lista kontaktow jest pusta.\n");
                }
                else
                {
                    printf("\n");
                    char tekst[100];
                    printf("Podaj fragment do wyszukania: ");
                    scanf("%s", tekst);
                    usunKontakt(&poczatek, tekst);
                }
                break;
            case 4: // sortowanie listy 
                if (poczatek == NULL)
                {
                    printf("Lista kontaktow jest pusta.\n");
                }
                else
                typSortowanie = sortowanie(&poczatek);
              break;
            case 5: // wyszukaj kontaktu
            {
                if (poczatek == NULL)
                {
                    printf("Lista kontaktow jest pusta.\n");
                }
                else
                {
                    char tekst[100];
                    printf("Podaj fragment do wyszukania: ");
                    scanf("%s", tekst);
                    wyszukajKontaktMenu(&poczatek, tekst);
                }
            }
            break;
            case 6: // czysc liste
                printf("\nczyszczenie listy\n");
                czyscListe(&poczatek);
                break;
            case 7: // Exit
                printf("\nExit\n");
                czyscListe(&poczatek);
                break;
            default:
                printf("Nieprawidlowy wybor. Wybierz opcje od 1 do 7.\n");
                printf("\n");
                break;
            }
    } while (wyborMenu != 7);

    czyscListe(&poczatek);
}
