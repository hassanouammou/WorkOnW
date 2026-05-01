#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "config.h"

static int file_exists(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    fclose(f);
    return 1;
}

static int resolve_config_path(char *path, int size, int for_write) {
    if (file_exists("w-config.ini")) {
        strncpy(path, "w-config.ini", size - 1);
        path[size - 1] = '\0';
        return 1;
    }

    char exe_path[MAX_PATH_LEN];
    DWORD len = GetModuleFileNameA(NULL, exe_path, sizeof(exe_path));
    if (len == 0 || len >= sizeof(exe_path)) {
        if (for_write) {
            strncpy(path, "w-config.ini", size - 1);
            path[size - 1] = '\0';
            return 1;
        }
        return 0;
    }

    char *last_sep = strrchr(exe_path, '\\');
    if (!last_sep) {
        if (for_write) {
            strncpy(path, "w-config.ini", size - 1);
            path[size - 1] = '\0';
            return 1;
        }
        return 0;
    }
    *last_sep = '\0';

    char candidates[3][MAX_PATH_LEN];
    snprintf(candidates[0], sizeof(candidates[0]), "%s\\w-config.ini", exe_path);
    snprintf(candidates[1], sizeof(candidates[1]), "%s\\bin\\w-config.ini", exe_path);
    snprintf(candidates[2], sizeof(candidates[2]), "%s\\..\\bin\\w-config.ini", exe_path);

    int i;
    for (i = 0; i < 3; i++) {
        if (file_exists(candidates[i])) {
            strncpy(path, candidates[i], size - 1);
            path[size - 1] = '\0';
            return 1;
        }
    }

    if (for_write) {
        // valeur par defaut pour les binaires places dans bin/
        strncpy(path, candidates[2], size - 1);
        path[size - 1] = '\0';
        return 1;
    }

    return 0;
}

static FILE *open_config_file(void) {
    char cfg_path[MAX_PATH_LEN];
    if (!resolve_config_path(cfg_path, sizeof(cfg_path), 0)) {
        return NULL;
    }

    return fopen(cfg_path, "r");
}

static int load_config_value(const char *key, char *buffer, int size) {
    FILE *f = open_config_file();
    if (!f) return 0;

    char line[256];
    char prefix[64];
    snprintf(prefix, sizeof(prefix), "%s=", key);

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, prefix, strlen(prefix)) == 0) {
            strncpy(buffer, line + strlen(prefix), size - 1);
            buffer[size - 1] = '\0';

            // enlever \n
            buffer[strcspn(buffer, "\n")] = '\0';
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int load_w_dir(char *buffer, int size) {
    return load_config_value("W_DIR", buffer, size);
}

int load_clrw_dir(char *buffer, int size) {
    return load_config_value("CLRW_DIR", buffer, size);
}

int save_config(const char *w_dir, const char *clrw_dir) {
    char cfg_path[MAX_PATH_LEN];
    FILE *f;

    if (!w_dir || !clrw_dir) return 0;
    if (!resolve_config_path(cfg_path, sizeof(cfg_path), 1)) return 0;

    f = fopen(cfg_path, "w");
    if (!f) return 0;

    fprintf(f, "W_DIR=%s\n", w_dir);
    fprintf(f, "CLRW_DIR=%s\n", clrw_dir);
    fclose(f);
    return 1;
}
