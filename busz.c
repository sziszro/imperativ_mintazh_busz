#include "busz.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

void print_menu() {
    printf("1) Térkép\n");
    printf("2) Lista\n");
    printf("3) Új megálló\n");
    printf("4) Megálló törlése\n");
    printf("5) Mentés\n");
    printf("6) Betöltés fájlból\n");
    printf("7) \n");
    printf("8) Kilepes\n");

}
//1. feladat-----------------
void show_map(Megallok* megallok){
    if (0 == megallok->db)
    {
        fprintf(stderr,"A terkep hasznalatahoz eloszor vegyel fel megallokat\n");
        return;
    }
    else{
        char terkep[MAPSIZE * MAPSIZE];// terkep tomb lefoglalasa es feltoltes szokozokkel
        for (int i = 0; i < MAPSIZE; i++){
            for (int j = 0; j < MAPSIZE; j++){
                terkep[i*MAPSIZE+j] = ' ';
            }
        }
        for (int i = 0; i < megallok->db; i++){     //a megkapott koordinatak alapjan beirja a megallok helyet
            terkep[(megallok->lista[i].y-1) * MAPSIZE + (megallok->lista[i].x-1)] = 'B';
        }
        //fejlec kiiras
        for (int sor = 0; sor <= MAPSIZE; sor++)
        {
            if (0 == sor){printf("  ");}
            else {printf("%i ",sor);}
            if(sor == MAPSIZE){printf("\n");}
        }

        // sor betujele majd a megfelelo helyek kiirasa
        for (int sor = 0; sor < MAPSIZE; sor++){
            for(int oszlop = 1; oszlop <= MAPSIZE; oszlop++){
                if (1 == oszlop){printf("%c ",'a'+ sor);}
                if ('B' == terkep[sor*MAPSIZE+oszlop-1]){
                    printf("%c ",terkep[sor*MAPSIZE+oszlop-1]);
                }
                else{
                    printf("  ");
                }
                if (MAPSIZE == oszlop) {printf("\n");}
            }
        }
    }


}
// 2. feladat--------------------
void print_bus_stop(Megallok* megallok){
    if (0 == megallok->db){fprintf(stderr,"Nincsen megjelenitheto megallo.\n");return;}
    else{
        for(int i = 0; i < megallok->db; i++){
            printf("%i. %s (%i, %i)\n",i+1,megallok->lista[i].nev, megallok->lista[i].x, megallok->lista[i].y);
        }
    }
}
//bentmaradt enterek/karakterek tisztitasara - foleg rossz scanf-ek utan
void clear_puffer(){
    int szemet = getchar();
    while ('\n' != szemet && EOF != szemet){
        szemet = getchar();
    }
}

//fajlnev bekeres --- kodismetles miatt kellett at kene irnom altalanosabbra es egy uzenet* hozzaadni parameterkent hogy create_bus stopnal is tudjam hasznalni
bool fajlnev_bekeres(char* be_fajlnev, int meret){ 
    int hossz;
    printf("Add meg a fajl nevet!\n");
    clear_puffer();
    if (NULL == fgets(be_fajlnev,meret,stdin)) {fprintf(stderr,"Nem sikerult beolvasni.\n");return false;}
        else
        {
            hossz = strlen(be_fajlnev);
            if (hossz > 0)
            {
                if ('\n' == be_fajlnev[hossz - 1])
                {
                    be_fajlnev[hossz - 1] = '\0';
                    hossz -= 1;
                }
            }
        }
    if(0 == hossz){fprintf(stderr,"A szoveg tul rovid.\n"); return false;}
    return true;
}

