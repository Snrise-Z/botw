#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/actCameraTargetLinkMaybe.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Camera;

/// Describes an actor that a multi-talk camera event should focus on: the "ActorSpecify"
/// parameter value and the actor's name and unique name.
struct CameraEventMultiTalkTargetInfo {
    // 0x00
    const s32* mActorSpecify = nullptr;
    // 0x08
    sead::SafeString mName;
    // 0x18
    sead::SafeString mUniqueName;
};
KSYS_CHECK_SIZE_NX150(CameraEventMultiTalkTargetInfo, 0x28);

/// A camera target for a multi-talk event that may be an actor or a map object.
class CameraEventMultiTalkTargetMaybe {
public:
    CameraEventMultiTalkTargetMaybe();

    /// Resets the target and copies the search parameters from @a info.
    void setup(const CameraEventMultiTalkTargetInfo& info);
    /// Finds the target for @a camera and updates the cached transform.
    void findAndUpdate(Camera* camera);
    /// Re-resolves the stored target link and updates the cached transform.
    void update();
    /// Copies the transform of the actor accessed by @a accessor.
    bool setFromActor(ksys::act::ActorLinkConstDataAccess* accessor);

private:
    // 0x00
    s32 mActorSpecify = -1;
    // 0x08
    sead::SafeString mName;
    // 0x18
    sead::SafeString mUniqueName;
    // 0x28
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
    // 0x58
    sead::Vector3f mPos = sead::Vector3f::zero;
    // 0x64
    sead::Vector3f mField = sead::Vector3f::zero;
    // 0x70
    CameraTargetLinkMaybe mTargetLink;
    // 0x88
    s32 mState = 0;
};
KSYS_CHECK_SIZE_NX150(CameraEventMultiTalkTargetMaybe, 0x90);

}  // namespace uking::act
