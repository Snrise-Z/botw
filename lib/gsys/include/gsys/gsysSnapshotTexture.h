#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>
#include <gfx/seadCamera.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <gsys/gsysSnapshotTextureList.h>

#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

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

    u8 _0[0x28];             // 0x000
    bool mIsLinked = false;  // 0x028
    u8 _29[0x30 - 0x29];     // 0x029
    /// The texture the snapshot is taken with; it sets the size of the snapshot buffers.
    agl::TextureData* mTextureData;  // 0x030
    u8 _38[0x40 - 0x38];             // 0x038
    sead::PtrArray<Model> mModels;   // 0x040
    /// Camera pose that retake() copies into mCamera before refreshing its view matrix.
    sead::Vector3f mPos;  // 0x050
    sead::Vector3f mAt;   // 0x05c
    /// The parameters of the perspective projection used while mUseDirectView is not set.
    f32 mNear;            // 0x068
    f32 mFar;             // 0x06c
    f32 mFovyRad;         // 0x070
    u8 _74[0x88 - 0x74];  // 0x074
    /// Look-at camera whose matrix is the view matrix that goes with the perspective projection
    /// built from mNear, mFar and mFovyRad; retake() updates its pose.
    sead::LookAtCamera mCamera;  // 0x088
    SnapshotTextureMgr* mMgr;    // 0x0e8
    /// The camera matrix used instead of the view matrix of mCamera while mUseDirectView is set.
    sead::Matrix34f mDirectViewMatrix;  // 0x0f0
    /// The projection matrix used instead of the perspective projection while mUseDirectView is
    /// set.
    sead::Matrix44f mDirectProjectionMatrix;  // 0x120
    sead::ListNode mListNode0;                // 0x160
    u8 _170[0x178 - 0x170];                   // 0x170
    SnapshotTextureList* mListNodeOwner0;     // 0x178
    sead::ListNode mListNode1;                // 0x180
    u8 _190[0x198 - 0x190];                   // 0x190
    SnapshotTextureList* mListNodeOwner1;     // 0x198
    u8 _1a0[0x1fb - 0x1a0];                   // 0x1a0
    /// True if the texture overrides the manager's view with its own camera and projection.
    bool mUseDirectView;     // 0x1fb
    u8 _1fc[0x200 - 0x1fc];  // 0x1fc
};
KSYS_CHECK_SIZE_NX150(SnapshotTexture, 0x200);

}  // namespace gsys
