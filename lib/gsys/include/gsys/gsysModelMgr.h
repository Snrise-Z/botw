#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

class G3dResModelEx;

/// Manages the models and model scenes that are registered for rendering.
///
/// Only the members that are needed by ModelUnit have been modelled so far; the head of the
/// object is kept as raw storage because the hostio::Node base subobject has not been laid out.
class ModelMgr {
    SEAD_SINGLETON_DISPOSER(ModelMgr)
public:
    IModelMgrCallback* getCallback() const { return mCallback; }

    void editAll(const G3dResModelEx* model);

private:
    // The singleton disposer buffer is laid out at the start of the class by
    // SEAD_SINGLETON_DISPOSER, so skip the remaining bytes up to the callback.
    u8 _00[0x48];                  // 0x20
    IModelMgrCallback* mCallback;  // 0x68
};

}  // namespace gsys
