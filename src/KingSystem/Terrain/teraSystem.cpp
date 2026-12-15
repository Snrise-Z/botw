#include "KingSystem/Terrain/teraSystem.h"

#include <algorithm>
#include <math/seadMathCalcCommon.h>
#include <time/seadTickSpan.h>
#include "KingSystem/Resource/resInitResourceReload.h"
#include "KingSystem/Terrain/tera.h"
#include "KingSystem/ksys.h"

namespace ksys {

SystemState sSystemState{};

}  // namespace ksys

namespace ksys::tera {

bool checkTeraSystemStatus() {
    if (ksys::sSystemState.initState != 7 && ksys::sSystemState.initState != 0)
        return true;

    if (!ksys::sSystemState.initResourceReload)
        return false;

    return ksys::sSystemState.initResourceReload->isReloadFinished();
}

namespace {

/// Fixed-point scale of the heights stored in aperture map vertices: 13 fractional bits.
constexpr f32 cApertureHeightScale = 1.0f / 8192.0f;

/// Saturates a fixed-point height (already divided by the scale) back to an s16.
s16 clampApertureHeight(s16 height) {
    return static_cast<s16>(
        sead::Mathi::clamp(static_cast<s32>(height * cApertureHeightScale * 8192.0f), -0x8000,
                           0x7fff));
}

}  // namespace

// NON_MATCHING: semantically identical. The compiler merges the two trailing 32-bit vertex
// copies into one 64-bit copy, hoists the flag store, and keeps separate running byte offsets for
// the source and destination vertex buffers instead of one shared offset. Only codegen differs.
void copyApertureMapTileColumnClamped(ApertureMapTileBuffers* buffers,
                                      const ApertureMapVertex::Heights* heights, s32 x, s32 y,
                                      s32 count) {
    if (count == 0)
        return;

    for (s32 i = 0; i != count; ++i) {
        const s32 src_index = x + i * 5;
        const s32 dst_index = y + i * 5;

        buffers->mDstVertex[dst_index] = buffers->mSrcVertex[src_index];
        buffers->mDstAttrib[dst_index] = buffers->mSrcAttrib[src_index];
        buffers->mDstFlags[dst_index] = buffers->mSrcFlags[src_index];

        ApertureMapVertex& vertex = buffers->mDstVertex[dst_index];
        const s16 height0 = vertex.mHeights.x;
        const s16 height1 = vertex.mHeights.y;
        vertex.mFlag = 1;

        if (height0 * cApertureHeightScale >= height1 * cApertureHeightScale) {
            vertex.mHeights = *heights;
        } else if (heights->x * cApertureHeightScale < heights->y * cApertureHeightScale) {
            if (heights->x * cApertureHeightScale < height0 * cApertureHeightScale)
                vertex.mHeights.x = clampApertureHeight(heights->x);
            if (heights->y * cApertureHeightScale > height1 * cApertureHeightScale)
                vertex.mHeights.y = clampApertureHeight(heights->y);
        }
    }
}

sead::ExpHeap* Core::makeHeap(u32 size, const sead::SafeString& name, sead::Heap* parent,
                              sead::Heap::HeapDirection direction) {
    const u32 allocatable = parent->getMaxAllocatableSize(8);
    return sead::ExpHeap::create(std::min(size, allocatable), name, parent, 8, direction, false);
}

void Core::releaseAllNodeGroups() {
    for (Scene& scene : mScenes)
        scene.releaseAllNodeGroups();
}

// Kept out of line because Core::releaseAllNodeGroups calls it as a separate function.
[[gnu::noinline]] void Scene::releaseAllNodeGroups() {
    for (s32 i = 0; i < mNodeGroups.size(); ++i)
        mNodeGroups[i].mData->release(this, 0xff0000);
}

// NON_MATCHING: register allocation and branch layout differ, and the message lifetime is
// computed with an integer multiply instead of a float multiply (same value). Only codegen
// differs.
void Water::setUpAttributeTable(sead::Heap* heap, const AttributeMap* mainMap,
                                const AttributeMap* subMap) {
    const s32 count = mAttributeUserData->GetCount();
    if (count > 0)
        mAttributeTable.tryAllocBuffer(count, heap);

    for (s32 i = 0; i < mAttributeUserData->GetCount(); ++i) {
        const sead::SafeString attribute = mAttributeUserData->GetString(i);
        const sead::SafeString attributeSub = mAttributeSubUserData->GetString(i);

        auto* mainNode = mainMap->find(attribute);
        auto* subNode = subMap->find(attributeSub);

        if (!mainNode || !subNode) {
            if (Tera* tera = System::instance()->getTera()) {
                auto buffer = tera->getDebugMessage().log(
                    "[tera::Water::setUpAttributeTable] "
                    "マテリアルの対応アトリビュートが見つかりません -> No : %d | ファイル : %s | "
                    "アトリビュート(Main) : %s | アトリビュート(Sub) : %s",
                    i, mFileUserData->GetString(i), attribute.cstr(), attributeSub.cstr());
                if (buffer.buffer)
                    *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                        sead::TickSpan::makeFromSeconds(10).toS64();
            }
        }

        mAttributeTable[i].main = mainNode ? mainNode->value() : -1;
        mAttributeTable[i].sub = subNode ? subNode->value() : -1;
    }
}

bool ImageResourceMgr::isVersionCurrent_(const ImageResourceRequest* req) const {
    const u32 version = req->mResource->getVersion();
    const u32 time = req->mTime;
    // The version is a wrapping counter that may lag behind by up to 0xf.
    const u32 diff = (version < time ? version - 0xf : version) - time;
    return diff <= 1;
}

// NON_MATCHING: the per-state resource checks were originally emitted as separate comparison
// chains with dedicated jump tables and shared tails; expressing the identical checks as switches
// here makes the compiler lay out the branches and allocate registers differently. Only codegen
// differs.
s32 ImageResourceMgr::procUnloadResidualRequest() {
    if (mPendingRequests.size() == 0)
        return 0;

    mLock.lock();
    if (mPendingRequests.size() == 0) {
        mLock.unlock();
        return 0;
    }

    mListLock.lock();

    ImageResourceRequest* req = mPendingRequests.popFront();
    if (!req) {
        mListLock.unlock();
        mLock.unlock();
        return 0;
    }

    mPendingByIndex[req->mIndex].erase(req);

    if (!checkImageResourceHandle(&req->mHandle, mResourceMgrs, req->mHolder, mRequestId)) {
        mResidualRequests.pushBack(req);
        mListLock.unlock();
        mLock.unlock();
        return 8;
    }

    // Looks up the resource the request refers to in the holder.
    auto findResource = [&]() -> HeldResource* {
        for (HeldResource* resource : req->mHolder->mResources) {
            const u16 id = *reinterpret_cast<u16*>(
                *reinterpret_cast<void**>(static_cast<u8*>(resource->getUnit()) + 8));
            if (id == req->mId)
                return resource;
        }
        return nullptr;
    };
    auto findUnit = [&]() -> HeldUnit* {
        for (HeldUnit* unit : req->mHolder->mUnits) {
            if (unit->mId == req->mId)
                return unit;
        }
        return nullptr;
    };
    // Moves the request back to the residual list and returns the given code.
    auto defer = [&](s32 code) -> s32 {
        mResidualRequests.pushBack(req);
        mListLock.unlock();
        mLock.unlock();
        return code;
    };

    if (req->mState == 0) {
        switch (req->mType) {
        case 0:
            if ((req->mHolder->mHandle1.mFlags & 2) == 0)
                return defer(6);
            if ((req->mHolder->mHandle1.mFlags & 8) == 0)
                break;
            return defer(4);
        case 1:
            if ((req->mHolder->mHandle2.mFlags & 2) == 0)
                return defer(6);
            if ((req->mHolder->mHandle2.mFlags & 8) == 0)
                break;
            return defer(4);
        case 2: {
            if (!findResource())
                return defer(6);
            HeldResource* resource = findResource();
            ImageResourceHandle* handle = resource ? resource->getHandle() : nullptr;
            if (!handle || (handle->mFlags & 2) == 0)
                return defer(6);
            resource = findResource();
            handle = resource ? resource->getHandle() : nullptr;
            if (handle && (handle->mFlags & 8) != 0)
                return defer(4);
            break;
        }
        case 3: {
            if (!findUnit())
                return defer(6);
            HeldUnit* unit = findUnit();
            if (!unit || (unit->mFlags & 2) == 0)
                return defer(6);
            unit = findUnit();
            if (unit && (unit->mFlags & 8) != 0)
                return defer(4);
            break;
        }
        default:
            return defer(6);
        }
    } else if (req->mState == 1) {
        switch (req->mType) {
        case 0:
            if ((req->mHolder->mHandle1.mFlags & 2) != 0)
                return defer(6);
            break;
        case 1:
            if ((req->mHolder->mHandle2.mFlags & 2) != 0)
                return defer(6);
            break;
        case 2: {
            HeldResource* resource = findResource();
            if (resource) {
                resource = findResource();
                ImageResourceHandle* handle = resource ? resource->getHandle() : nullptr;
                if (handle && (handle->mFlags & 2) != 0)
                    return defer(6);
            }
            break;
        }
        case 3: {
            HeldUnit* unit = findUnit();
            if (unit) {
                unit = findUnit();
                if (unit && (unit->mFlags & 2) != 0)
                    return defer(6);
            }
            break;
        }
        default:
            break;
        }
    }

    if (req->mState == 1 && isVersionCurrent_(req)) {
        mPendingRequests.pushFront(req);
        mPendingByIndex[req->mIndex].pushFront(req);
        mListLock.unlock();
        mLock.unlock();
        return 2;
    }

    mListLock.unlock();

    s32 result;
    if (req->mState == 0)
        result = processRequestState_(req);
    else if (req->mState == 1)
        result = processRequestState2_(req);
    else
        result = 0;

    mListLock.lock();

    // Releases the residual resource referenced by the request, if there is one.
    auto releaseResidual = [&]() {
        ImageResource* residual = req->mResidualResource;
        if (!residual)
            return;
        if (checkImageResourceHandle(&residual->mHandle, mResourceMgrs, residual->mHolder,
                                     mRequestId))
            cleanupImageResourceHandle(
                findImageResourceHandle(residual->mHolder, residual->mField48), residual);
        releaseResource_(residual);
    };

    if (result == 1 || req->mState > 1) {
        if (req->mState == 0) {
            if (processRequest_(req, true) == 2) {
                releaseResidual();
                mResidualRequests.pushBack(req);
                result = 1;
            } else {
                mDeferredRequests.pushBack(req);
                mDeferredByIndex[req->mIndex].pushBack(req);
                result = 1;
            }
        } else {
            mDeferredRequests.pushBack(req);
            mDeferredByIndex[req->mIndex].pushBack(req);
            result = 1;
        }
    } else {
        switch (result) {
        case 2:
            break;
        case 3:
            if (req->mState == 1) {
                mResidualRequests.pushBack(req);
            } else if (req->mState == 0) {
                if (processRequest_(req, true) == 2) {
                    releaseResidual();
                    mResidualRequests.pushBack(req);
                } else {
                    mDeferredRequests.pushBack(req);
                    mDeferredByIndex[req->mIndex].pushBack(req);
                }
            }
            break;
        case 4:
        case 6:
        case 8:
            mResidualRequests.pushBack(req);
            break;
        case 5:
            if (processRequest_(req, true) == 2) {
                mResidualRequests.pushBack(req);
            } else {
                mPendingRequests.pushFront(req);
                mPendingByIndex[req->mIndex].pushFront(req);
                updateQueue_();
            }
            break;
        case 7:
            if (processRequest_(req, false) == 0) {
                mPendingRequests.pushBack(req);
                mPendingByIndex[req->mIndex].pushBack(req);
            } else {
                mResidualRequests.pushBack(req);
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (Tera* tera = System::instance()->getTera()) {
                auto buffer = tera->getDebugMessage().log(
                    "[tera::ImageResourceMgr::procUnloadResidualRequest] "
                    "不明なエラーがでました。Error Code = %d",
                    result - 9);
                if (buffer.buffer)
                    *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                        sead::TickSpan::makeFromSeconds(10).toS64();
            }
            if (processRequest_(req, false) == 0) {
                mPendingRequests.pushBack(req);
                mPendingByIndex[req->mIndex].pushBack(req);
            } else {
                mResidualRequests.pushBack(req);
            }
            break;
        case 17:
            if (Tera* tera = System::instance()->getTera()) {
                auto buffer = tera->getDebugMessage().log(
                    "[tera::ImageResourceMgr::procUnloadResidualRequest] "
                    "ハンドルされていないエラーが出ました。");
                if (buffer.buffer)
                    *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                        sead::TickSpan::makeFromSeconds(10).toS64();
            }
            mResidualRequests.pushBack(req);
            break;
        }
    }

    mListLock.unlock();
    mLock.unlock();
    return result;
}

}  // namespace ksys::tera
