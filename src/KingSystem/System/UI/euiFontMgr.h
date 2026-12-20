#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <nn/font/font_FontBase.h>
#include <nn/font/font_ResFont.h>
#include <nn/gfx/gfx_Common.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiScalableFontMgr.h"
#include "KingSystem/System/UI/euiSharcArchive.h"
#include "KingSystem/Utils/Types.h"

namespace nn::gfx {
class DescriptorSlot;
template <typename TTarget>
class TTextureView;
}  // namespace nn::gfx

namespace sead {
class Heap;
}

namespace eui {

/// Registers a texture view with a descriptor slot; used when binding a resource font.
bool RegisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                            const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>& view,
                            void* user_data);

/// Releases the texture slots bound by RegisterSlotForTexture.
void UnregisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                              const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>& view,
                              void* user_data);

/// Loads the UI fonts from the shared font archive and hands them out by name.
class FontMgr {
    SEAD_SINGLETON_DISPOSER(FontMgr)

    friend class ScreenMgr;

public:
    FontMgr() = default;
    virtual ~FontMgr();

    void initialize(sead::Heap* heap, void* data, u32 size,
                    const sead::Buffer<const char*>& font_names,
                    ScalableFontMgr* scalable_font_mgr);

    ScalableFontMgr* getScalableFontMgr() const { return mScalableFontMgr; }

    const nn::font::FontBase* tryGetFont(const sead::SafeString& name) const;
    const nn::font::FontBase* getFontByMessageIndex(u32 index);
    const nn::font::FontBase* getFontByMessageIndex(u32 index) const;
    void setRubyFont(const sead::SafeString& name);

private:
    SharcArchive mSharcArchive;                      // 0x28
    sead::Buffer<nn::font::ResFont> mResFonts;       // 0x30
    sead::Buffer<const nn::font::FontBase*> mFonts;  // 0x40
    const nn::font::FontBase* mRubyFont = nullptr;   // 0x50
    ScalableFontMgr* mScalableFontMgr = nullptr;     // 0x58
};
KSYS_CHECK_SIZE_NX150(FontMgr, 0x60);

}  // namespace eui
