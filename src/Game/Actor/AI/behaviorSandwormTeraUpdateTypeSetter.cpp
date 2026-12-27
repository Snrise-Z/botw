#include "Game/Actor/AI/behaviorSandwormTeraUpdateTypeSetter.h"

#include "Game/Actor/actSandworm.h"

namespace uking::behavior {

SandwormTeraUpdateTypeSetter::SandwormTeraUpdateTypeSetter(const InitArg& arg) : Behavior(arg) {}

SandwormTeraUpdateTypeSetter::~SandwormTeraUpdateTypeSetter() = default;

bool SandwormTeraUpdateTypeSetter::init_(sead::Heap*) {
    return true;
}

void SandwormTeraUpdateTypeSetter::enter() {
    auto* worm = sead::DynamicCast<act::Sandworm>(mActor);
    if (!worm)
        return;

    using Type = act::Sandworm::TerrainUpdateType;
    switch (*mUpdateType) {
    case 0:
        worm->setTerrainUpdateType(Type::Actor);
        break;
    case 1:
        worm->setTerrainUpdateType(Type::Bone);
        break;
    default:
        worm->setTerrainUpdateType(Type::Automatic);
        break;
    }
}

void SandwormTeraUpdateTypeSetter::calc() {}

void SandwormTeraUpdateTypeSetter::leave() {
    if (auto* worm = sead::DynamicCast<act::Sandworm>(mActor))
        worm->setTerrainUpdateType(act::Sandworm::TerrainUpdateType::Automatic);
}

void SandwormTeraUpdateTypeSetter::loadParams() {
    getS32(&mUpdateType, "UpdateType");
}

}  // namespace uking::behavior
