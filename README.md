# moteur 3d (Mini-Blender)
moteur 3d (mini-blender) créé uniquement par moi dans la console. Mon projet le plus développé
<img width="800" height="542" alt="video7" src="https://github.com/user-attachments/assets/bb2c5ffb-e575-4ed4-b82b-2056e28b7b9e" />
<img width="800" height="542" alt="video8" src="https://github.com/user-attachments/assets/40e9a94f-1255-4c31-9195-61f3d8231324" />
<img width="800" height="542" alt="video9" src="https://github.com/user-attachments/assets/ec0c0dda-82ef-44f7-9e36-c1a2ef588ff0" />


ATTENTION! EN COURS DE DÉVELOPPEMENT
Il existe des bugs tels que:
1.) L-mode de camera ne marche pas
2.) Des bugs liés aux réflexions (éclairage)

Puisque le moteur n'est pas fini encore et c'est simplement version beta de ce programme
Merci de l'avoir pris en compte.

Fonctionnement :
- 3d render
- la possibilité de se déplacer et tourner la caméra
- modifier les objets sur la scène (tourner, déplacer, changer, créer)
- sauver la progression
- lancer la dernière sauvegarde
- importer .obj

Contrôles:
- WASD + Space + Shift - déplacement
- Touches fléchées du clavier / L (en cours de développement) - caméra
- 1 / 2 / 3 - changer le mode de la rotation de l'objet
- Numpad 1 - changer le mode d'édition de la scène
- R - changer le mode d'édition d'un objet
- Bouton droit de la souris - dupliquer un objet
- Bouton gauche de la souris - déplacer un objet
- Molette de souris (cliquer) - tourner un objet
- Molette de souris (faire défiler) - changer l'angle de la rotation d'un objet (Choisissez d'abord l'angle et cliquez sur molette de souris ensuite)
- Ctrl + S - enregistrer la progression dans un dossier
- Ctrl + O - lancer la dernière sauvegarde
- Ctrl + T - lancer .obj (le fichier .obj doit être dans le même dossier que .exe et être renommé en "test2.obj")

<img width="524" height="587" alt="image" src="https://github.com/user-attachments/assets/9d13ab46-1275-4038-885c-1830a7b0abd3" />
<img width="491" height="475" alt="thumbclipboard_image_b137e054a9dc5cd8a7ed3074baa8c263_7fc234dc364d9185" src="https://github.com/user-attachments/assets/d9b04f2e-ac98-456c-995f-d695541067ee" />
<img width="414" height="361" alt="image" src="https://github.com/user-attachments/assets/56301d4d-d47d-4f68-93cd-ff12e9ebe114" />

## Comment compiler et lancer (Windows) :

Ce projet utilise la bibliothèque multimédia de Windows (`winmm`), il est donc conçu pour Windows. Compilez le fichier source avec `g++` (MinGW) :

```bash
g++ 3dcube.cpp -o 3dcube.exe -lwinmm
3dcube.exe
```

