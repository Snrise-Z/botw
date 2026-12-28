#include "Game/Actor/AI/aiForestGiantRoot.h"

#include <prim/seadFormatPrint.h>
#include "Game/Actor/AI/aiGiantParts.h"

namespace uking::ai {

// NON_MATCHING: the compiler stores the first contact callback's vtable before computing the
// second address point, reusing one register for both. Both callbacks get the same mass limit.
ForestGiantRoot::ForestGiantRoot(const InitArg& arg) : EnemyRoot(arg), mNecklace(mActor) {}

ForestGiantRoot::~ForestGiantRoot() {
    deleteWeakPointPartsActors();
}

// NON_MATCHING: the formatter's 64-byte format-mark buffer is twice the original size. This
// shifts the name, index and accessor on the stack without changing their lifetimes.
void ForestGiantRoot::deleteWeakPointPartsActors() {
    giant::deleteWeakPointActors(mActor);
}

bool ForestGiantRoot::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void ForestGiantRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void ForestGiantRoot::leave_() {
    mNecklace.leave();
    EnemyRoot::leave_();
}

// NON_MATCHING: the larger format-mark buffer shifts the stack locals and adds a saved register.
// The four formatted keys and all parameter lookups are unchanged.
void ForestGiantRoot::loadParams_() {
    EnemyRoot::loadParams_();
    sead::FixedSafeString<64> name;
    for (u32 i = 0; i < u32(mWeakPointNodes.size()); ++i) {
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "WeakPointNode%d", i;
            formatter.flush();
        }
        getStaticParam(&mWeakPointNodes[i], name);
    }
    getStaticParam(&mIsDamageToEnemy_s, "IsDamageToEnemy");
    getAITreeVariable(&mIgnoreGiantArmorCondition_a, "IgnoreGiantArmorCondition");
    getAITreeVariable(&mGiantNecklaceUnit_a, "GiantNecklaceUnit");
    mNecklace.loadParams(this);
}

bool ForestGiantRoot::handleMessage_(const ksys::Message& message) {
    if (mNecklace.handleMessage(message))
        return true;
    return EnemyRoot::handleMessage_(message);
}

}  // namespace uking::ai
