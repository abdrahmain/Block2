#pragma once

#include <string>

#include "../composant/Grid.h"

// Couche "service" : contient toute la logique metier du Jeu de la Vie
// (regles de Conway, generation suivante, alea). C'est le seul endroit
// qui connait ces regles -- l'IHM ne fait qu'appeler ce service et
// afficher ce qu'il renvoie, elle ne manipule jamais Grid/Cell elle-meme.
class GameOfLifeService {
public:
    GameOfLifeService(int width, int height);

    // Acces en lecture seule, pour que l'IHM puisse afficher le plateau.
    const Grid &getGrid() const;

    void randomize(double probabilityAlive = 0.2);
    void clear();
    void toggleCell(int x, int y);

    // Charge un motif depuis un fichier texte et remplace le plateau actuel.
    // Lance une GridFileLoadError (voir GridFileLoader.h) si le fichier est
    // introuvable, vide ou mal forme -- a attraper par l'IHM appelante.
    // Un motif plus grand que le plateau est simplement tronque (Grid
    // ignore deja les coordonnees hors limites).
    void loadFromFile(const std::string &path);

    // Fait avancer la simulation d'une seule generation
    // (regles de Conway B3/S23).
    void step();

private:
    int countAliveNeighbors(int x, int y) const;

    Grid grid_;
};
