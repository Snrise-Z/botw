#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>

#include "gsys/gsysLightRigObj.h"

namespace gsys {

class Model;

template <typename T>
class LightResMgr {
public:
    using Light = typename T::Light;

    virtual ~LightResMgr();

    /// Returns whether the rig object was found and moved to the free list.
    bool free(LightRigObj<Light>* rig);
    void free(T* rig, Model* model, int index);

    /// Takes the last rig object of the free list, moves it to the used list, binds it to \a rig
    /// and enables it. Returns nullptr when the free list is empty.
    LightRigObj<Light>* alloc(T* rig) {
        auto lock = sead::makeScopedLock(mCS);
        LightRigObj<Light>* obj = mFreeList.popBack();
        if (obj != nullptr) {
            mUsedList.pushBack(obj);
            obj->mRig = rig;
            obj->setEnable(true);
        }
        return obj;
    }

private:
    friend class ModelSceneGI;

    sead::PtrArray<LightRigObj<Light>> mFreeList;  // 0x8
    sead::PtrArray<LightRigObj<Light>> mUsedList;  // 0x18
    sead::CriticalSection mCS;                     // 0x28
};

}  // namespace gsys
