#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"

int main(int argc, char *argv[]) {
    int permanent_delete = 0;

    if (argc > 2) {
        printf("Usage: clrw [--delete]\n");
        return 1;
    }

    if (argc == 2) {
        if (strcmp(argv[1], "--delete") == 0 || strcmp(argv[1], "--confirm") == 0 || strcmp(argv[1], "-y") == 0) {
            permanent_delete = 1;
        } else {
            printf("Usage: clrw [--delete]\n");
            return 1;
        }
    }

    char wdir[MAX_PATH_LEN];
    if (!load_w_dir(wdir, sizeof(wdir))) {
        printf("Erreur: impossible de lire w-config.ini\n");
        return 1;
    }

    char cmd[1024];

    if (!permanent_delete) {
        char clrwdir[MAX_PATH_LEN];
        if (!load_clrw_dir(clrwdir, sizeof(clrwdir))) {
            printf("Erreur: impossible de lire CLRW_DIR dans w-config.ini\n");
            return 1;
        }

        // creer le dossier d'archive si necessaire
        snprintf(cmd, sizeof(cmd), "mkdir \"%s\" >nul 2>&1", clrwdir);
        system(cmd);

        // deplacer contenu (fichiers + dossiers) vers CLRW_DIR
        snprintf(cmd, sizeof(cmd),
                 "robocopy \"%s\" \"%s\" /E /MOVE /R:1 /W:1 /NFL /NDL /NJH /NJS /NP >nul",
                 wdir, clrwdir);
        {
            int rc = system(cmd);
            if (rc == -1 || rc > 7) {
                printf("Erreur: impossible de deplacer le contenu de %s vers %s\n", wdir, clrwdir);
                return 1;
            }
        }

        // robocopy /MOVE peut supprimer le dossier source s'il devient vide
        snprintf(cmd, sizeof(cmd), "mkdir \"%s\" >nul 2>&1", wdir);
        system(cmd);

        printf("Contenu de %s deplace vers %s.\n", wdir, clrwdir);
        return 0;
    }

    // supprimer fichiers
    snprintf(cmd, sizeof(cmd), "del /Q \"%s\\*\" >nul 2>&1", wdir);
    system(cmd);

    // supprimer sous-dossiers
    snprintf(cmd, sizeof(cmd),
             "for /d %%i in (\"%s\\*\") do rmdir /S /Q \"%%i\" >nul 2>&1",
             wdir);
    system(cmd);

    printf("Dossier %s vide de maniere definitive.\n", wdir);
    return 0;
}
