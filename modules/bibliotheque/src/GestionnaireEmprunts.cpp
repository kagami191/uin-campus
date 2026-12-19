#include "uincampus/bibliotheque/GestionnaireEmprunts.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin::bibliotheque {

namespace {

void validerRegles(const ReglesEmprunt& regles)
{
    if (regles.quotaMax == 0) {
        throw std::invalid_argument("ReglesEmprunt : quotaMax doit être strictement positif");
    }
    if (regles.dureeEmprunt <= std::chrono::days{0}) {
        throw std::invalid_argument("ReglesEmprunt : dureeEmprunt doit être strictement positive");
    }
    if (regles.joursSuspensionParJourRetard < 0) {
        throw std::invalid_argument("ReglesEmprunt : pénalité négative interdite");
    }
}

[[nodiscard]] std::chrono::sys_days versSysDays(GestionnaireEmprunts::Date date)
{
    if (!date.ok()) {
        throw std::invalid_argument("GestionnaireEmprunts : date invalide");
    }
    return std::chrono::sys_days{date};
}

} // namespace

GestionnaireEmprunts::GestionnaireEmprunts(ReglesEmprunt reglesEtudiant,
                                             ReglesEmprunt reglesEnseignant)
    : reglesEtudiant_{reglesEtudiant}, reglesEnseignant_{reglesEnseignant}
{
    validerRegles(reglesEtudiant_);
    validerRegles(reglesEnseignant_);
}

const ReglesEmprunt& GestionnaireEmprunts::reglesPour(TypeUsager type) const noexcept
{
    return (type == TypeUsager::Enseignant) ? reglesEnseignant_ : reglesEtudiant_;
}

std::size_t GestionnaireEmprunts::nombreEmpruntsActifs(std::string_view identifiantUsager) const noexcept
{
    return static_cast<std::size_t>(std::count_if(
        emprunts_.begin(), emprunts_.end(), [identifiantUsager](const Emprunt& emprunt) {
            return emprunt.estEnCours() && emprunt.identifiantUsager() == identifiantUsager;
        }));
}

std::optional<GestionnaireEmprunts::Date>
GestionnaireEmprunts::finSuspension(std::string_view identifiantUsager) const noexcept
{
    for (const auto& [usager, dateFin] : suspensions_) {
        if (usager == identifiantUsager) {
            return dateFin;
        }
    }
    return std::nullopt;
}

bool GestionnaireEmprunts::peutEmprunter(std::string_view identifiantUsager,
                                        TypeUsager type,
                                        Date dateActuelle) const noexcept
{
    if (identifiantUsager.empty() || !dateActuelle.ok()) {
        return false;
    }

    if (const auto fin = finSuspension(identifiantUsager); fin.has_value()) {
        if (fin->ok() && std::chrono::sys_days{dateActuelle} < std::chrono::sys_days{*fin}) {
            return false;
        }
    }

    return nombreEmpruntsActifs(identifiantUsager) < reglesPour(type).quotaMax;
}

void GestionnaireEmprunts::emprunter(std::string identifiantUsager,
                                     TypeUsager typeUsager,
                                     std::string isbn,
                                     std::string numeroInventaire,
                                     Date dateEmprunt)
{
    if (identifiantUsager.empty() || isbn.empty() || numeroInventaire.empty()) {
        throw std::invalid_argument("GestionnaireEmprunts : identifiants obligatoires non vides");
    }

    const auto debut = versSysDays(dateEmprunt);

    if (const auto fin = finSuspension(identifiantUsager); fin.has_value()) {
        if (debut < versSysDays(*fin)) {
            throw std::domain_error("GestionnaireEmprunts : usager actuellement suspendu");
        }
    }

    const bool exemplaireDejaEmprunte = std::any_of(
        emprunts_.begin(), emprunts_.end(), [&numeroInventaire](const Emprunt& emprunt) {
            return emprunt.estEnCours() && emprunt.numeroInventaire() == numeroInventaire;
        });
    if (exemplaireDejaEmprunte) {
        throw std::domain_error("GestionnaireEmprunts : exemplaire déjà emprunté");
    }

    const ReglesEmprunt& regles = reglesPour(typeUsager);
    if (nombreEmpruntsActifs(identifiantUsager) >= regles.quotaMax) {
        throw std::domain_error("GestionnaireEmprunts : quota d'emprunts atteint");
    }

    const Date dateEcheance{debut + regles.dureeEmprunt};
    emprunts_.emplace_back(std::move(identifiantUsager),
                           typeUsager,
                           std::move(isbn),
                           std::move(numeroInventaire),
                           dateEmprunt,
                           dateEcheance);
}

int GestionnaireEmprunts::rendre(std::string_view numeroInventaire, Date dateRetour)
{
    if (numeroInventaire.empty()) {
        throw std::invalid_argument("GestionnaireEmprunts : numéro d'inventaire vide");
    }

    const auto it = std::find_if(
        emprunts_.begin(), emprunts_.end(), [numeroInventaire](const Emprunt& emprunt) {
            return emprunt.estEnCours() && emprunt.numeroInventaire() == numeroInventaire;
        });

    if (it == emprunts_.end()) {
        throw std::domain_error("GestionnaireEmprunts : aucun emprunt actif pour cet exemplaire");
    }

    it->enregistrerRetour(dateRetour);
    const int retard = it->joursRetard(dateRetour);
    if (retard <= 0) {
        return 0;
    }

    const int joursSuspension = retard * reglesPour(it->typeUsager()).joursSuspensionParJourRetard;
    if (joursSuspension <= 0) {
        return 0;
    }

    const auto retour = versSysDays(dateRetour);
    const Date nouvelleFin{retour + std::chrono::days{joursSuspension}};

    auto suspIt = std::find_if(
        suspensions_.begin(), suspensions_.end(), [&it](const auto& entree) {
            return entree.first == it->identifiantUsager();
        });

    if (suspIt == suspensions_.end()) {
        suspensions_.emplace_back(it->identifiantUsager(), nouvelleFin);
    } else if (versSysDays(suspIt->second) < retour + std::chrono::days{joursSuspension}) {
        suspIt->second = nouvelleFin;
    }

    return joursSuspension;
}

} // namespace uin::bibliotheque
