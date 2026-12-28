#include "uincampus/bibliotheque/Emprunt.hpp"
#include <stdexcept>
#include <utility>

namespace uin::bibliotheque {

namespace {

[[nodiscard]] std::chrono::sys_days versSysDays(Emprunt::Date date)
{
    if (!date.ok()) {
        throw std::invalid_argument("Emprunt : date invalide");
    }
    return std::chrono::sys_days{date};
}

} // namespace

Emprunt::Emprunt(std::string identifiantUsager,
                 TypeUsager typeUsager,
                 Isbn isbn,
                 NumeroInventaire numeroInventaire,
                 Date dateEmprunt,
                 Date dateEcheance)
    : identifiantUsager_{std::move(identifiantUsager)},
      typeUsager_{typeUsager},
      isbn_{std::move(isbn)},
      numeroInventaire_{std::move(numeroInventaire)},
      dateEmprunt_{dateEmprunt},
      dateEcheance_{dateEcheance}
{
    if (identifiantUsager_.empty()) {
        throw std::invalid_argument("Emprunt : identifiant usager obligatoire non vide");
    }

    const auto debut = versSysDays(dateEmprunt_);
    const auto echeance = versSysDays(dateEcheance_);
    if (echeance < debut) {
        throw std::invalid_argument("Emprunt : date d'échéance antérieure à la date d'emprunt");
    }

}

void Emprunt::enregistrerRetour(Date dateRetour)
{
    if (!estEnCours()) {
        throw std::logic_error("Emprunt : cet exemplaire a déjà été rendu");
    }

    const auto retour = versSysDays(dateRetour);
    const auto debut = versSysDays(dateEmprunt_);
    if (retour < debut) {
        throw std::invalid_argument("Emprunt : date de retour antérieure à la date d'emprunt");
    }

    dateRetour_ = dateRetour;
}

int Emprunt::joursRetard(Date dateReference) const noexcept
{
    if (!dateEmprunt_.ok() || !dateEcheance_.ok() || !dateReference.ok()) {
        return 0;
    }

    const Date referenceEffective = dateRetour_.value_or(dateReference);
    if (!referenceEffective.ok()) {
        return 0;
    }

    const auto echeance = std::chrono::sys_days{dateEcheance_};
    const auto effective = std::chrono::sys_days{referenceEffective};
    if (effective <= echeance) {
        return 0;
    }

    return static_cast<int>((effective - echeance).count());
}

} // namespace uin::bibliotheque
