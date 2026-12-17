#include "gsys/gsysModelDynamicEnvInfo.h"

#include <lght/aglLocalLightMapObj.h>

namespace gsys {

ModelDynamicEnvInfo::ModelDynamicEnvInfo() {
    mLocalLightMapObj = nullptr;
    mReferenceLocalLightMapObj = nullptr;
    // The light probe data and the light map parameters both have to be sent on the first update.
    mFlags = 0x02 | 0x04;
    mLightMapIndex = -1;
}

ModelDynamicEnvInfo::~ModelDynamicEnvInfo() {
    if (mLocalLightMapObj != nullptr)
        delete mLocalLightMapObj;
}

// NON_MATCHING: the library declares agl::lght::LocalLightMapObj::CreateArg::~CreateArg() out of
// line, so the compiler emits a call to that empty destructor after initialize() while the
// original, whose destructor is defined inline in the header, drops the call.
bool ModelDynamicEnvInfo::createLocalLightMapObj(sead::Heap* heap) {
    if (mReferenceLocalLightMapObj == nullptr) {
        agl::lght::LocalLightMapObj* obj = new (heap) agl::lght::LocalLightMapObj();
        agl::lght::LocalLightMapObj::CreateArg arg;
        obj->initialize(arg, heap);
        mLocalLightMapObj = obj;
        mReferenceLocalLightMapObj = obj;
    }

    return true;
}

bool ModelDynamicEnvInfo::setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj,
                                                       bool enabled) {
    // The light map object this model created itself is dropped as soon as another model's light
    // map object is referenced, unless it is that very object.
    if (mLocalLightMapObj != nullptr && mLocalLightMapObj != obj) {
        delete mLocalLightMapObj;
        mLocalLightMapObj = nullptr;
    }

    if (enabled) {
        mReferenceLocalLightMapObj = obj;
        return true;
    }

    return false;
}

}  // namespace gsys
