#include "Game/Actor/AI/behaviorSandwormTeraShapeChanger.h"

#include "Game/Actor/actSandworm.h"

namespace uking::behavior {

SandwormTeraShapeChanger::SandwormTeraShapeChanger(const InitArg& arg) : Behavior(arg) {}

SandwormTeraShapeChanger::~SandwormTeraShapeChanger() = default;

bool SandwormTeraShapeChanger::init_(sead::Heap*) {
    return true;
}

void SandwormTeraShapeChanger::enter() {
    changeShape(true);
}

void SandwormTeraShapeChanger::calc() {}

void SandwormTeraShapeChanger::leave() {
    changeShape(false);
}

inline void SandwormTeraShapeChanger::changeShape(bool entering) {
    const s32 index = entering ? *mEnterShapeIdx : *mLeaveShapeIdx;
    auto* worm = sead::DynamicCast<act::Sandworm>(mActor);
    if (!worm)
        return;

    if (entering) {
        mSavedShape = worm->getTerrainShape();
    } else if (*mIsSetCurrentShape) {
        worm->setTerrainShape(mSavedShape);
        return;
    }

    // AI parameter indices are not the shape IDs stored by the actor.
    switch (index) {
    case 0:
        worm->setTerrainShape(4);
        break;
    case 1:
        worm->setTerrainShape(1);
        break;
    case 2:
        worm->setTerrainShape(0);
        break;
    case 3:
        worm->setTerrainShape(2);
        break;
    case 4:
        worm->setTerrainShape(3);
        break;
    }
}

void SandwormTeraShapeChanger::loadParams() {
    getS32(&mEnterShapeIdx, "EnterShapeIdx");
    getS32(&mLeaveShapeIdx, "LeaveShapeIdx");
    getBool(&mIsSetCurrentShape, "IsSetCurrentShape");
}

}  // namespace uking::behavior
