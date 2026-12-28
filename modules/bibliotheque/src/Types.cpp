#include "uincampus/bibliotheque/Types.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace uin::bibliotheque {
namespace {

[[nodiscard]] std::string_view trimView(std::string_view vue) noexcept
{
    while (!vue.empty() && std::isspace(static_cast<unsigned char>(vue.front()))) {
        vue.remove_prefix(1);
    }
    while (!vue.empty() && std::isspace(static_cast<unsigned char>(vue.back()))) {
        vue.remove_suffix(1);
    }
    return vue;
}

} // namespace

Isbn::Isbn(std::string valeur)
    : valeur_{std::move(valeur)}
{
    const bool aEspacesInternes = std::any_of(
        valeur_.begin(), valeur_.end(),
        [](unsigned char c) { return std::isspace(c) != 0; });
    if (valeur_.size() < 10 || aEspacesInternes) {
        throw std::invalid_argument("Isbn : identifiant invalide");
    }
}

Cote::Cote(std::string valeur)
    : valeur_{std::move(valeur)}
{
    if (trimView(valeur_).empty()) {
        throw std::invalid_argument("Cote : chaîne vide");
    }
}

NumeroInventaire::NumeroInventaire(std::string valeur)
    : valeur_{std::move(valeur)}
{
    if (trimView(valeur_).empty()) {
        throw std::invalid_argument("NumeroInventaire : chaîne vide");
    }
}

} // namespace uin::bibliotheque
