#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>

namespace gsys {

class Model;
class SnapshotTexture;

/// The intrusive list a SnapshotTexture is linked into while it is registered with a
/// SnapshotTextureMgr.
class SnapshotTextureList : public sead::ListImpl {
public:
    using sead::ListImpl::erase;
};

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
    u8 _0[0x28];                          // 0x000
    bool mIsInitialized = false;          // 0x028
    u8 _29[0x40 - 0x29];                  // 0x029
    sead::PtrArray<Model> mModels;        // 0x040
    u8 _50[0xe8 - 0x50];                  // 0x050
    class SnapshotTextureMgr* mMgr;       // 0x0e8
    u8 _f0[0x160 - 0xf0];                 // 0x0f0
    sead::ListNode mListNode;             // 0x160
    u8 _170[0x178 - 0x170];               // 0x170
    SnapshotTextureList* mListNodeOwner;  // 0x178
};

}  // namespace gsys
