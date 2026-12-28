#pragma once

#include "uincampus/bibliotheque/ReglesEmprunt.hpp"
#include "uincampus/bibliotheque/Types.hpp"
#include <chrono>
#include <optional>
#include <string>

namespace uin::bibliotheque {

/// Représente un prêt actif ou clôturé d'un exemplaire.
/// Invariant : identifiantUsager, isbn et numeroInventaire non vides ; dateRetour >= dateEmprunt.
class Emprunt {
public:
    using Date = std::chrono::year_month_day;

  Emprunt(std::string identifiantUsager,
            TypeUsager typeUsager,
            Isbn isbn,
            NumeroInventaire numeroInventaire,
            Date dateEmprunt,
            Date dateEcheance); 
    [[nodiscard]] const std::string& identifiantUsager() const noexcept { return identifiantUsager_; }
    [[nodiscard]] TypeUsager typeUsager() const noexcept { return typeUsager_; }
    [[nodiscard]] const Isbn& isbn() const noexcept { return isbn_; }
    [[nodiscard]] const NumeroInventaire& numeroInventaire() const noexcept { return numeroInventaire_; }
    [[nodiscard]] Date dateEmprunt() const noexcept { return dateEmprunt_; }
    [[nodiscard]] Date dateEcheance() const noexcept { return dateEcheance_; }
    [[nodiscard]] std::optional<Date> dateRetour() const noexcept { return dateRetour_; }

    [[nodiscard]] bool estEnCours() const noexcept { return !dateRetour_.has_value(); }

    /// Clôture l'emprunt à la date donnée (refuse si déjà rendu ou antérieure à dateEmprunt).
    void enregistrerRetour(Date dateRetour);

    /// Nombre de jours de retard à la date de référence (0 si dans les délais ou rendu à temps).
    [[nodiscard]] int joursRetard(Date dateReference) const noexcept;

private:
    std::string identifiantUsager_;
    TypeUsager typeUsager_{TypeUsager::Etudiant};
    Isbn isbn_;
    NumeroInventaire numeroInventaire_;
    Date dateEmprunt_{};
    Date dateEcheance_{};
    std::optional<Date> dateRetour_{};
};

} // namespace uin::bibliotheque
