#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class FileDevice;
}

namespace ksys::res {

/// Parameters for a texture handle manager task. The members are the payload of
/// TextureHandleMgr::TaskRequest; TextureHandleMgrTask::prepareImpl_ copies them
/// out of the submitted request.
class TextureHandleMgrTaskData : public ksys::TaskData {
    SEAD_RTTI_OVERRIDE(TextureHandleMgrTaskData, TaskData)
public:
    virtual ~TextureHandleMgrTaskData() = default;

    u32 mFlags = 0x1000001;                   // 0x08
    bool mHasHash = false;                    // 0x0c
    void* mResource = nullptr;                // 0x10
    TextureHandle* mHandle = nullptr;         // 0x18
    void* mData = nullptr;                    // 0x20
    sead::SafeString mTextureName;            // 0x28
    u32 mTextureFlags = 0;                    // 0x38
    sead::SafeString mPath;                   // 0x40
    u32 mHash = 0;                            // 0x50
    TextureHandleMgr::Unit* mUnit = nullptr;  // 0x58
    TextureHandleMgr::Unit* mArg = nullptr;   // 0x60
    sead::FileDevice* mFileDevice = nullptr;  // 0x68
    sead::SafeString mFilePath;               // 0x70
};
KSYS_CHECK_SIZE_NX150(TextureHandleMgrTaskData, 0x80);

}  // namespace ksys::res
