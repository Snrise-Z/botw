#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Controller;
class ControllerWrapperBase;
class Heap;
}  // namespace sead

namespace uking {

// TODO: incomplete. Only the singleton machinery is decompiled so far.
class MaskController {
    SEAD_SINGLETON_DISPOSER(MaskController)

    MaskController();

public:
    virtual ~MaskController();

    void calc();
    void init(sead::Heap* heap);
    sead::Controller* getController(s32 index);
    /// Returns the controller wrapper that is registered with the touch controller.
    sead::ControllerWrapperBase& getTouchControllerWrapper();

private:
    // 0x28: the rest of the class layout has not been decompiled yet.
    u8 _28[0x2a0];
};
KSYS_CHECK_SIZE_NX150(MaskController, 0x2c8);

}  // namespace uking
