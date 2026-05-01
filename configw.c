#include <stdio.h>
#include "config.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: configw <W_DIR> <CLRW_DIR>\n");
        return 1;
    }

    if (!save_config(argv[1], argv[2])) {
        printf("Erreur: impossible d'ecrire w-config.ini\n");
        return 1;
    }

    printf("Configuration mise a jour.\n");
    printf("W_DIR=%s\n", argv[1]);
    printf("CLRW_DIR=%s\n", argv[2]);
    return 0;
}
