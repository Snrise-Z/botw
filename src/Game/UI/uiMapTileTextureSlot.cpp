#include "Game/UI/uiMapTileTextureSlot.h"

#include <gfx/seadGraphics.h>
#include "Game/UI/uiMapTileTextureResource.h"

namespace uking::ui {

MapTileTextureHandle::~MapTileTextureHandle() {
    if (mResHandle->requestedLoad())
        mResHandle->requestUnload2();

    if (mResHandle) {
        delete mResHandle;
        mResHandle = nullptr;
    }
}

// NON_MATCHING: register allocation and instruction scheduling differ; the calls and the values
// written are identical.
void MapTileTextureHandle::applyLoadedMapTileTexture() {
    if (!mResHandle)
        return;

    mResHandle->parseResource(nullptr);
    auto* resource = mResHandle->getResource();
    if (!resource)
        return;

    auto* tile_resource = sead::DynamicCast<MapTileTextureResource>(resource);

    if (!mMaterial)
        return;

    auto* graphics = sead::Graphics::instance();
    graphics->lockDrawContext();
    materialTexture(mMaterial) = tile_resource->getTextureInfo();
    graphics->unlockDrawContext();

    mLoadState = 4;
}

MapTileTextureSlot::~MapTileTextureSlot() {}

// NON_MATCHING: the compiler orders the load-state checks differently and reads the state
// again where the original keeps one value, and it reads the applied tile index as a full
// word where the original sign-extends its low byte; the logic is otherwise identical.
void MapTileTextureSlot::updateMapTile(Param& param) {
    if (!mArea)
        return;

    void* texture = param.mTexture;
    const s32 index = param.mTileLevel;

    if (mRow == 0) {
        if (mArea->mTileVisible == 0) {
            if (mHandle.mLoadState != 6)
                mHandle.mLoadState = 5;
        } else {
            if (param.mReloadRequested && mHandle.mLoadState != 0 &&
                mHandle.mAppliedIndex != index) {
                mHandle.mLoadState = 0;
            } else if (mHandle.mLoadState == 2) {
                startMapTileLoad(index);
            } else if (mHandle.mLoadState == 0 && mAlphaEmpty != 0) {
                mHandle.mLoadState = 1;
            }
        }
    }
    if (mRow == 1 && mHandle.mLoadState == 2)
        startMapTileLoad(index);

    updateMapTileLoadState(texture, index);
    updateMapTileAlpha();
}

void MapTileTextureSlot::updateMapTileAlpha() {
    if (!mPane)
        return;

    if (mRow == 1)
        return;

    mAlphaFullPrev = mAlphaFull;
    mAlphaEmptyPrev = mAlphaEmpty;

    if (mRow == 0) {
        if (mArea->mTileVisible == 0) {
            mAlphaState = 3;
        } else {
            switch (mHandle.mLoadState) {
            case 0:
            case 1:
            case 2:
            case 3:
                mAlphaState = 2;
                break;
            case 4:
                mAlphaState = 0;
                break;
            case 6:
                mAlphaState = 3;
                break;
            default:
                break;
            }
        }
    } else {
        mAlphaState = 1;
    }

    switch (mAlphaState) {
    case 0: {
        u8 alpha = getPaneAlpha(mPane);
        if (alpha != 0xff)
            setPaneAlpha(mPane, sead::Mathi::clampMax(alpha + 0x1e, 0xff));
        break;
    }
    case 1:
        setPaneAlpha(mPane, 0xff);
        break;
    case 2: {
        u8 alpha = getPaneAlpha(mPane);
        if (alpha != 0)
            setPaneAlpha(mPane, sead::Mathi::clampMin(alpha - 0x1e, 0));
        break;
    }
    case 3:
        setPaneAlpha(mPane, 0);
        break;
    default:
        break;
    }

    const u8 alpha = getPaneAlpha(mPane);
    mAlphaEmpty = alpha == 0;
    mAlphaFull = alpha == 0xff;
}

// NON_MATCHING: same load-state scheduling and applied-index read differences as updateMapTile.
void MapTileTextureSlot::updateMapBgTile(Param& param) {
    if (!mArea)
        return;

    void* texture = param.mTexture;
    const s32 index = param.mTileLevel;

    if (mRow == 0) {
        if (mArea->mTileVisible == 0) {
            if (mHandle.mLoadState != 6)
                mHandle.mLoadState = 5;
        } else {
            if (param.mReloadRequested && mHandle.mLoadState != 0 &&
                mHandle.mAppliedIndex != index) {
                mHandle.mLoadState = 0;
            } else if (mHandle.mLoadState == 2) {
                startMapTileLoad(index);
            } else if (mHandle.mLoadState == 0 && mAlphaEmpty != 0) {
                mHandle.mLoadState = 1;
            }
        }
    }
    if (mRow == 1 && mHandle.mLoadState == 2)
        startMapTileLoad(index);

    updateMapTileLoadState(texture, index);
}

// NON_MATCHING: the compiler orders the load-state checks differently and merges the two
// texture-presence checks; the logic is identical.
void MapTileTextureSlot::updateMapTileLoadState(void* texture, s32 index) {
    if (mHandle.mLoadState == 5) {
        if (!texture)
            return;
    } else if (mHandle.mLoadState == 3) {
        mHandle.applyLoadedMapTileTexture();
        return;
    } else if (mHandle.mLoadState == 1) {
        if (mRow == 1 || mArea->mShouldRequestLoad) {
            sead::FixedSafeString<64> path;
            if (mRow == 0)
                formatMapTileTexturePath(mArea, index, &path);
            else
                formatMapTileTexturePath(mArea, 3, &path);
            requestLoadMapTileTexture(&mHandle, texture, &path);
            mHandle.mAppliedIndex = index;
            return;
        }

        if (!texture)
            return;
    } else {
        return;
    }

    if (!mHandle.mMaterial)
        return;

    auto* graphics = sead::Graphics::instance();
    graphics->lockDrawContext();
    materialTexture(mHandle.mMaterial) = texture;
    graphics->unlockDrawContext();

    if (mHandle.mResHandle) {
        if (mHandle.mResHandle->requestedLoad())
            mHandle.mResHandle->requestUnload2();
        mHandle.mAppliedIndex = -1;
    }

    mHandle.mPath.clear();
    mHandle.mLoadState = 6;
}

void MapTileTextureSlot::startMapTileLoad(s32 index) {
    if (mHandle.mResHandle && mHandle.mResHandle->getResource()) {
        mHandle.mLoadState = 3;
        return;
    }
    if (mHandle.mResHandle && !mHandle.mResHandle->checkLoadStatus())
        return;

    mHandle.mLoadState = 1;

    sead::FixedSafeString<64> path;
    if (mRow == 0)
        formatMapTileTexturePath(mArea, index, &path);
    else
        formatMapTileTexturePath(mArea, 3, &path);
}

}  // namespace uking::ui
