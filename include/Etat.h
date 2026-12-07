#pragma once                              // Permet au compilateur de lire une seule fois ce fichier, sinon la classe Etat serait déclarée deux fois et ça planterait.

class Etat {                              // On déclare une classe qui se nomme Etat. C'est la classe mère abstraite : un état est soit Vivante soit Morte, il ne peut pas être juste « Etat ».
public:                                   // Tout ce qui suit est accessible depuis l'extérieur de la classe Etat.
    virtual bool estVivante() const = 0;  // La méthode estVivante, sans paramètre, qui renvoie vrai ou faux. virtual : c'est le code de la vraie classe de l'objet (Vivante ou Morte) qui est lancé. const : elle promet de ne pas modifier l'objet sur lequel on l'appelle. = 0 : pas de code ici, donc Etat est abstraite et on ne peut pas créer un Etat tout seul.
    virtual ~Etat() = default;            // Le destructeur de la classe Etat, qui détruit normalement (= default : le compilateur l'écrit tout seul). virtual : si on détruit une Vivante ou une Morte en passant par Etat, c'est bien le destructeur de sa vraie classe qui est lancé.
};                                        // On ferme la classe Etat.
