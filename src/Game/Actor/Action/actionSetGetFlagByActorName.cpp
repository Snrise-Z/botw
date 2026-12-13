#include "Game/Actor/Action/actionSetGetFlagByActorName.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SetGetFlagByActorName::SetGetFlagByActorName(const InitArg& arg) : SetFlag(arg) {}

// The SafeString members are destroyed explicitly so that the class vtable is materialised
// before the base destructor runs, matching the original; their destructors are otherwise no-ops.
SetGetFlagByActorName::~SetGetFlagByActorName() {
    mGetFlagName.~FixedSafeString<128>();
    mActorName_d.~SafeStringBase();
}

bool SetGetFlagByActorName::init_(sead::Heap* heap) {
    return SetFlag::init_(heap);
}

// NON_MATCHING: the compiler hoists the first frame-restore load ahead of the boolean
// normalisation of the base call's result; instruction scheduling only.
bool SetGetFlagByActorName::oneShot_() {
    const sead::SafeString item_tags = uking::act::getCanGetItemTags();
    sead::FixedSafeString<32> tag;
    for (auto it = item_tags.tokenBegin(","); !(it == item_tags.tokenEnd(",")); ++it) {
        it.get(&tag);
        if (ksys::act::hasTag(mActorName_d, tag))
            return SetFlag::oneShot_();
    }
    return false;
}

void SetGetFlagByActorName::makeGetFlagName() {
    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, mActorName_d))
        name.copy(mActorName_d);
    mGetFlagName.format("IsGet_%s", name.cstr());
}

sead::SafeString* SetGetFlagByActorName::getFlagName() {
    return &mGetFlagName;
}

void SetGetFlagByActorName::loadParams_() {
    SetFlag::loadParams_();
    getDynamicParam(&mActorName_d, "ActorName");
}

}  // namespace uking::action
