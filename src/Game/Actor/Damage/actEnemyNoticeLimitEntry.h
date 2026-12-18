#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An enemy that counts towards the noticing limit. The entries of an EnemyNoticeLimitList are
/// sorted by distance, closest first.
struct EnemyNoticeLimitEntry {
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /// Distance between the enemy and its target.
    /* 0x10 */ f32 mDistance = 0.0f;
    /// Whether the enemy was inside the camera frustum the last time the list was updated.
    /* 0x14 */ bool mInFrustum = false;
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimitEntry, 0x18);

}  // namespace uking::act
