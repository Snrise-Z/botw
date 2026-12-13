#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {
class System;
}

namespace uking {

class TerrainScene {
    TerrainScene() = default;
    SEAD_SINGLETON_DISPOSER(TerrainScene)

public:
    void init(sead::Heap* heap);
    void createTeraSystem();
    void loadTscb(s32 type, const sead::SafeString& stage_name);

    ksys::tera::System* getTeraSystem() const;

private:
    ksys::res::Handle mResHandle;                // 0x20
    ksys::tera::System* mTeraSystem = nullptr;   // 0x70
    sead::ExpHeap* mHeap = nullptr;              // 0x78
    s32 mTscbType = 3;                           // 0x80
    sead::FixedSafeString<32> mTscbName;         // 0x88
    sead::FixedSafeString<32> mCurrentTscbName;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(TerrainScene, 0xf8);

}  // namespace uking
