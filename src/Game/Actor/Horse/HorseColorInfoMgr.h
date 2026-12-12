#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <prim/seadDelegate.h>
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Thread/ManagedTask.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace uking {

// Manages the color and material information of horses.
class HorseColorInfoMgr {
    HorseColorInfoMgr() { mTaskDelegate.bind(this, &HorseColorInfoMgr::loadResources); }
    SEAD_SINGLETON_DISPOSER(HorseColorInfoMgr)

public:
    virtual ~HorseColorInfoMgr();

    bool loadResources(void* arg);

private:
    u8 mFlags = 0;                                                   // 0x28
    u8 _29 = 0;                                                      // 0x29
    s32 mState = 0;                                                  // 0x2c
    sead::ExpHeap* mModelHeap = nullptr;                             // 0x30
    gsys::Model* mBodyModel = nullptr;                               // 0x38
    gsys::Model* mManeModel = nullptr;                               // 0x40
    ksys::res::ResDerived mBodyRes;                                  // 0x48
    ksys::res::ResDerived mManeRes;                                  // 0x98
    ksys::res::ResDerived mManeAnimRes;                              // 0xe8
    sead::Delegate1R<HorseColorInfoMgr, void*, bool> mTaskDelegate;  // 0x138
    ksys::ManagedTask mTask{
        sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0x158
};
KSYS_CHECK_SIZE_NX150(HorseColorInfoMgr, 0x218);

}  // namespace uking
