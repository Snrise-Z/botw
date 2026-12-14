#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace agl::lght {

/// The light map manager. The real class lives in Nintendo's agl library, which is not part of
/// this repository, so only the create argument the decompiled callers need is declared here.
class LightMapMgr {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

    private:
        u32 mNumViews;            // 0x08
        u32 mLightMapSizeSphere;  // 0x0c
        u32 mLightMapCube;        // 0x10
        u32 mLightMapTotalNum;    // 0x14
        u32 mMaxLightMapObjNum;   // 0x18
        u32 _1c;                  // 0x1c
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x20);
};

}  // namespace agl::lght
