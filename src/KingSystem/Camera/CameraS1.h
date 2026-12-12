#pragma once

#include <gfx/seadProjection.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Camera/LookAtCameraSwitcher.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class LookAtCamera;
}

namespace ksys {

/// One of the cameras managed by CameraMgr.
class CameraS1 : public sead::hostio::Node {
public:
    CameraS1(s32 id);
    virtual ~CameraS1();

    void set(s32 id);
    sead::LookAtCamera* getLookAtCamera() const;

private:
    s32 mId = -1;                             // 0x08
    sead::PerspectiveProjection mProjection;  // 0x10
    LookAtCameraSwitcher mSwitcher;           // 0xd0
};
KSYS_CHECK_SIZE_NX150(CameraS1, 0xf0);

}  // namespace ksys
