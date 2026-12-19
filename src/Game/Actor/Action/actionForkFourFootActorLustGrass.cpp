#include "Game/Actor/Action/actionForkFourFootActorLustGrass.h"
#include "KingSystem/ActorSystem/AS/ASEventList.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkFourFootActorLustGrass::ForkFourFootActorLustGrass(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

// NON_MATCHING: the compiler-generated destructor materialises the addresses of the four bone key
// handles in different registers, so it needs a smaller prologue than the original; the destruction
// order and every call are identical.
ForkFourFootActorLustGrass::~ForkFourFootActorLustGrass() = default;

bool ForkFourFootActorLustGrass::init_(sead::Heap* heap) {
    gsys::Model* model = getActor()->getModel();
    if (model) {
        mNode1Handle.search(model, mNode1Name_s);
        mNode2Handle.search(model, mNode2Name_s);
        mNode3Handle.search(model, mNode3Name_s);
        mNode4Handle.search(model, mNode4Name_s);
    }

    mNodeIndices[0] = -1;
    mNodeIndices[1] = -1;
    mNodeIndices[2] = -1;
    mNodeIndices[3] = -1;

    return true;
}

void ForkFourFootActorLustGrass::enter_(ksys::act::ai::InlineParamPack* params) {
    mRadii.x = *mMinRadius_s;
    mRadii.y = *mMinRadius_s;
    mRadii.z = *mMinRadius_s;
    mRadii.w = *mMinRadius_s;
    mEventFlags = 0;
    mFlags.set(Flag::Changeable);
}

void ForkFourFootActorLustGrass::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkFourFootActorLustGrass::loadParams_() {
    getStaticParam(&mMaxRadius_s, "MaxRadius");
    getStaticParam(&mMinRadius_s, "MinRadius");
    getStaticParam(&mNode1Name_s, "Node1Name");
    getStaticParam(&mNode2Name_s, "Node2Name");
    getStaticParam(&mNode3Name_s, "Node3Name");
    getStaticParam(&mNode4Name_s, "Node4Name");
    getStaticParam(&mWorldOffset_s, "WorldOffset");
    getStaticParam(&mRadSpd_s, "RadSpd");
    getAITreeVariable(&mGanonBeastGrudgeMarkMgr_a, "GanonBeastGrudgeMarkMgr");
}

void ForkFourFootActorLustGrass::calc_() {
    mEventFlags = 0;

    ksys::act::Actor* actor = getActor();
    if (!actor->getModel())
        return;

    ksys::as::ASEventList list;
    if (!actor->getASList()->collectASEvents(&list, 6, 0, 0,
                                             &ksys::as::collectASEventsForFourthSlot, 0, true))
        return;

    for (s32 i = 0; i < list.mCount; ++i) {
        // The original tests whether the first event's name is empty, while the bit for a named
        // event is derived from the leading digit of the current event's name.
        if (list.mEvents[0].mName.isEmpty())
            mEventFlags |= 1;
        else
            mEventFlags |= 1 << static_cast<s8>(list.mEvents[i].mName.at(0) - '0');
    }
}

bool ForkFourFootActorLustGrass::hasUpdateForPreDeleteCb() {
    return true;
}

bool ForkFourFootActorLustGrass::updateForPreDelete() {
    uking::act::deleteActorPool(&mActorPool);
    return true;
}

}  // namespace uking::action
