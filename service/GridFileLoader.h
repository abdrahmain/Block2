#pragma once

#include <stdexcept>
#include <string>
#include <vector>

// Exception levee par GridFileLoader en cas de probleme avec le fichier
// (fichier introuvable, vide, mal forme, caractere invalide...).
// Heriter de std::runtime_error permet de recuperer un message clair
// via .what() partout ou l'exception est attrapee (console ou graphique).
class GridFileLoadError : public std::runtime_error {
public:
    explicit GridFileLoadError(const std::string &message)
        : std::runtime_error(message) {}
};

// Couche "service" (I/O) : lit un fichier texte decrivant un motif et
// renvoie une grille brute de booleens (true = vivante). Ne connait ni
// Grid, ni Cell, ni SFML -- une simple fonction de parsing, testable seule.
//
// Format attendu : une ligne de texte par rangee.
//   - caracteres acceptes pour une cellule vivante : '1' '#' 'o' 'O'
//   - caracteres acceptes pour une cellule morte   : '0' '.' '-'
//   - toutes les lignes non vides doivent avoir la meme largeur
class GridFileLoader {
public:
    static std::vector<std::vector<bool>> load(const std::string &path);
};
