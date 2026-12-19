#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Binds the reins bones on the horse the reins actor is attached to.
class HorseReinsMultiBoneActorBind : public ksys::act::MultiBoneActorBind20 {
public:
    HorseReinsMultiBoneActorBind() = default;

    /// Updates the bone bindings. (0x7100e55c9c)
    void update(sead::Matrix34f* mtx) override;
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override { return false; }

private:
    /// Key for the "Reins_Root" bone.
    /* 0xe98 */ gsys::BoneAccessKeyEx mReinsRootKey;
    /// Key for the "Bit" bone.
    /* 0xed0 */ gsys::BoneAccessKeyEx mBitKey;
};
KSYS_CHECK_SIZE_NX150(HorseReinsMultiBoneActorBind, 0xf08);

}  // namespace uking::action
