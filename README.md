# ft_nm — Analyseur Statique de Binaires ELF

Reproduction de l'utilitaire Unix `nm` permettant d'inspecter et d'afficher la table des symboles de fichiers objets, bibliothèques partagées et exécutables au format **ELF** (32 et 64 bits).

### Fonctionnement
- **Mapping mémoire :** chargement sécurisé du fichier cible en mémoire via `open`, `fstat` et `mmap` avec vérification de l'intégrité des offsets pour éviter tout accès hors limites sur des binaires corrompus.
- **Parsing ELF :** lecture des en-têtes `Elf32_Ehdr` / `Elf64_Ehdr`, parcours de la table des sections (`Shdr`), localisation de `.symtab` et résolution des noms via `.strtab`.
- **Classification & Tri :** détermination du type de chaque symbole (`T`, `t`, `D`, `d`, `B`, `b`, `U`, `W`, etc.) et tri lexicographique conforme au comportement standard.

### Compilation & Utilisation

```bash
make
./ft_nm ./ft_nm
```

### Stack
<kbd>C</kbd> <kbd>Format ELF 32/64</kbd> <kbd>mmap</kbd> <kbd>Linux</kbd> <kbd>Makefile</kbd>
