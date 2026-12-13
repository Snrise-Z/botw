#include "gsys/gsysLightResMgr.h"

#include <prim/seadScopedLock.h>

#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysLightRigObj.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysSpotLight.h"

namespace gsys {

template <typename T>
LightResMgr<T>::~LightResMgr() {
    mFreeList.freeBuffer();
    mUsedList.freeBuffer();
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
