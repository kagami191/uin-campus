#include "uincampus/bibliotheque/GestionnaireEmprunts.hpp"
#include <chrono>
#include <format>
#include <print>
#include <stdexcept>
#include <string_view>

namespace {

using namespace std::chrono;
using uin::bibliotheque::Emprunt;
using uin::bibliotheque::GestionnaireEmprunts;
using uin::bibliotheque::TypeUsager;

bool verifier(std::string_view nom, bool condition)
{
    if (condition) {
        std::println("[OK]   {}", nom);
        return true;
    }
    std::println(stderr, "[FAIL] {}", nom);
    return false;
}

template <typename ExceptionType, typename Fn>
bool verifierException(std::string_view nom, Fn&& fn)
{
    try {
        fn();
        std::println(stderr, "[FAIL] {} (aucune exception levée)", nom);
        return false;
    } catch (const ExceptionType&) {
        std::println("[OK]   {}", nom);
        return true;
    } catch (const std::exception& e) {
        std::println(stderr, "[FAIL] {} (mauvaise exception : {})", nom, e.what());
        return false;
    }
}

} // namespace

int main()
{
    bool toutOk = true;
    GestionnaireEmprunts gestionnaire;

    const year_month_day j0{2026y / December / 1};
    const year_month_day echeanceEtudiant{2026y / December / 15}; // +14 jours
    const year_month_day lendemainEcheance{2026y / December / 16};

    // 1. Cas nominal : 3 emprunts étudiants autorisés (quota = 3)
    gestionnaire.emprunter("ETU-01", TypeUsager::Etudiant, "978000000001", "INV-1", j0);
    gestionnaire.emprunter("ETU-01", TypeUsager::Etudiant, "978000000002", "INV-2", j0);
    gestionnaire.emprunter("ETU-01", TypeUsager::Etudiant, "978000000003", "INV-3", j0);
    toutOk &= verifier("Quota étudiant atteint exactement (3 actifs)",
                       gestionnaire.nombreEmpruntsActifs("ETU-01") == 3);

    // 2. Cas d'erreur : 4e emprunt refusé
    toutOk &= verifierException<std::domain_error>("Dépassement du quota étudiant refusé", [&] {
        gestionnaire.emprunter("ETU-01", TypeUsager::Etudiant, "978000000004", "INV-4", j0);
    });

    // 3. Cas d'erreur : retour d'un exemplaire non emprunté refusé
    toutOk &= verifierException<std::domain_error>("Retour d'un exemplaire non emprunté refusé", [&] {
      static_cast<void> (gestionnaire.rendre("INV-INCONNU", j0));
    });

    // 4. Cas limite : rendu le jour même de l'échéance -> 0 jour de suspension
    const int suspJourMeme = gestionnaire.rendre("INV-1", echeanceEtudiant);
    toutOk &= verifier("Rendu le jour de l'échéance : 0 jour de suspension", suspJourMeme == 0);

    // 5. Cas limite : rendu le lendemain de l'échéance -> 1 jour de suspension
    const int suspLendemain = gestionnaire.rendre("INV-2", lendemainEcheance);
    toutOk &= verifier("Rendu le lendemain de l'échéance : 1 jour de suspension", suspLendemain == 1);

    // 6. Aller-retour / cohérence de l'historique après retours
    toutOk &= verifier("Emprunts actifs restants après 2 retours (1 actif)",
                       gestionnaire.nombreEmpruntsActifs("ETU-01") == 1);
    toutOk &= verifier("Suspension enregistrée pour ETU-01",
                       gestionnaire.finSuspension("ETU-01").has_value());

    // 7. Cas d'erreur : nouvel emprunt pendant la suspension refusé
    toutOk &= verifierException<std::domain_error>("Emprunt refusé pendant suspension", [&] {
        gestionnaire.emprunter("ETU-01", TypeUsager::Etudiant, "978000000005", "INV-5", lendemainEcheance);
    });

    return toutOk ? 0 : 1;
}
