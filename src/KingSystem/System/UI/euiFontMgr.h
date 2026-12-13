#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadGraphics.h>
#include <heap/seadDisposer.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiSharcArchive.h"
#include "KingSystem/Utils/Types.h"
#include "nn/font/nnFontFontBase.h"
#include "nn/font/nnFontResFont.h"

namespace nn::gfx {
class DescriptorSlot;
template <typename TTarget>
class TTextureView;
}  // namespace nn::gfx

namespace sead {
class Heap;

/// sead::GraphicsNvn keeps the graphics device at 0x48, past the modelled part of sead::Graphics,
/// so it is made accessible here without changing the library.
class GraphicsAccessor : public Graphics {
public:
    nn::gfx::Device* getDevice() const { return mDevice; }

private:
    u8 _30[0x48 - 0x30];       // 0x30
    nn::gfx::Device* mDevice;  // 0x48
};
}  // namespace sead

namespace eui {

class ScalableFontMgr;

/// Registers a texture view with a descriptor slot; used when binding a resource font.
bool RegisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                            const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>& view,
                            void* user_data);

/// Loads the UI fonts from the shared font archive and hands them out by name.
class FontMgr {
    SEAD_SINGLETON_DISPOSER(FontMgr)
public:
    FontMgr() = default;
    virtual ~FontMgr();

    void initialize(sead::Heap* heap, void* data, u32 size,
                    const sead::Buffer<const char*>& font_names,
                    ScalableFontMgr* scalable_font_mgr);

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
