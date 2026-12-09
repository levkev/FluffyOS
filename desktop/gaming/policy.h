#pragma once

namespace Gaming
{
enum class Policy { Off, Auto, On };

constexpr bool wantsGameMode(Policy policy, int trackedGames)
{
    return policy == Policy::On || (policy == Policy::Auto && trackedGames > 0);
}
}
