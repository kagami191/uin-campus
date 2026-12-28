#pragma once

#include "uincampus/bibliotheque/Emprunt.hpp"
#include "uincampus/bibliotheque/ReglesEmprunt.hpp"
#include <chrono>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin::bibliotheque {

/// Coordonne les prêts, quotas, retours et pénalités de suspension.
class GestionnaireEmprunts {
public:
    using Date = Emprunt::Date;

    explicit GestionnaireEmprunts(ReglesEmprunt reglesEtudiant = ReglesEmprunt::pourEtudiant(),
                                  ReglesEmprunt reglesEnseignant = ReglesEmprunt::pourEnseignant());

    [[nodiscard]] const ReglesEmprunt& reglesPour(TypeUsager type) const noexcept;

    [[nodiscard]] std::size_t nombreEmpruntsActifs(std::string_view identifiantUsager) const noexcept;
    [[nodiscard]] bool peutEmprunter(std::string_view identifiantUsager, TypeUsager type, Date dateActuelle) const noexcept;

    /// Enregistre un emprunt après vérification du quota, de l'absence de doublon actif et de la suspension.
    void emprunter(std::string identifiantUsager,
                   TypeUsager typeUsager,
                   std::string isbn,
                   std::string numeroInventaire,
                   Date dateEmprunt);

    /// Clôture l'emprunt actif de cet exemplaire et renvoie les jours de suspension éventuels.
    [[nodiscard]] int rendre(std::string_view numeroInventaire, Date dateRetour);

    [[nodiscard]] std::optional<Date> finSuspension(std::string_view identifiantUsager) const noexcept;
    [[nodiscard]] const std::vector<Emprunt>& emprunts() const noexcept { return emprunts_; }

private:
    ReglesEmprunt reglesEtudiant_;
    ReglesEmprunt reglesEnseignant_;
    std::vector<Emprunt> emprunts_;
    std::vector<std::pair<std::string, Date>> suspensions_;
};

} // namespace uin::bibliotheque
