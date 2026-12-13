#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace eft {

/// A pair of xlink handles (an ELink and an SLink) that is used to control one effect instance.
/// Only the members and methods used by decompiled code are modelled.
class Effect {
public:
    void fadeXLink();
    bool isValid() const;
    void setMtx(const sead::Matrix34f& mtx);
    void setPos(const sead::Vector3f& pos);

    xlink2::HandleELink mELink;  // 0x00
    xlink2::HandleSLink mSLink;  // 0x10
};
KSYS_CHECK_SIZE_NX150(Effect, 0x20);

}  // namespace eft

namespace ksys::eft {

/// Searches for the ELink asset `asset_key_name` on `actor`'s ELink user instance and emits it.
/// Returns an empty handle if the actor has no ELink user instance.
xlink2::HandleELink searchAndEmitELink(ksys::act::Actor* actor, const char* asset_key_name);

}  // namespace ksys::eft
