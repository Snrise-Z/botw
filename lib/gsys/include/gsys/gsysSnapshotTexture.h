#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>
#include <gfx/seadCamera.h>
#include <math/seadVector.h>

#include <gsys/gsysSnapshotTextureList.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

class Model;
class SnapshotTextureMgr;

/// A snapshot texture that can be drawn by the snapshot texture manager.
class SnapshotTexture {
public:
    SnapshotTexture();
    ~SnapshotTexture();

    /// Unlinks the texture from the manager's list.
    void initialize();
    /// Re-registers the texture and copies the camera data used for the snapshot.
    void retake();
    /// Whether the texture is currently allowed to be drawn.
    bool checkEnableToDraw();
    /// Requests a draw for every model whose snapshot is captured by this texture.
    void requestDrawAll();

private:
    friend class SnapshotTextureMgr;

    u8 _0[0x28];                    // 0x000
    bool mIsLinked = false;         // 0x028
    u8 _29[0x40 - 0x29];            // 0x029
    sead::PtrArray<Model> mModels;  // 0x040
    /// Camera pose that retake() copies into mCamera before refreshing its view matrix.
    sead::Vector3f mPos;                   // 0x050
    sead::Vector3f mAt;                    // 0x05c
    u8 _68[0x88 - 0x68];                   // 0x068
    sead::LookAtCamera mCamera;            // 0x088
    SnapshotTextureMgr* mMgr;              // 0x0e8
    u8 _f0[0x160 - 0xf0];                  // 0x0f0
    sead::ListNode mListNode0;             // 0x160
    u8 _170[0x178 - 0x170];                // 0x170
    SnapshotTextureList* mListNodeOwner0;  // 0x178
    sead::ListNode mListNode1;             // 0x180
    u8 _190[0x198 - 0x190];                // 0x190
    SnapshotTextureList* mListNodeOwner1;  // 0x198
    u8 _1a0[0x200 - 0x1a0];                // 0x1a0
};
KSYS_CHECK_SIZE_NX150(SnapshotTexture, 0x200);

}  // namespace gsys
