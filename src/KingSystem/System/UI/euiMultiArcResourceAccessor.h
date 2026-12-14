#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/ui2d/ui2d_ResourceAccessor.h"

namespace nn::gfx {
class ResTextureFile;
}

namespace eui {

class ArcResourceMgr;

/// Resource accessor that looks up assets in the archives held by an ArcResourceMgr.
class MultiArcResourceAccessor : public nn::ui2d::ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::ResourceAccessor)

    bool isArchiveAttached(void* data);
    void attachArchive(void* data, nn::gfx::ResTextureFile* file);

    ArcResourceMgr* mArcResourceMgr;  // 0x08

private:
    u8 _10[0x48 - 0x10];  // 0x10
};

KSYS_CHECK_SIZE_NX150(MultiArcResourceAccessor, 0x48);

}  // namespace eui
