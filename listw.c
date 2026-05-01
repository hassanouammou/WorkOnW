#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

int main(void) {
    char wdir[MAX_PATH_LEN];
    if (!load_w_dir(wdir, sizeof(wdir))) {
        printf("Erreur: impossible de lire w-config.ini\n");
        return 1;
    }

    printf("Contenu du registre W (%s):\n\n", wdir);

    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "dir \"%s\" /B", wdir);
    system(cmd);

    return 0;
}   
