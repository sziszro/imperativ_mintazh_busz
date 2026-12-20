#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "busz.h"
int main(){
    printf("Hello there!\n");
    printf("Ez a program egy kisváros buszmegállóit tartja számon. A menüpont megnyitásához a hozzátartozó számot írd be!\n");
    Megallok megallok = {NULL, 0};

    int option;
    do {
        print_menu();
        scanf("%d", &option);
        switch (option){
            case 1:
                show_map(&megallok);
                break;
            case 2:
                print_bus_stop(&megallok);
                break;
            case 3:
                create_bus_stop(&megallok);
                break;
            case 4:
                delete_bus_stop(&megallok);
                break;
            case 5:
                save_list(&megallok);
                break;
            case 6:
                load_from_file(&megallok);
                break;
            case 8:
                clear_memory(&megallok);
                break;
            default:
                fprintf(stderr,"Nincsen ilyen menupont.\n");
                break;
        }
     } while (option != 8);
}