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
    // 0xe98: bone access keys; what they are used for has not been decompiled yet.
    gsys::BoneAccessKeyEx _e98;
    gsys::BoneAccessKeyEx _ed0;
};
KSYS_CHECK_SIZE_NX150(HorseReinsMultiBoneActorBind, 0xf08);

}  // namespace uking::action
