#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"

namespace ksys::phys {

const f32 NavMeshCharacterParam::cDefaultLimit = 1.0e6f;

// Per-type avoidance tuning: radius, turning rate, acceleration and speed.
static const f32 sAvoidanceParams[][4] = {
    {1.0f, 1.0f, 1.0f, 0.01f},   // Player
    {2.0f, 1.0f, 1.0f, 0.1f},    // Horse
    {1.0f, 1.0f, 1.0f, 0.01f},   // Enemy
    {1.0f, 0.1f, 1.0f, 0.01f},   // Guardian
    {1.0f, 1.0f, 1.0f, 0.01f},   // NPC
    {1.0f, 1.0f, 1.0f, 0.01f},   // NPCGoron
    {1.0f, 1.0f, 1.0f, 0.01f},   // NPCSwimmer
    {1.0f, 1.0f, 1.0f, 0.01f},   // NPCGerudoPassable
    {1.0f, 1.0f, 1.0f, 0.01f},   // Fish
    {2.0f, 0.5f, 50.0f, 0.1f},   // Animal
    {1.0f, 1.0f, 10.0f, 0.1f},   // SmallAnimal
    {2.0f, 0.5f, 50.0f, 0.1f},   // DomesticAnimal
    {1.0f, 1.0f, 10.0f, 0.01f},  // PoorSwimmer
    {1.0f, 1.0f, 10.0f, 0.01f},  // GoodSwimmer
    {1.0f, 1.0f, 10.0f, 0.01f},  // IceSwimmer
    {1.0f, 1.0f, 1.0f, 0.01f},   // FireEnemy
    {1.0f, 2.0f, 1.0f, 0.01f},   // WolfLink
    {1.0f, 1.0f, 1.0f, 0.01f},   // GiantEnemy
    {1.0f, 1.0f, 1.0f, 0.01f},   // GiantSwimmer
    {1.0f, 1.0f, 1.0f, 0.01f},   // TallEnemy
    {1.0f, 1.0f, 1.0f, 0.01f},   // Lynel
};

// NON_MATCHING: the table entries are loaded with a different register allocation and the type
// comparisons are ordered differently; semantically identical.
void NavMeshCharacterParam::setTypeDefaults(NavMeshCharacterType type) {
    avoidance_radius = sAvoidanceParams[type][0];
    avoidance_turning_rate = sAvoidanceParams[type][1];
    avoidance_acceleration = sAvoidanceParams[type][2];
    avoidance_speed = sAvoidanceParams[type][3];

    if (type == NavMeshCharacterType::Horse || type == NavMeshCharacterType::NPC ||
        type == NavMeshCharacterType::NPCGoron || type == NavMeshCharacterType::NPCSwimmer) {
        avoidance_num_obstacles = 10;
    } else if (type == NavMeshCharacterType::Player) {
        avoidance_avoid_others = true;
        avoidance_enabled = true;
    }
}

}  // namespace ksys::phys
