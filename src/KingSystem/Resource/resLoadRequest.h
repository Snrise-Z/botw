#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class FileDevice;
}

namespace ksys {
class OverlayArena;
}

namespace ksys::res {

class Handle;
class FilePathContainer;

class EntryFactoryBase;

class ILoadRequest {
    SEAD_RTTI_BASE(ILoadRequest)
public:
    ILoadRequest() = default;
    ILoadRequest(const ILoadRequest&) = default;
    ILoadRequest& operator=(const ILoadRequest&) = default;
    virtual ~ILoadRequest();

    /// Whether the load should attach the handle to the resulting resource unit.
    bool mHasHandle = false;
    u32 mLaneId = 1;
    sead::SafeString mRequester;
};
KSYS_CHECK_SIZE_NX150(ILoadRequest, 0x20);

class LoadRequest : public ILoadRequest {
    SEAD_RTTI_OVERRIDE(LoadRequest, ILoadRequest)
public:
    LoadRequest();
    LoadRequest(s32 load_data_alignment, u32 lane_id, bool reserved);
    LoadRequest(const LoadRequest&) = default;
    LoadRequest& operator=(const LoadRequest&) = default;
    ~LoadRequest() override = default;

    /// Set from the flag argument of LoadRequest(int, unsigned int, bool); no decompiled function
    /// reads it, and every call site passes false.
    bool mReserved = false;
    /// Whether the request is issued while the game is still booting up.
    bool mIsBootUpResource = false;
    /// Whether the resource is loaded on demand by game code rather than as a permanent table.
    bool mIsOnDemandLoad = false;
    bool mCanFallBackToNonArchiveLoad = true;
    /// Whether a resource loaded through an archive device is allocated on the unit's instance
    /// heap instead of a separate load data heap.
    bool mUseInstanceHeap = false;
    bool mLoadCompressed = true;
    /// Whether the resource unit's unload is deferred until its loading tasks have finished.
    bool mDeferUnload = true;
    /// Whether the unit's heap accounting is deferred to the resource memory thread.
    bool mDeferHeapAdjust = true;
    /// Whether the unit takes an extra reference to keep the resource alive while it is loaded.
    bool mReserveRefCount = true;
    s32 mLoadDataAlignment = 0;
    u32 mBufferSize = 0;
    /// Offset of the resource data inside the load buffer; it is reserved in front of the data by
    /// the offset read file device and stored in Resource::mAllocSize.
    u32 mDataOffset = 0;
    sead::FileDevice* mFileDevice = nullptr;
    EntryFactoryBase* mEntryFactory = nullptr;
    sead::FileDevice* mAocFileDevice = nullptr;
    OverlayArena* mArena = nullptr;
    Handle* mPackHandle = nullptr;
    /// Container used to check whether the request's path is a known file before loading it from
    /// the pack; requests built by the game never set it.
    FilePathContainer* mFilePathContainer = nullptr;
    /// Context passed to Resource::parse/finishParsing and to Handle::parseResource.
    void* mContext = nullptr;
    sead::SafeString mPath;
};
KSYS_CHECK_SIZE_NX150(LoadRequest, 0x80);

class SimpleLoadRequest : public ILoadRequest {
    SEAD_RTTI_OVERRIDE(SimpleLoadRequest, ILoadRequest)
public:
    SimpleLoadRequest();
    ~SimpleLoadRequest() override = default;
    SimpleLoadRequest(const SimpleLoadRequest&) = default;
    SimpleLoadRequest& operator=(const SimpleLoadRequest&) = default;

    sead::SafeString mPath;
    void* mContext = nullptr;
};
KSYS_CHECK_SIZE_NX150(SimpleLoadRequest, 0x38);

class SimplePackedLoadRequest : public ILoadRequest {
    SEAD_RTTI_OVERRIDE(SimplePackedLoadRequest, ILoadRequest)
public:
    SimplePackedLoadRequest();
    ~SimplePackedLoadRequest() override = default;
    SimplePackedLoadRequest(const SimplePackedLoadRequest&) = default;
    SimplePackedLoadRequest& operator=(const SimplePackedLoadRequest&) = default;

    Handle* mPack = nullptr;
    void* mContext = nullptr;
};
KSYS_CHECK_SIZE_NX150(SimplePackedLoadRequest, 0x30);

}  // namespace ksys::res
