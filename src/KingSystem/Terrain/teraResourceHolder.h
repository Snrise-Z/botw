#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include "KingSystem/Terrain/teraImageResourceHandle.h"

namespace ksys::tera {

class HeldResource;
class HeldUnit;

// Holds the resources referenced by an unload request.
class ResourceHolder {
public:
    u8 _0[0x40];                            // 0x00
    ImageResourceHandle mHandle1;           // 0x40
    ImageResourceHandle mHandle2;           // 0x60
    u8 _80[0x08];                           // 0x80
    sead::TList<HeldResource*> mResources;  // 0x88
    sead::TList<HeldUnit*> mUnits;          // 0xa0
};

}  // namespace ksys::tera
