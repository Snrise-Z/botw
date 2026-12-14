#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2EventELink.h>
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
    /// Returns whether the effect's ELink (0), SLink (1) or both (2) handles are valid.
    bool isValid(s32 link_type) const;
    void setMtx(const sead::Matrix34f& mtx);
    void setPos(const sead::Vector3f& pos);

    /// Places the ELink emitter at @a mtx without touching the SLink emitter.
    void setMtxELink(const sead::Matrix34f& mtx) {
        auto* event = static_cast<xlink2::EventELink*>(mELink.getEvent());
        if (event == nullptr || event->getCreateId() != u32(mELink.getCreateId()))
            return;

        // EventELink keeps its delay emit parameters private, so compute their address instead
        // of accessing the member directly. They follow the Event base subobject.
        auto& param = *reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(
            reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
        param.matrix34f = mtx;
        param.scale.set(1.0f, 1.0f, 1.0f);
        param.flag1.setBit(3);
    }

    xlink2::HandleELink mELink;  // 0x00
    xlink2::HandleSLink mSLink;  // 0x10
};
KSYS_CHECK_SIZE_NX150(Effect, 0x20);

}  // namespace eft

/// Emits the effect `name` on `effect` and plays its associated sound.
/// The body (0x7101241168) has not been decompiled yet; only its signature is known.
void playEffectMaybe(const char* name, eft::Effect* effect);

namespace ksys::eft {

/// Searches for the ELink asset `asset_key_name` on `actor`'s ELink user instance and emits it.
/// Returns an empty handle if the actor has no ELink user instance.
xlink2::HandleELink searchAndEmitELink(ksys::act::Actor* actor, const char* asset_key_name);

}  // namespace ksys::eft