//3. feladat--------------------
void create_bus_stop(Megallok* megallok){
    clear_puffer();
    //deklaracio
    char temp_nev[NAMESIZE];
    bool hiba = false;
    int x,y;
    int hossz;
    //ellenorzott beolvasas
    do {
        printf("Add meg az uj megallo nevet!\n");
        if (NULL == fgets(temp_nev,NAMESIZE,stdin)) {fprintf(stderr,"Nem sikerult beolvasni.\n");return;}
        else
        {
            hossz = strlen(temp_nev);
            if (hossz > 0)
            {
                if ('\n' == temp_nev[hossz - 1])
                {
                    temp_nev[hossz - 1] = '\0';
                    hossz -= 1;
                }
            }
        }
        if(0 == hossz){fprintf(stderr,"A szoveg tul rovid.\n"); hiba=true;}
        else{hiba=false;}
    } while(hiba);
    //beolvasott nev egy pointerbe kerul -- ezt meg at kell neznem -> igazabol csak lecsokkentem a megfelelo mereture
    char* nev = malloc(hossz + 1);
    if (NULL == nev){fprintf(stderr,"Memoria allokacio sikertelen.\n");return;}
    else
    {
        strcpy(nev,temp_nev);
    }
    //x bekerese ezt kiszervezhetnem kulon fuggvenybe
    do {
        printf("Add meg a megallo koordinatait!\n");
        printf("x: ");
        if(scanf("%d",&x) != 1){fprintf(stderr,"Szamokat adj meg!\n");
            clear_puffer();
            hiba=true;}
        else if(x < 1 || x > MAPSIZE){fprintf(stderr,"A terkep meretenek megfelelo szamot adj meg!\n");hiba=true;}
        else{hiba = false;}
    } while (hiba);

    //y bekerese
    do {
        printf("y: ");
        if(scanf("%d",&y) != 1){fprintf(stderr,"Szamokat adj meg!\n");
            clear_puffer();
            hiba=true;}
        else if(y < 1 || y > MAPSIZE){fprintf(stderr,"A terkep meretenek megfelelo szamot adj meg!\n");hiba=true;}
        else{hiba = false;}
    } while (hiba);

    // Mivel uj adat lett bekerve, ezert bovitem a memoriat
    Buszmegallo* temp = realloc(megallok->lista,(megallok->db + 1) * sizeof(Buszmegallo) );
    if (NULL == temp){fprintf(stderr,"Nem sikerult az ujraallokalas\n");free(nev);return;}
    else{
        megallok->lista = temp;
        megallok->db++;
        megallok->lista[megallok->db-1].nev = nev;
        megallok->lista[megallok->db-1].x = x;
        megallok->lista[megallok->db-1].y = y;
    }
}

//ez foleg hibaellenorzesre van, hogy a felhasznalo kepes volt-e olyan sorszamot mondani, ami letezik
//bekeri egy megallo sorszamat es visszaadja
int select_bus_stop(Megallok* megallok){
    int sorszam;
    printf("Add meg egy megallo sorszamat!\n");
    if (1 != scanf("%d",&sorszam)){ fprintf(stderr,"Egy darab szamot adj meg!\n");clear_puffer();return -1;}
    if (sorszam < 1 || sorszam > megallok->db){ fprintf(stderr,"Ervenyes sorszamot adj meg!\n");return -1;}
    return (sorszam - 1);
}

