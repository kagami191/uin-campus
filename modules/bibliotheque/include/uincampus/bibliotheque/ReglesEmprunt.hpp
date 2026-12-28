#pragma once

#include <chrono>
#include <cstddef>

namespace uin::bibliotheque {

enum class TypeUsager {
    Etudiant,
    Enseignant,
};

/// Paramètres d'emprunt selon le type d'usager.
/// Invariant : quotaMax > 0 et dureeEmprunt > 0 jours.
struct ReglesEmprunt {
    std::size_t quotaMax{3};
    std::chrono::days dureeEmprunt{14};
    int joursSuspensionParJourRetard{1};

    [[nodiscard]] static constexpr ReglesEmprunt pourEtudiant() noexcept
    {
        return ReglesEmprunt{.quotaMax = 3, .dureeEmprunt = std::chrono::days{14}, .joursSuspensionParJourRetard = 1};
    }

    [[nodiscard]] static constexpr ReglesEmprunt pourEnseignant() noexcept
    {
        return ReglesEmprunt{.quotaMax = 8, .dureeEmprunt = std::chrono::days{30}, .joursSuspensionParJourRetard = 1};
    }
};

} // namespace uin::bibliotheque
