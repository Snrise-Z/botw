#pragma once

#include <basis/seadTypes.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Utils/Thread/ManagedTaskHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A handle to a texture that is loaded by the texture handle manager.
class TextureHandle {
public:
    /// State flags of the handle.
    enum class Flag : u8 {
        /// Set while the handle is bound to a unit; cleared when it is released.
        InUse = 0x1,
    };

    TextureHandle();
    virtual ~TextureHandle();

    u32 getStatus() const;
    void setStatus(u32 status);
    /// Removes the handle from its unit's list and clears its state.
    void release_();
    /// Releases the task and invalidates the handle with the manager. The argument is
    /// unused; it is kept for the caller's API.
    bool invalidate_(void* reserved);
    /// Restores the owner and status after a failed invalidation request.
    void restore_(TextureHandleMgr::Unit* unit, u32 status);

private:
    friend class TextureHandleMgr;

    void* _08 = nullptr;                       // 0x08
    void* _10 = nullptr;                       // 0x10
    sead::TypedBitFlag<Flag, u8> mFlags;       // 0x18
    u32 mStatus = 0;                           // 0x1c
    u32 _20 = 1;                               // 0x20
    TextureHandleMgr::Unit* mOwner = nullptr;  // 0x28
    void* _30 = nullptr;                       // 0x30
    ksys::ManagedTaskHandle mTaskHandle;       // 0x38
};
KSYS_CHECK_SIZE_NX150(TextureHandle, 0x60);

}  // namespace ksys::res
