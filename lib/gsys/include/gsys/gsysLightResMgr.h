#pragma once

#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>

namespace gsys {

class Model;

template <typename T>
class LightRigObj;

template <typename T>
class LightResMgr {
public:
    using Light = typename T::Light;

    virtual ~LightResMgr();

    /// Returns whether the rig object was found and moved to the free list.
    bool free(LightRigObj<Light>* rig);
    void free(T* rig, Model* model, int index);

private:
    friend class ModelSceneGI;

    sead::PtrArray<LightRigObj<Light>> mFreeList;  // 0x8
    sead::PtrArray<LightRigObj<Light>> mUsedList;  // 0x18
    sead::CriticalSection mCS;                     // 0x28
};

}  // namespace gsys
