#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace uking::act {

/// A camera target: either an actor referenced by a proc link, or a pre-placed map object.
class CameraTargetLink {
public:
    /// Acquires the actor accessed by @a accessor into this link.
    void setActor(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Stores the pre-placed map object @a object as the target.
    void setPreActor(ksys::map::Object* object);

    // 0x00
    ksys::act::BaseProcLink mProcLink;
    // 0x10
    ksys::map::Object* mObject = nullptr;
    // 0x18
    s32 mType = 0;
};
KSYS_CHECK_SIZE_NX150(CameraTargetLink, 0x20);

}  // namespace uking::act
