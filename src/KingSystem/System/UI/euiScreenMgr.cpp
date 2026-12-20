#include "KingSystem/System/UI/euiScreenMgr.h"

#include <driver/aglNVNMgr.h>
#include <gfx/nin/seadGraphicsNvn.h>
#include <gfx/seadGraphics.h>
#include <heap/seadFrameHeap.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <new>
#include <nn/gfx/gfx_Sampler.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

#include "Game/UI/uiScreenFactory.h"
#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiNwAllocator.h"

namespace eui {

bool RegisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                            void* user_data) {
    slot->ToData()->value = agl::driver::NVNMgr::instance()->registerSampler(
        static_cast<const NVNsampler*>(sampler.ToData()->pNvnSampler), "ui2d");
    return true;
}

void UnregisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                              void* user_data) {
    agl::driver::NVNMgr::instance()->releaseSampler(static_cast<u32>(slot->ToData()->value));
}

// NON_MATCHING: the compiler emits the last member initialisers in a different order than the
// original (the trailing pointers are zeroed before the flag bytes); every stored value is the
// same.
SEAD_SINGLETON_DISPOSER_IMPL(ScreenMgr)

ScreenMgr::~ScreenMgr() {
    if (sead::Heap* heap = sead::HeapMgr::instance()->findContainHeap(mScreens)) {
        NwAllocator::initialize(heap);

        mGraphicsResource.UnregisterCommonSamplerSlot(UnregisterSlotForSampler, nullptr);
        mGraphicsResource.Finalize(
            static_cast<sead::GraphicsNvn*>(sead::Graphics::instance())->getDevice());

        NwAllocator::finalize();
    }
}

// NON_MATCHING: the compiler materialises the unused trailing default arguments of
// GraphicsResource::Setup and keeps the graphics instance and heap pointers in different
// callee-saved registers; the allocations, initialisation calls and stores are the same.
void ScreenMgr::init(InitConfig& config) {
    const s32 num_screens = config.screen_factory->getCount();
    NwAllocator::initialize(config.heap);

    if (num_screens >= 1) {
        if (Screen** screens = new (config.heap, 8, std::nothrow) Screen*[num_screens]) {
            mNumScreens = num_screens;
            mScreens = screens;
        }

        if (s8* render_types = new (config.heap, 8, std::nothrow) s8[num_screens]) {
            mNumRenderTypes = num_screens;
            mRenderTypes = render_types;
        }

        for (s32 i = 0, n = mNumScreens; i < n; ++i)
            mScreens[i] = nullptr;

        for (s32 i = 0, n = mNumRenderTypes; i < n; ++i)
            mRenderTypes[i] = -1;
    }

    mScreenFactory = config.screen_factory;
    mArcResourceMgr = config.arc_resource_mgr;
    mBoxCursorMgr = config.box_cursor_mgr;
    if (mBoxCursorMgr)
        mBoxCursorMgr->mScreenMgr = this;

    mMessageMgr = config.message_mgr ? config.message_mgr : MessageMgr::instance();
    mFontMgr = config.font_mgr ? config.font_mgr : FontMgr::instance();
    mRenderTypeBase = config.render_type_base;

    if (config.multi_filter_data)
        mSharcArchive.initialize(config.heap, config.multi_filter_data, config.multi_filter_size);

    sead::Graphics* graphics = sead::Graphics::instance();
    graphics->lockDrawContext();

    mGraphicsResource.Setup(static_cast<sead::GraphicsNvn*>(graphics)->getDevice(),
                            config.graphics_resource_arg);
    mGraphicsResource.RegisterCommonSamplerSlot(RegisterSlotForSampler, nullptr);

    mConstantBuffer = new (config.heap) ConstantBuffer();
    mConstantBuffer->initialize(config.heap, config.constant_buffer);

    graphics->unlockDrawContext();

    NwAllocator::finalize();
}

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

// NON_MATCHING: the compiler keeps the loop index and the render type pointer in different
// registers and reloads the pointer on every iteration, using a smaller stack frame; the split on
// the deferred screen count, the flag test, the deferred array and the update calls are the same.
void ScreenMgr::updateScreenAll() {
    // Screens flagged for a deferred update are updated after every other screen.
    Screen* deferred[2];
    s32 num_deferred = 0;

    for (s32 i = mNumRenderTypes - 1; i >= 0; --i) {
        if (mRenderTypes[i] < 0)
            continue;

        Screen* screen = getScreen(i);
        if (screen->mFlags & Screen::Flag_DeferredUpdate) {
            if (num_deferred < 2)
                deferred[num_deferred++] = screen;
        } else {
            screen->update();
        }
    }

    for (s32 i = 0; i < num_deferred; ++i)
        deferred[i]->update();
}

// NON_MATCHING: the compiler keeps the loop counter in a 32-bit register; the byte comparison,
// screen lookup and draw call are identical.
void ScreenMgr::draw(s8 type, const DrawInfoEx::RenderBufferInfo* info) {
    for (u32 i = 0; i < static_cast<u32>(mNumRenderTypes); ++i) {
        if (static_cast<u8>(mRenderTypes[i]) != static_cast<u8>(type))
            continue;

        getScreen(static_cast<s32>(i))->draw(info);
    }
}

// NON_MATCHING: the compiler schedules the heap null check before the frame heap type guard; the
// frame heap creation, screen creation/initialisation, the returned screen and the final store are
// identical.
Screen* ScreenMgr::loadScreenImpl_(sead::Heap* heap, s32 id, s8 render_type,
                                   bool button_update_enabled, sead::FrameHeap* frame_heap) {
    const char* name = mScreenFactory->getName(id);

    if (!frame_heap) {
        if (sead::IsDerivedFrom<sead::FrameHeap>(heap)) {
            frame_heap = static_cast<sead::FrameHeap*>(heap);
        } else {
            frame_heap = sead::FrameHeap::create(0, sead::SafeString(name), heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
            frame_heap->enableWarning(false);
        }
    }

    Screen* screen = mScreenFactory->create(frame_heap, id);
    screen->initialize(this, frame_heap, name, id, render_type, button_update_enabled);

    if (frame_heap == heap) {
        screen->setOwnInitializeHeap(false);
    } else {
        frame_heap->freeTail();
        frame_heap->adjust();
    }

    getScreenSlot(id) = screen;

    return screen;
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
