#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

namespace agl::lght {
class LocalLightMapObj;
}

namespace gsys {

/// The dynamic environment information of a model draw object.
///
/// Only the parts needed by the decompiled gsys::ModelDrawObj code are modelled so far.
class ModelDynamicEnvInfo : public sead::hostio::Node {
public:
    ModelDynamicEnvInfo();
    virtual ~ModelDynamicEnvInfo();

    void setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj, bool enabled);

    const agl::lght::LocalLightMapObj* getReferenceLocalLightMapObj() const {
        return mReferenceLocalLightMapObj;
    }

private:
    void* _08;                                                      // 0x08
    const agl::lght::LocalLightMapObj* mReferenceLocalLightMapObj;  // 0x10
    u16 mFlags;                                                     // 0x18
};

}  // namespace gsys
