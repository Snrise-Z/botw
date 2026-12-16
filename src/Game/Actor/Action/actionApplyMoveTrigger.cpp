#include "Game/Actor/Action/actionApplyMoveTrigger.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::action {

ApplyMoveTrigger::ApplyMoveTrigger(const InitArg& arg) : ksys::act::ai::Action(arg) {
    mTrigger.init();
    mIsTriggered = false;
}

ApplyMoveTrigger::~ApplyMoveTrigger() = default;

bool ApplyMoveTrigger::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the logic and the operations performed are identical; clang orders the copies of
// the home matrix's elements into the two locals differently, so the two copies are grouped
// instead of being interleaved. Codegen only.
void ApplyMoveTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f force;
    sead::Vector3f pos;
    sead::Matrix34f mtx;
    getActor()->getHomeMtx(&mtx);

    force = mtx.getBase(2) * *mApplyForceValue_m;
    pos = mtx.getTranslation();

    switch (*mForceType_m) {
    case 0:
        mTrigger.set(0, force * (1.0f / 30.0f), nullptr, true);
        break;
    case 1:
        mTrigger.set(1, force * (1.0f / 30.0f), &pos, true);
        break;
    case 2:
        mTrigger.set(0, force, nullptr, false);
        break;
    case 3:
        mTrigger.set(1, force, &pos, false);
        break;
    }

    mIsTriggered = false;
}

void ApplyMoveTrigger::leave_() {
    ksys::act::ai::Action::leave_();
}

void ApplyMoveTrigger::loadParams_() {
    getStaticParam(&mIsOnDebugDraw_s, "IsOnDebugDraw");
    getMapUnitParam(&mTriggerType_m, "TriggerType");
    getMapUnitParam(&mForceType_m, "ForceType");
    getMapUnitParam(&mApplyForceValue_m, "ApplyForceValue");
}

// NON_MATCHING: the logic and the operations performed are identical; clang orders the copies of
// the home matrix's elements into the two locals differently (the two copies are grouped instead
// of interleaved) and reloads the size of the object buffer instead of keeping it in a
// callee-saved register. Codegen only.
void ApplyMoveTrigger::calc_() {
    auto* actor = getActor();

    sead::Vector3f force;
    sead::Vector3f pos;
    sead::Matrix34f mtx;
    actor->getHomeMtx(&mtx);

    force = mtx.getBase(2) * *mApplyForceValue_m;
    pos = mtx.getTranslation();

    switch (*mForceType_m) {
    case 0:
        mTrigger.set(0, force * (1.0f / 30.0f), nullptr, true);
        break;
    case 1:
        mTrigger.set(1, force * (1.0f / 30.0f), &pos, true);
        break;
    case 2:
        mTrigger.set(0, force, nullptr, false);
        break;
    case 3:
        mTrigger.set(1, force, &pos, false);
        break;
    }

    // The trigger is only fired once when its type is 0.
    if (*mTriggerType_m == 0 && mIsTriggered)
        return;

    if (!actor->checkBasicSig())
        return;

    actor->refreshState();

    auto* object = actor->getMapObject();
    if (!object)
        return;

    auto* link_data = object->getLinkData();
    if (!link_data)
        return;

    auto& objects = link_data->mObjects;
    for (s32 i = 0; i < objects.size(); ++i) {
        auto* other = objects[i];
        if (!other)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        other->getActorWithAccessor(accessor);
        if (!accessor.hasProc() || !accessor.isStateCalc())
            continue;

        mTrigger.sendMessage(actor, &accessor, false);
        mIsTriggered = true;
    }
}

}  // namespace uking::action
