#include "GridFileLoader.h"

#include <fstream>
#include <sstream>

namespace {

bool isAliveChar(char c) {
    return c == '1' || c == '#' || c == 'o' || c == 'O';
}

bool isDeadChar(char c) {
    return c == '0' || c == '.' || c == '-';
}

}  // namespace

std::vector<std::vector<bool>> GridFileLoader::load(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw GridFileLoadError("Impossible d'ouvrir le fichier : " + path);
    }

    std::vector<std::vector<bool>> rows;
    std::string line;
    std::size_t expectedWidth = 0;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        // Ignore les retours chariot Windows ("\r\n") et les lignes vides.
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::vector<bool> row;
        row.reserve(line.size());
        for (char c : line) {
            if (isAliveChar(c)) {
                row.push_back(true);
            } else if (isDeadChar(c)) {
                row.push_back(false);
            } else {
                std::ostringstream oss;
                oss << "Caractere invalide '" << c << "' a la ligne " << lineNumber
                    << " du fichier " << path
                    << " (attendu : '1'/'#'/'o' pour vivant, '0'/'.'/'-' pour mort)";
                throw GridFileLoadError(oss.str());
            }
        }

        if (rows.empty()) {
            expectedWidth = row.size();
        } else if (row.size() != expectedWidth) {
            std::ostringstream oss;
            oss << "Largeur incoherente a la ligne " << lineNumber
                << " du fichier " << path << " (attendu " << expectedWidth
                << " caracteres, trouve " << row.size() << ")";
            throw GridFileLoadError(oss.str());
        }

        rows.push_back(std::move(row));
    }

    if (rows.empty()) {
        throw GridFileLoadError("Le fichier " + path +
                                 " ne contient aucune cellule (fichier vide ?)");
    }

    return rows;
}
