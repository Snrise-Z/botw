#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/actCameraTargetLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Camera;

/// A camera target that is not resolved yet: either an actor referenced by a proc link, or a
/// map object referenced by its index.
class CameraTargetLinkMaybe {
public:
    // 0x00
    ksys::act::BaseProcLink mProcLink;
    // 0x10
    s32 mIndex = -1;
    // 0x14
    s32 mType = 0;
};
KSYS_CHECK_SIZE_NX150(CameraTargetLinkMaybe, 0x18);

/// Resolves @a link and writes the resulting actor or map object to @a out.
void resolveTargetLink(CameraTargetLinkMaybe* link, CameraTargetLink* out);

/// Finds the event camera target of the given @a type with the given @a name and
/// @a unique_name. The result is written to @a out_target and @a out_link.
void findEventCameraTargetByType(Camera* camera, s32 type, const sead::SafeString& name,
                                 const sead::SafeString& unique_name, CameraTargetLink* out_target,
                                 CameraTargetLinkMaybe* out_link);

}  // namespace uking::act
