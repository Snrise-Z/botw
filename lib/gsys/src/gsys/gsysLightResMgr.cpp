#include "gsys/gsysLightResMgr.h"

#include <prim/seadScopedLock.h>

#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysLightRigObj.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysPointLightRig.h"
#include "gsys/gsysSpotLight.h"

namespace gsys {

template <typename T>
LightResMgr<T>::~LightResMgr() {
    mFreeList.freeBuffer();
    mUsedList.freeBuffer();
}

// NON_MATCHING: the inlined indexOf scan is strength-reduced differently (the original counts
// down over the array) and its not-found check is kept as a redundant branch; the logic is
// identical.
template <typename T>
bool LightResMgr<T>::free(LightRigObj<Light>* rig) {
    auto lock = sead::makeScopedLock(mCS);
    rig->setEnable(false);
    const s32 index = mUsedList.indexOf(rig);
    if (index < 0)
        return false;
    mUsedList.erase(index);
    if (!rig)
        return false;
    rig->mRigObj.mModelUnitIndex = -1;
    rig->mRigObj.mDrawFlags2 = 0;
    rig->mRigObj.mDrawFlags = -1;
    rig->mRigObj.mFrame = 0;
    mFreeList.pushBack(rig);
    return true;
}

template <typename T>
void LightResMgr<T>::free(T* rig, Model* model, int index) {
    auto lock = sead::makeScopedLock(mCS);
    for (;;) {
        bool restart = false;
        auto end = mUsedList.end();
        for (auto it = mUsedList.begin(); it != end; ++it) {
            if (it->mRigObj.mRig == rig && model->isBounded(index, &it->mRigObj)) {
                rig->mInstances.erase(&*it);
                model->erase(index, &it->mRigObj);
                free(&*it);
                restart = true;
                break;
            }
        }
        if (!restart)
            break;
    }
}

template class LightResMgr<PointLightRig>;
template class LightResMgr<SpotLightRig>;
template class LightResMgr<MaskedSpotLightRig>;

}  // namespace gsys
