Jeu de la vie

Projet POO du CESI : le jeu de la vie de Conway en C++.

Pour compiler, il faut taper make.

Pour lancer le jeu : ./jeu fichier nombre_de_tours mode delai

Exemple en console : ./jeu exemples/clignotant.txt 10
Les générations sont enregistrées dans exemples/clignotant.txt_out/.

Exemple en graphique : ./jeu exemples/planeur.txt 20 graphique 500

Par défaut c'est 100 tours, en mode console, avec 300 ms entre chaque génération. Le jeu s'arrête aussi si la grille ne change plus.

Les fichiers d'exemple sont dans le dossier exemples.

Pour lancer les tests : make test
Pour tout supprimer : make clean



./jeu exemples/planeur.txt 20

ls exemples/planeur.txt_out

cat exemples/planeur.txt
cat exemples/planeur.txt_out/generation_4.txt

./jeu exemples/planeur.txt 30 graphique 300

./jeu exemples/grille-50x50.txt 300 graphique 100

cd "/mnt/c/Users/yansb/Desktop/A.T.L.A.S/Context/Ecole/2-programmation-objet/projet/code"
make test
