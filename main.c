#include <MLV/MLV_all.h>
#include <stdlib.h>
#include <stdio.h>


int main(){
    int continuer = 1;

    MLV_create_window("Bomberman", "Bomberman", 600, 580);
  
    while (continuer == 1){
        if (MLV_get_event(NULL, NULL, NULL, NULL, NULL,
                          NULL, NULL, NULL, NULL) == MLV_WINDOW_CLOSED){
            continuer = 0;
        }
    }

    MLV_free_window();

    exit(EXIT_SUCESS);
}
