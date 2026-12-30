#pragma once

#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>

#include "Saisie.hpp"
#include "uincampus/bibliotheque/PersistanceBibliotheque.hpp"

namespace uin::bibliotheque {

inline void executer_menu(std::istream& in,
                          std::ostream& out,
                          const std::filesystem::path& dossier,
                          const VerificateurMatricule& matricule_connu,
                          bool verbeux) {
    Bibliotheque bib{};
    bool donnees_chargees = false;

    while (true) {
        out << "\n=== Bibliotheque UIN ===\n"
            << "[Partie 1 - Catalogue]\n"
            << "  1. Lister ouvrages et exemplaires\n"
            << "  2. Ajouter un ouvrage (memoire)\n"
            << "[Partie 2 - Emprunts & suspensions]\n"
            << "  3. Verifier matricule / preparer un emprunt\n"
            << "  4. Enregistrer un retour (etat exemplaire)\n"
            << "  5. Resume emprunts charges\n"
            << "[Partie 3 - Persistance & rapport]\n"
            << "  6. Charger les donnees (CSV)\n"
            << "  7. Afficher le rapport\n"
            << "  8. Exporter les emprunts (CSV)\n"
            << "  9. Sauvegarder les donnees\n"
            << "  0. Quitter\n";

        const int choix = lire_entier(in, out, "Votre choix", 0, 9);
        if (choix == 0) {
            return;
        }

        try {
            switch (choix) {
                case 1: {
                    out << "Ouvrages (" << bib.ouvrages.size() << ") :\n";
                    for (const auto& o : bib.ouvrages) {
                        out << "  - [" << o.isbn << "] " << o.titre
                            << " (" << o.cote << ", " << o.annee << ")\n";
                    }
                    out << "Exemplaires (" << bib.exemplaires.size() << ") :\n";
                    for (const auto& ex : bib.exemplaires) {
                        out << "  - " << ex.inventaire << " (" << ex.isbn << ")\n";
                    }
                    break;
                }
                case 2: {
                    Ouvrage o{};
                    o.isbn = lire_texte(in, out, "ISBN");
                    o.titre = lire_texte(in, out, "Titre");
                    o.auteurs = lire_texte(in, out, "Auteurs");
                    o.cote = lire_texte(in, out, "Cote");
                    o.annee = lire_entier(in, out, "Annee", 1400, 2100);
                    bib.ouvrages.push_back(o);
                    out << "Ouvrage ajoute en memoire (pensez a sauvegarder).\n";
                    break;
                }
                case 3: {
                    const auto matricule = lire_texte(in, out, "Matricule");
                    if (!matricule_connu(matricule)) {
                        out << "Matricule inconnu : " << matricule << "\n";
                        break;
                    }
                    const auto inventaire = lire_texte(in, out, "Numero d'inventaire");
                    bool trouve = false;
                    for (auto& ex : bib.exemplaires) {
                        if (ex.inventaire == inventaire) {
                            trouve = true;
                            if (ex.etat != EtatExemplaire::Disponible) {
                                out << "Exemplaire non disponible.\n";
                                break;
                            }
                            ex.etat = EtatExemplaire::Emprunte;
                            const auto aujourdhui = std::chrono::floor<std::chrono::days>(
                                std::chrono::system_clock::now());
                            const std::chrono::year_month_day debut{aujourdhui};
                            const std::chrono::year_month_day echeance{aujourdhui + std::chrono::days{14}};
                            bib.emprunts.push_back(Emprunt{matricule, inventaire, debut, echeance});
                            out << "Emprunt enregistre en memoire.\n";
                            break;
                        }
                    }
                    if (!trouve) {
                        out << "Exemplaire introuvable : " << inventaire << "\n";
                    }
                    break;
                }
                case 4: {
                    const auto inventaire = lire_texte(in, out, "Numero d'inventaire");
                    bool trouve = false;
                    for (auto& ex : bib.exemplaires) {
                        if (ex.inventaire == inventaire) {
                            trouve = true;
                            ex.etat = EtatExemplaire::Disponible;
                            out << "Exemplaire marque Disponible.\n";
                            break;
                        }
                    }
                    if (!trouve) {
                        out << "Exemplaire introuvable : " << inventaire << "\n";
                    }
                    break;
                }
                case 5: {
                    out << "Etat : " << (donnees_chargees ? "charge" : "vide/memoire")
                        << " | Emprunts : " << bib.emprunts.size() << "\n";
                    for (const auto& emp : bib.emprunts) {
                        out << "  - " << emp.matricule << " -> " << emp.inventaire << "\n";
                    }
                    break;
                }
                case 6: {
                    bib = charger(dossier, matricule_connu);
                    donnees_chargees = true;
                    out << "Donnees chargees depuis " << dossier.string() << ".\n";
                    if (verbeux) {
                        out << "[verbeux] " << bib.ouvrages.size() << " ouvrage(s), "
                            << bib.exemplaires.size() << " exemplaire(s), "
                            << bib.emprunts.size() << " emprunt(s).\n";
                    }
                    break;
                }
                case 7:
                    afficher_rapport(out, bib);
                    break;
                case 8: {
                    const auto nom = lire_texte(in, out, "Nom du fichier d'export (ex. emprunts_export.csv)");
                    exporter_emprunts_csv(nom, bib);
                    out << "Export ecrit dans " << nom << ".\n";
                    break;
                }
                case 9:
                    sauvegarder(dossier, bib);
                    out << "Donnees sauvegardees dans " << dossier.string() << ".\n";
                    break;
                default:
                    break;
            }
        } catch (const ErreurPersistance& e) {
            out << "Erreur : " << e.what() << '\n';
        }
    }
}

} // namespace uin::bibliotheque
