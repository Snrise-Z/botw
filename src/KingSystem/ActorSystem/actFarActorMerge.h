#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class FarActorMerge {
public:
    FarActorMerge();
    ~FarActorMerge();

    void cleanup();
    void loadStuff();
    void stubbed(const sead::SafeString& map_type, sead::Heap* heap);

private:
    bool _0;
    s32 _4;
    res::Handle mRes;  // 0x08
    void* _58;
    void* _60;
    s32 _68;
    void* _70;
};

KSYS_CHECK_SIZE_NX150(FarActorMerge, 0x78);

}  // namespace ksys::act
