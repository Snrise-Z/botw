#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Bone bind used by HorseReinsDefaultAction. Only the layout is known so far.
class HorseReinsMultiBoneActorBind : public ksys::act::MultiBoneActorBind20 {
public:
    HorseReinsMultiBoneActorBind() = default;

private:
    gsys::BoneAccessKeyEx mReinsRootKey;
    gsys::BoneAccessKeyEx mHorseBitKey;
};
KSYS_CHECK_SIZE_NX150(HorseReinsMultiBoneActorBind, 0xf08);

}  // namespace uking::action
