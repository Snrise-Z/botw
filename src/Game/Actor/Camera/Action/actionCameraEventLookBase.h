#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventLookBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventLookBase, CameraEvent)
public:
    explicit CameraEventLookBase(const InitArg& arg);
    ~CameraEventLookBase() override;

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    virtual void initLookTarget();
    virtual void getLookTargetMtx(sead::Matrix34f* mtx);

private:
    // 0x4c
    uking::act::CameraState mCameraState;
    // 0x84
    u8 mLookState[0x95];
    // 0x119
    u8 mLatMode;
    // 0x11a
    u8 mReviseMode;
};
KSYS_CHECK_SIZE_NX150(CameraEventLookBase, 0x120);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that derive from it (e.g. ~CameraEventLook), like in the original. The translation unit
// that owns the vtable expands it out of line so the standalone complete-object destructor is
// still emitted.
#ifndef CAMERA_EVENT_LOOK_BASE_EMIT_OUT_OF_LINE_DTOR
inline CameraEventLookBase::~CameraEventLookBase() = default;
#endif

}  // namespace uking::action
