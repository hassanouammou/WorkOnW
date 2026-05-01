#ifndef CONFIG_H
#define CONFIG_H

#define MAX_PATH_LEN 512

int load_w_dir(char *buffer, int size);
int load_clrw_dir(char *buffer, int size);
int save_config(const char *w_dir, const char *clrw_dir);

#endif
