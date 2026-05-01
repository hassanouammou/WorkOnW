# WorkOnW

![Logo du projet](APPLOGO.png)

Outils en ligne de commande écrits en C pour envoyer, déplacer, lister ou vider rapidement des fichiers et dossiers vers un répertoire de travail défini dans un fichier de configuration.

## Présentation

Ce projet fournit quatre utilitaires Windows simples et complémentaires :

- `cpw` copie un fichier ou un dossier vers le répertoire cible.
- `movw` déplace un fichier ou un dossier vers le répertoire cible.
- `listw` affiche le contenu du répertoire cible.
- `clrw` vide entièrement le répertoire cible.
- `configw` met a jour les chemins de configuration.

Le chemin du répertoire de travail est lu depuis le fichier `w-config.ini`.

## Structure du projet

- `config.c` et `config.h` gèrent la lecture de la configuration.
- `cpw.c` contient la commande de copie.
- `movw.c` contient la commande de déplacement.
- `listw.c` contient la commande de liste.
- `clrw.c` contient la commande de nettoyage.
- `configw.c` contient la commande de mise a jour de configuration.
- `bin/w-config.ini` fournit les paramètres de configuration.

## Configuration

Le fichier `w-config.ini` doit contenir ces lignes de configuration au format suivant :

```ini
W_DIR=C:\Users\VotreNom\WReg
CLRW_DIR=C:\Users\VotreNom\WReg_CLR
```

Le programme lit ces valeurs au lancement et les utilise pour les opérations.

## Utilisation

### Copier vers le répertoire de travail

```bash
cpw <fichier_ou_dossier>
```

### Déplacer vers le répertoire de travail

```bash
movw <fichier_ou_dossier>
```

### Lister le contenu du répertoire de travail

```bash
listw
```

### Vider le répertoire de travail

```bash
clrw
```

Par défaut, `clrw` déplace le contenu de `W_DIR` vers `CLRW_DIR`.

Pour supprimer définitivement :

```bash
clrw --delete
```

### Mettre a jour la configuration

```bash
configw <W_DIR> <CLRW_DIR>
```

## Compilation

Exemple avec GCC sous Windows :

```bash
gcc cpw.c config.c -o bin/cpw.exe
gcc movw.c config.c -o bin/movw.exe
gcc listw.c config.c -o bin/listw.exe
gcc clrw.c config.c -o bin/clrw.exe
gcc configw.c config.c -o bin/configw.exe
```

## Comportement

- Si le dossier cible n’existe pas, il est créé automatiquement.
- Les opérations utilisent les commandes natives de Windows.
- Les chemins contenant des espaces sont pris en charge.
- `clrw` déplace par défaut le contenu de `W_DIR` vers `CLRW_DIR`.
- `clrw --delete` supprime définitivement le contenu de `W_DIR`.

## Remarques

- Le projet est destiné à un environnement Windows.
- Le programme cherche `w-config.ini` dans le dossier courant, puis pres de l'executable (incluant `bin/w-config.ini`).
