#include "Game/Actor/Action/actionSetGetFlag.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SetGetFlag::SetGetFlag(const InitArg& arg) : SetFlag(arg) {}

SetGetFlag::~SetGetFlag() {
    mGetFlagName.~FixedSafeString<128>();
}

bool SetGetFlag::init_(sead::Heap* heap) {
    return SetFlag::init_(heap);
}

bool SetGetFlag::oneShot_() {
    if (ksys::act::hasOneTagAtLeast(getActor(), uking::act::getCanGetItemTags()))
        return SetFlag::oneShot_();

    return false;
}

void SetGetFlag::makeGetFlagName() {
    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, getActor()->getName()))
        name.copy(getActor()->getName());
    mGetFlagName.format("IsGet_%s", name.cstr());
}

sead::SafeString* SetGetFlag::getFlagName() {
    return &mGetFlagName;
}

void SetGetFlag::loadParams_() {
    SetFlag::loadParams_();
}

}  // namespace uking::action
