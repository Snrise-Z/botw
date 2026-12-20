#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <nn/ui2d/ui2d_GraphicsResource.h>
#include "KingSystem/System/UI/euiBoxCursorMgr.h"
#include "KingSystem/System/UI/euiConstantBuffer.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiSharcArchive.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class FrameHeap;
class Heap;
template <typename T>
class SafeStringBase;
}  // namespace sead

namespace ksys::ui {
class ArcResourceMgr;
}  // namespace ksys::ui

namespace uking::ui {
class ScreenFactory;
}  // namespace uking::ui

namespace eui {

class FontMgr;
class MessageMgr;

/// Binds the shared sampler slots used by the UI graphics resource.
bool RegisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                            void* user_data);

/// Releases the sampler slots bound by RegisterSlotForSampler.
void UnregisterSlotForSampler(nn::gfx::DescriptorSlot* slot, const nn::gfx::Sampler& sampler,
                              void* user_data);

/// Holds every loaded UI screen, indexed by screen id.
class ScreenMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ScreenMgr)

public:
    /// Parameters used to bring the screen manager up.
    struct InitConfig {
        sead::Heap* heap;                            // 0x00
        uking::ui::ScreenFactory* screen_factory;    // 0x08
        ksys::ui::ArcResourceMgr* arc_resource_mgr;  // 0x10
        BoxCursorMgr* box_cursor_mgr;                // 0x18
        void* multi_filter_data;                     // 0x20
        u32 multi_filter_size;                       // 0x28
        u8 render_type_base;                         // 0x2c
        MessageMgr* message_mgr;                     // 0x30
        FontMgr* font_mgr;                           // 0x38
        s32 graphics_resource_arg;                   // 0x40
        ConstantBuffer::InitConfig constant_buffer;  // 0x48
    };

    ScreenMgr()
        : mNumScreens(0), mScreens(nullptr), mNumRenderTypes(0), mRenderTypes(nullptr),
          mScreenFactory(nullptr), mGraphicsResource(), mHostioNode(), mArcResourceMgr(nullptr),
          mBoxCursorMgr(nullptr), mAnimationStep(1.0f), mSharcArchive(), mMessageMgr(nullptr),
          mFontMgr(nullptr), mIsUpdateEnabled(true), mIsDrawEnabled(true), mRenderTypeBase(0),
          mConstantBuffer(nullptr) {}

    virtual ~ScreenMgr();

    void init(InitConfig& config);

    void update();
    void updateScreenAll();
    void draw(s8 type, const DrawInfoEx::RenderBufferInfo* info);

    Screen* loadScreenImpl_(sead::Heap* heap, s32 id, s8 render_type, bool button_update_enabled,
                            sead::FrameHeap* frame_heap);
    void unloadScreen(s32 id);
    void resetScreenId(s32 id);
    void inactivateScreen(s32 id);
    void activateScreen(s32 id);
    void eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node);

    const void* getMultiFilterParameterData(const sead::SafeStringBase<char>& name) const;

    /// Returns the screen with the given id, or the null entry if the id is out of range.
    Screen* getScreen(s32 idx) const {
        if (static_cast<u32>(idx) < static_cast<u32>(mNumScreens))
            return mScreens[idx];
        return mScreens[0];
    }

    /// Returns the slot that holds the screen with the given id.
    Screen*& getScreenSlot(s32 idx) {
        if (static_cast<u32>(idx) < static_cast<u32>(mNumScreens))
            return mScreens[idx];
        return mScreens[0];
    }

    /// Returns the render type of the screen with the given id.
    s8& getRenderType(s32 idx) {
        if (static_cast<u32>(idx) < static_cast<u32>(mNumRenderTypes))
            return mRenderTypes[idx];
        return mRenderTypes[0];
    }

private:
    friend class BoxCursorControl;
    friend class Screen;

    s32 mNumScreens;      // 0x28
    Screen** mScreens;    // 0x30
    s32 mNumRenderTypes;  // 0x38
    s8* mRenderTypes;     // 0x40

    uking::ui::ScreenFactory* mScreenFactory;  // 0x48

    nn::ui2d::GraphicsResource mGraphicsResource;  // 0x50

    sead::hostio::Node mHostioNode;  // 0xb08

    ksys::ui::ArcResourceMgr* mArcResourceMgr;  // 0xb10
    BoxCursorMgr* mBoxCursorMgr;                // 0xb18

public:
    f32 mAnimationStep;          // 0xb20
    SharcArchive mSharcArchive;  // 0xb28
    MessageMgr* mMessageMgr;     // 0xb30
    FontMgr* mFontMgr;           // 0xb38

private:
    bool mIsUpdateEnabled;            // 0xb40
    bool mIsDrawEnabled;              // 0xb41
    u8 mRenderTypeBase;               // 0xb42
    u8 _b43[0xb48 - 0xb43];           // 0xb43
    ConstantBuffer* mConstantBuffer;  // 0xb48
};
KSYS_CHECK_SIZE_NX150(ScreenMgr, 0xb50);

}  // namespace eui
