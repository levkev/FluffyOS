#include "policy.h"

using Gaming::Policy;
using Gaming::wantsGameMode;

int main()
{
    static_assert(!wantsGameMode(Policy::Off, 0));
    static_assert(!wantsGameMode(Policy::Off, 2));
    static_assert(!wantsGameMode(Policy::Auto, 0));
    static_assert(wantsGameMode(Policy::Auto, 1));
    static_assert(wantsGameMode(Policy::Auto, 2));
    static_assert(wantsGameMode(Policy::On, 0));
    static_assert(wantsGameMode(Policy::On, 2));
}
