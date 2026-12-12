#pragma once

class hkpCollisionDispatcher;

/// Registers the collision agents that the game's worlds need with a dispatcher.
namespace hkpAgentRegisterUtil
{
void registerAllAgents(hkpCollisionDispatcher* dispatcher);
}
