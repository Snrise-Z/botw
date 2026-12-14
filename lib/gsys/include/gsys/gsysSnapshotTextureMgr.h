#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

/// The manager that owns the scene's snapshot textures.
class SnapshotTextureMgr : public sead::hostio::Node {
public:
    SnapshotTextureMgr();
    ~SnapshotTextureMgr();

    void initialize(s32 num_textures, sead::Heap* heap);
    void updateGPU();

private:
    u8 _08[0x4138 - 0x08];  // 0x08
};
KSYS_CHECK_SIZE_NX150(SnapshotTextureMgr, 0x4138);

}  // namespace gsys
