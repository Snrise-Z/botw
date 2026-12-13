#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}
namespace al {
class ByamlIter;
}
namespace gsys {
class CameraAnimation;
}

namespace ksys::evt {

class CameraSystem {
public:
    CameraSystem(sead::Heap* heap);
    virtual ~CameraSystem();

    void init(const char* name, const al::ByamlIter& iter, ksys::res::Handle* packHandle);

    /// Updates the scene matrix used by the active demo camera.
    void setSceneName(const sead::SafeString& scene_name, const sead::Matrix34f& mtx);

    bool invoked(void*);
    bool finishLoad();

    /// Camera object created from a loaded camera resource.
    class Camera {
    public:
        Camera() = default;

    private:
        void* _0 = nullptr;                                // 0x00
        void* _8 = nullptr;                                // 0x08
        sead::Matrix34f mMatrix = sead::Matrix34f::ident;  // 0x10
        ksys::act::BaseProcLink mLink;                     // 0x40
        void* _50 = nullptr;                               // 0x50
        u32 _58 = 0;                                       // 0x58
        u8 _5c[0x74 - 0x5c];                               // 0x5c
        u32 _74 = 0;                                       // 0x74
        u32 _78 = 0;                                       // 0x78
        f32 _7c = -1.0f;                                   // 0x7c
        u8 _80[0x100 - 0x80];                              // 0x80
        bool _100 = true;                                  // 0x100
        bool _101 = false;                                 // 0x101
        u8 _102[0x108 - 0x102];                            // 0x102
        sead::FixedSafeString<128> mName;                  // 0x108
    };
    KSYS_CHECK_SIZE_NX150(Camera, 0x1a0);

private:
    u32 mStatus = 0;                                        // 0x08
    sead::Buffer<ksys::res::Handle> mHandles;               // 0x10
    sead::Buffer<sead::FixedSafeString<32>> mNames;         // 0x20
    s32 mNumHandles = 0;                                    // 0x30
    u8 _34[0x238 - 0x34];                                   // 0x34
    u32 _238 = 0;                                           // 0x238
    sead::Heap* mHeap = nullptr;                            // 0x240
    sead::FixedSafeString<32> mName;                        // 0x248
    sead::Matrix34f mMatrix;                                // 0x280
    gsys::CameraAnimation* mCameraAnimation = nullptr;      // 0x2b0
    Camera* mCameraObject = nullptr;                        // 0x2b8
    Camera* mObject = nullptr;                              // 0x2c0
    sead::Delegate1R<CameraSystem, void*, bool> mDelegate;  // 0x2c8
};
KSYS_CHECK_SIZE_NX150(CameraSystem, 0x2e8);

/// @return whether @a action_name is the name of one of the camera animation demo actions.
bool isCameraAnimAction(const sead::SafeString& action_name);

/// @return whether @a actor_name is the name of a camera actor.
bool isCameraActor(const sead::SafeString& actor_name);

}  // namespace ksys::evt
