#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai::npc_threat {

using TrackedLinks = sead::SafeArray<ksys::act::BaseProcLink, 10>;

/// The initial count limits the scan, but the sensor and its pool may change between sources.
inline ksys::act::AwarenessSource* getSenseSource(const ksys::act::AwarenessInstance& awareness,
                                                  s32 index) {
    auto* sensor = awareness.mSenseSensor;
    if (!sensor || index >= sensor->getSourcePool().getNumSources())
        return nullptr;
    return sensor->getSourcePool().getSource(index);
}

}  // namespace uking::ai::npc_threat