//4. feladat--------------------
void delete_bus_stop(Megallok* megallok){
    if (0 == megallok->db){fprintf(stderr,"Nincsen megjelenitheto megallo.\n");return;} // ezt a print_bus is tudja de nem akarom feleslegesen meghivni

    print_bus_stop(megallok);
    int sorszam = select_bus_stop(megallok);

    if (-1 == sorszam){fprintf(stderr,"Sikertelen valasztas!\n");return;}
    //eloszor fel kell szabaditani a torlendo elem nevet
    free(megallok->lista[sorszam].nev);
    for(int i = sorszam; i < megallok->db-1; i++){
        megallok->lista[i] = megallok->lista[i+1]; // az adatokat 1-gyel balra csusztatjuk
    }
    megallok->db--;
    if(0 == megallok->db){free(megallok->lista);megallok->lista = NULL;return;} // ha 0 adatunk maradt felszabaditjuk a foglalt memoriat
    else{
        Buszmegallo* temp = realloc(megallok->lista,(megallok->db) * sizeof(Buszmegallo) ); // kulonben csokkentjuk a meretet 1-gyel kisebbre
        if (NULL == temp){fprintf(stderr,"Nem sikerult az ujraallokalas\n");return;}
        else{ megallok->lista = temp;}
    }
    return;
}
//ez kodismetles elkerulese miatt kellett + konnyebb is
void clear_memory(Megallok* megallok){
    for(int i = 0; i < megallok->db; i++){
        free(megallok->lista[i].nev);
    }
    free(megallok->lista);
    megallok->lista = NULL;
    megallok->db = 0;
    return;
}
//5. feladat-------------
void save_list(Megallok* megallok){
    if(0 == megallok->db){fprintf(stderr,"Nincsen mentheto adat\n");return;}

    //fajlnev bekerest kiszerveztem fuggvenybe
    char be_fajlnev[NAMESIZE];
    if(!fajlnev_bekeres(be_fajlnev, NAMESIZE)){fprintf(stderr,"Hibas fajlnev!\n");return;}

    FILE *fp = fopen(be_fajlnev,"w");

    if (NULL == fp){fprintf(stderr,"Sikertelen fajlmegnyitas.\n");return;}
    for (int i = 0; i < megallok->db; i++){
        fprintf(fp,"%s\n%d %d\n",megallok->lista[i].nev,megallok->lista[i].x,megallok->lista[i].y);
    }
    fclose(fp);
}

// 6. feladat----------------
void load_from_file(Megallok* megallok){
    char be_fajlnev[NAMESIZE];
    if(!fajlnev_bekeres(be_fajlnev, NAMESIZE)){fprintf(stderr,"Hibas fajlnev!\n");return;}

    FILE *fp = fopen(be_fajlnev,"r"); //fajlmegnyitas
    if (NULL == fp){fprintf(stderr,"Sikertelen fajlmegnyitas.\n");return;}
    clear_memory(megallok);
    //kodismetles - majd kiszervezem fuggvenybe
    char megallonev[NAMESIZE];
    int hossz;
    while (NULL != fgets(megallonev,NAMESIZE,fp)){

        hossz = strlen(megallonev);
        if (hossz > 0)
        {
            if ('\n' == megallonev[hossz - 1])
            {
                megallonev[hossz - 1] = '\0';
                hossz -= 1;
            }
        }
        
        //szamokat beolvasom fgets-szel es azt adom at a sscanf-nek
        char koordinatak[NAMESIZE];
        if(NULL == fgets(koordinatak,NAMESIZE,fp)){fprintf(stderr,"Nem sikerult beolvasni\n");break;}

        int temp_x,temp_y;
        if(2 != sscanf(koordinatak,"%d %d",&temp_x, &temp_y)){fprintf(stderr,"Nem 2 szam szerepel.\n");continue;};
        if (temp_x < 1 || MAPSIZE < temp_x || temp_y < 1 || MAPSIZE < temp_y){fprintf(stderr,"Nem megfelelo ertek!\n");continue;}

        char* nev = malloc(hossz + 1); // ugyanugy lefoglalom a nevnek a helyet
        if (NULL == nev){fprintf(stderr,"Memoria allokacio sikertelen.\n");break;}
        else
        {
            strcpy(nev,megallonev);
        }
        // tempbol belerakom a structomba
        Buszmegallo* temp = realloc(megallok->lista,(megallok->db + 1) * sizeof(Buszmegallo) );
        if (NULL == temp){fprintf(stderr,"Nem sikerult az ujraallokalas\n");free(nev);break;}
        else{
            megallok->lista = temp;
            megallok->db++;
            megallok->lista[megallok->db-1].nev = nev;
            megallok->lista[megallok->db-1].x = temp_x;
            megallok->lista[megallok->db-1].y = temp_y;
        }
    }
    fclose(fp);
    printf("\nSikeresen hozzaadtal %i db megallot!\n\n",megallok->db);
}

void fastest_road(Megallok* megallok, int i, int j){}