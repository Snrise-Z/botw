#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class IElementMgr;

class World {
public:
    struct InitArg {
        InitArg();

        int mMaxObjects;           // 0x0
        int mMaxElementInstances;  // 0x4
        sead::SafeString mName;    // 0x8
        IElementMgr* mElementMgr;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x20);

    static World* create(const InitArg& arg, sead::Heap* heap);
    static void destroy(World* world);
};

}  // namespace ksys::chm
