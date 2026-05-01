#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: movw <fichier_ou_dossier>\n");
        return 1;
    }

    char wdir[MAX_PATH_LEN];
    if (!load_w_dir(wdir, sizeof(wdir))) {
        printf("Erreur: impossible de lire w-config.ini\n");
        return 1;
    }

    // créer le dossier W si nécessaire
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "mkdir \"%s\" >nul 2>&1", wdir);
    system(cmd);

    // move
    snprintf(cmd, sizeof(cmd), "move \"%s\" \"%s\" >nul", argv[1], wdir);

    if (system(cmd) != 0) {
        printf("Erreur: impossible de déplacer %s vers %s\n", argv[1], wdir);
        return 1;
    }

    printf("Déplacé dans %s : %s\n", wdir, argv[1]);
    return 0;
}
