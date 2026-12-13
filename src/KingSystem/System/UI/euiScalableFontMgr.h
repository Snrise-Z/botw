#pragma once

#include <basis/seadTypes.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadMessageQueue.h>
#include <thread/seadThread.h>

#include "KingSystem/Utils/Types.h"
#include "nn/font/nnFontScalableFont.h"
#include "nn/font/nnFontTextureCache.h"

namespace sead {
class Heap;
}

namespace eui {

/// Owns the scalable fonts and the glyph texture cache they are rasterised into.
class ScalableFontMgr {
public:
    /// Describes one of the scalable fonts to register.
    struct FontInfo {
        const char* mName;  // 0x00
        u32 mSize;          // 0x08
        u16 mIndex;         // 0x0c
        u16 _0e;            // 0x0e
    };

    /// Parameters for initialising the font manager.
    struct InitializeArg {
        sead::Heap* mHeap;                                        // 0x00
        nn::font::TextureCache::InitializeArg* mTextureCacheArg;  // 0x08
        const FontInfo* mFontInfo;                                // 0x10
        s32 mFontCount;                                           // 0x18
        s32 mPriority;                                            // 0x1c
        sead::CoreIdMask mCoreMask;                               // 0x20

        InitializeArg();
    };

    /// Worker thread that periodically rebuilds the glyph texture cache.
    class UpdateTextureCacheThread : public sead::Thread {
    public:
        UpdateTextureCacheThread(nn::font::TextureCache* texture_cache,
                                 const sead::SafeString& name, sead::Heap* heap, s32 priority)
            : sead::Thread(name, heap, priority, sead::MessageQueue::BlockType::Blocking,
                           0x7fffffff, 0x8000, 0x20),
              mTextureCache(texture_cache), mBusy(false) {}

        void calc_(sead::MessageQueue::Element msg) override;

        nn::font::TextureCache* mTextureCache;  // 0x100
        bool mBusy;                             // 0x108
    };

    ScalableFontMgr();
    virtual ~ScalableFontMgr();

    void initialize(const InitializeArg& arg);

    /// Advances the scalable font manager.
    void update();

    /// Returns the scalable font called @a name, or nullptr if there is none.
    /// The original returns nn::font::ScalableFont*, which derives from nn::font::FontBase.
    nn::font::FontBase* getFont(const sead::SafeString& name);
    const char* findFontName(const nn::font::ScalableFont* font) const;

private:
    /// One registered font together with the name it is looked up by.
    struct FontEntry {
        sead::SafeStringBase<char> mName;  // 0x00
        nn::font::ScalableFont mFont;      // 0x10
    };
    KSYS_CHECK_SIZE_NX150(FontEntry, 0x48);

    u8 _08[0x20];                                                   // 0x08
    nn::font::TextureCache* mTextureCache = nullptr;                // 0x28
    u32 mFontCount = 0;                                             // 0x30
    FontEntry* mFonts = nullptr;                                    // 0x38
    sead::CriticalSection mCriticalSection;                         // 0x40
    UpdateTextureCacheThread* mUpdateTextureCacheThread = nullptr;  // 0x80
    u32 mTextureCacheVersion = 0;                                   // 0x88
    bool mRequestTextureCacheUpdate = false;                        // 0x8c
    bool mTextureCacheUpdateInProgress = false;                     // 0x8d
    bool mRequestTextureCacheReset = false;                         // 0x8e
};
KSYS_CHECK_SIZE_NX150(ScalableFontMgr, 0x90);

}  // namespace eui
