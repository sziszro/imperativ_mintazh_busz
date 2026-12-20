#ifndef BUSZ_H
#define BUSZ_H
#define MAPSIZE 10
#define NAMESIZE 128
#include <stdbool.h>
typedef struct Buszmegallo {
    char* nev;  // pointer a megallo nevere
    int x,y;        // a megallo koordinatai
} Buszmegallo;

typedef struct Megallok {
    Buszmegallo* lista;   //dinamikus tömb a megállókra
    int db;         //dinamikus tömb elemszáma
} Megallok;

void print_menu();
bool fajlnev_bekeres(char* be_fajlnev, int meret);
void show_map(Megallok* megallok);
void print_bus_stop(Megallok* megallok);
void create_bus_stop(Megallok* megallok);
int select_bus_stop(Megallok* megallok);
void delete_bus_stop(Megallok* megallok);
void clear_memory(Megallok* megallok);
void save_list(Megallok* megallok);
void load_from_file(Megallok* megallok);

void fastest_road(Megallok* megallok, int i, int j);
#endif