#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "config.h"

static const char *base_name(const char *path) {
    const char *p1 = strrchr(path, '\\');
    const char *p2 = strrchr(path, '/');
    const char *p = p1;
    if (!p || (p2 && p2 > p)) p = p2;
    return p ? p + 1 : path;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: cpw <fichier_ou_dossier>\n");
        return 1;
    }

    char wdir[MAX_PATH_LEN];
    if (!load_w_dir(wdir, sizeof(wdir))) {
        printf("Erreur: impossible de lire w-config.ini\n");
        return 1;
    }

    char cmd[1024];
    DWORD attrs;

    // créer W si nécessaire
    snprintf(cmd, sizeof(cmd), "mkdir \"%s\" >nul 2>&1", wdir);
    system(cmd);

    attrs = GetFileAttributesA(argv[1]);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        printf("Erreur: source introuvable: %s\n", argv[1]);
        return 1;
    }

    if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
        const char *name = base_name(argv[1]);
        snprintf(cmd, sizeof(cmd),
                 "xcopy \"%s\" \"%s\\%s\" /E /I /Y >nul",
                 argv[1], wdir, name);
    } else {
        snprintf(cmd, sizeof(cmd),
                 "copy /Y \"%s\" \"%s\\\" >nul",
                 argv[1], wdir);
    }

    if (system(cmd) != 0) {
        printf("Erreur: impossible de copier %s vers %s\n", argv[1], wdir);
        return 1;
    }

    printf("Copié dans %s : %s\n", wdir, argv[1]);
    return 0;
}
