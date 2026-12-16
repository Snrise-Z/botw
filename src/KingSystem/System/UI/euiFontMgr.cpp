#include "KingSystem/System/UI/euiFontMgr.h"

#include <driver/aglNVNMgr.h>
#include <gfx/nin/seadGraphicsNvn.h>
#include <nn/gfx/gfx_Texture.h>
#include "KingSystem/System/UI/euiScalableFontMgr.h"
#include "KingSystem/System/UI/seadSharcArchiveResAccessor.h"

namespace eui {

bool RegisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                            const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>& view,
                            void* user_data) {
    slot->ToData()->value = agl::driver::NVNMgr::instance()->registerTexture(
        static_cast<const NVNtexture*>(view.ToData()->pNvnTexture),
        static_cast<const NVNtextureView*>(view.ToData()->pNvnTextureView), "ui2d");
    return true;
}

void UnregisterSlotForTexture(nn::gfx::DescriptorSlot* slot,
                              const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>& view,
                              void* user_data) {
    agl::driver::NVNMgr::instance()->releaseTexture(static_cast<u32>(slot->ToData()->value));
}

FontMgr::~FontMgr() = default;

// NON_MATCHING: the compiler assigns the FontMgr pointer and the font name buffer to the opposite
// callee-saved registers and places the file reader eight bytes lower on the stack, so almost every
// instruction differs; the name loops also test their counter differently. The calls, control flow
// and bounds-checked buffer accesses are identical.
void FontMgr::initialize(sead::Heap* heap, void* data, u32 size,
                         const sead::Buffer<const char*>& font_names,
                         ScalableFontMgr* scalable_font_mgr) {
    mScalableFontMgr = scalable_font_mgr;

    if (data) {
        mSharcArchive.initialize(heap, data, size);

        const s32 num_fonts =
            static_cast<const sead::SharcArchiveResAccessor*>(mSharcArchive.mArchiveRes)
                ->getFileCount();
        if (num_fonts > 0)
            mResFonts.tryAllocBuffer(num_fonts, heap);
    }

    if (font_names.size() > 0) {
        mFonts.tryAllocBuffer(font_names.size(), heap);
        mFonts.fill(nullptr);
    }

    if (mSharcArchive.mArchiveRes) {
        sead::Graphics* graphics = sead::Graphics::instance();
        graphics->lockDrawContext();

        {
            eui::SharcArchive::FileReader reader;
            mSharcArchive.startFileReader(&reader);

            while (reader.readNext()) {
                const s32 index = reader.getIndex();
                nn::gfx::Device* device = static_cast<sead::GraphicsNvn*>(graphics)->getDevice();
                const void* resource = reader.getArchive()->getFileFast(index, nullptr);

                mResFonts[index].SetResource(device, const_cast<void*>(resource), nullptr, 0, 0);
                mResFonts[index].RegisterTextureViewToDescriptorPool(RegisterSlotForTexture,
                                                                     nullptr);

                for (s32 i = 0, n = font_names.size(); i < n; ++i) {
                    if (reader.getName() == font_names.getBufferPtr()[i]) {
                        mFonts[i] = &mResFonts[index];
                        break;
                    }
                }
            }
        }

        graphics->unlockDrawContext();
    }

    if (mScalableFontMgr && font_names.size() > 0) {
        for (s32 i = 0, n = font_names.size(); i < n; ++i) {
            const nn::font::FontBase* font =
                mScalableFontMgr->getFont(font_names.getBufferPtr()[i]);
            if (font)
                mFonts[i] = font;
        }
    }
}

const nn::font::FontBase* FontMgr::tryGetFont(const sead::SafeString& name) const {
    if (mSharcArchive.mArchiveRes) {
        const s32 index = mSharcArchive.mArchiveRes->convertPathToEntryID(name);
        if (index >= 0)
            return &mResFonts[index];
    }

    if (mScalableFontMgr)
        return mScalableFontMgr->getFont(name);

    return nullptr;
}

const nn::font::FontBase* FontMgr::getFontByMessageIndex(u32 index) {
    return mFonts[index];
}

const nn::font::FontBase* FontMgr::getFontByMessageIndex(u32 index) const {
    return mFonts[index];
}

void FontMgr::setRubyFont(const sead::SafeString& name) {
    mRubyFont = tryGetFont(name);
}

SEAD_SINGLETON_DISPOSER_IMPL(FontMgr)

}  // namespace eui
