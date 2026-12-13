#include "KingSystem/System/UI/euiScreenMgr.h"

#include <heap/seadFrameHeap.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include "Game/UI/uiScreenFactory.h"
#include "KingSystem/System/UI/ArcResourceMgr.h"
#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiNwAllocator.h"

namespace eui {

bool RegisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                            void* arg);
void UnregisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                              void* arg);

// NON_MATCHING: this repository's nn::ui2d::GraphicsResource model does not carry the resource's
// internal hostio vtable, so the compiler does not emit the single vtable store the original does
// right after the constructor call. The initialisation order and values are otherwise identical.
SEAD_SINGLETON_DISPOSER_IMPL(ScreenMgr)

ScreenMgr::ScreenMgr()
    : mNumScreens(0), mScreens(nullptr), mNumRenderTypes(0), mRenderTypes(nullptr),
      mScreenFactory(nullptr), mGraphicsResource(), mArcResourceMgr(nullptr),
      mBoxCursorMgr(nullptr), mAnimationStep(1.0f), mSharcArchive(), mMessageMgr(nullptr),
      mFontMgr(nullptr), mIsUpdateEnabled(true), mIsDrawEnabled(true), mRenderTypeBase(0),
      mConstantBuffer(nullptr) {}

void ScreenMgr::update() {
    mIsUpdateEnabled = true;
    mIsDrawEnabled = true;

    if (auto* font_mgr = mFontMgr->mScalableFontMgr)
        font_mgr->update();

    if (mBoxCursorMgr)
        mBoxCursorMgr->update();

    mConstantBuffer->map();
    updateScreenAll();
    mConstantBuffer->unmap();

    mConstantBuffer->mBufferIndex = 1 - mConstantBuffer->mBufferIndex;
}

// NON_MATCHING: the compiler loads the render type as signed and keeps the loop counter in a
// 32-bit register; the comparison, screen lookup and draw call are identical.
void ScreenMgr::draw(s8 type, const DrawInfoEx::RenderBufferInfo* info) {
    for (u32 i = 0; i < static_cast<u32>(mNumRenderTypes); ++i) {
        if (mRenderTypes[i] != static_cast<u8>(type))
            continue;

        getScreen(static_cast<s32>(i))->draw(info);
    }
}

// NON_MATCHING: the compiler schedules the heap null check before the frame heap type guard; the
// frame heap creation, screen creation/initialisation and the final store are identical.
void ScreenMgr::loadScreenImpl_(sead::Heap* heap, s32 id, s8 arg, bool arg2,
                                sead::FrameHeap* frame_heap) {
    const char* name = mScreenFactory->getName(id);

    if (!frame_heap) {
        if (heap && sead::IsDerivedFrom<sead::FrameHeap>(heap)) {
            frame_heap = static_cast<sead::FrameHeap*>(heap);
        } else {
            frame_heap = sead::FrameHeap::create(0, sead::SafeString(name), heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
            frame_heap->enableWarning(false);
        }
    }

    Screen* screen = mScreenFactory->create(frame_heap, id);
    screen->initialize(this, frame_heap, name, id, arg, arg2);

    if (frame_heap == heap) {
        screen->setOwnInitializeHeap(false);
    } else {
        frame_heap->freeTail();
        frame_heap->adjust();
    }

    getScreenSlot(id) = screen;
}

void ScreenMgr::unloadScreen(s32 id) {
    Screen* screen = getScreen(id);
    if (!screen)
        return;

    getRenderType(id) = -1;
    getScreenSlot(id) = nullptr;

    if (screen->mFlags & Screen::Flag_OwnInitializeHeap)
        screen->mInitializeHeap->destroy();
}

void ScreenMgr::resetScreenId(s32 id) {
    getRenderType(id) = -1;
    getScreenSlot(id) = nullptr;
}

void ScreenMgr::inactivateScreen(s32 id) {
    getRenderType(id) = -1;
}

void ScreenMgr::activateScreen(s32 id) {
    getRenderType(id) = getScreen(id)->mRenderType;
}

// NON_MATCHING: the compiler keeps the loop counter in a 32-bit register while the original keeps
// it in a 64-bit register; the pointer walk, the null check and the calls are identical.
void ScreenMgr::eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node) {
    Screen** screen = mScreens;
    for (s32 count = mNumScreens; count != 0; --count, ++screen) {
        if (*screen)
            (*screen)->eraseBoxCursorNodeFromRouteNodes(node);
    }
}

const void* ScreenMgr::getMultiFilterParameterData(const sead::SafeStringBase<char>& name) const {
    if (auto* archive = mSharcArchive.mArchiveRes)
        return archive->getFile(name);
    return nullptr;
}

}  // namespace eui
