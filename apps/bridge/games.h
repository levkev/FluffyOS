#pragma once

#include "bottles.h"

namespace Bridge
{
enum class GameOwner { Unknown, Steam, Heroic, Lutris };

GameOwner gameOwnerFor(const QString &path);
bool hasSteamModLauncher();
CommandResult openGameManager(GameOwner owner, const QString &steamMod = {});
}
