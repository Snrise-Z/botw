#include "KingSystem/System/UI/euiScalableFontMgr.h"

#include <thread/seadThreadUtil.h>

#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/seadGraphicsAccessor.h"

namespace eui {

ScalableFontMgr::InitializeArg::InitializeArg()
    : mHeap(nullptr), mTextureCacheArg(nullptr), mFontInfo(nullptr), mFontCount(0),
      mPriority(sead::ThreadUtil::ConvertPrioritySeadToPlatform(0x11)),
      mCoreMask(sead::CoreId::cMain) {}

ScalableFontMgr::ScalableFontMgr() {}

ScalableFontMgr::~ScalableFontMgr() {
    mUpdateTextureCacheThread->quit(false);
    mUpdateTextureCacheThread->waitDone();
    delete mUpdateTextureCacheThread;
}

// NON_MATCHING: the compiler places the texture cache argument and the font argument in separate
// stack slots instead of reusing one and keeps the object pointers in different variables, so the
// frame and most instructions differ; the calls, control flow and buffer accesses are identical.
void ScalableFontMgr::initialize(const InitializeArg& arg) {
    sead::Graphics* graphics = sead::Graphics::instance();
    graphics->lockDrawContext();

    nn::font::TextureCache::InitializeArg texture_cache_arg = *arg.mTextureCacheArg;
    texture_cache_arg.mAllocateFunction = NwAllocator::ui2dAllocateFunction;
    texture_cache_arg.mHeap = arg.mHeap;

    mTextureCache = new (arg.mHeap) nn::font::TextureCache();
    mTextureCache->Initialize(static_cast<sead::GraphicsAccessor*>(graphics)->getDevice(),
                              texture_cache_arg, nullptr, 0, 0);
    mTextureCache->RegisterTextureViewToDescriptorPool(RegisterSlotForTexture, nullptr);

    const s32 count = arg.mFontCount;
    if (count >= 1) {
        if (FontEntry* fonts = new (arg.mHeap) FontEntry[count]) {
            mFontCount = count;
            mFonts = fonts;
        }
    }

    for (u32 i = 0; i < mFontCount; ++i) {
        mFonts[i].name = arg.mFontInfo[i].mName;

        nn::font::ScalableFont::InitializeArg font_arg;
        font_arg.SetDefault();
        font_arg.mTextureCache = mTextureCache;
        font_arg.mSize = arg.mFontInfo[i].mSize;
        font_arg.mIndex = arg.mFontInfo[i].mIndex;
        font_arg.mStyle = 1;
        mFonts[i].font.Initialize(font_arg);
    }

    mUpdateTextureCacheThread = new (arg.mHeap) UpdateTextureCacheThread(
        mTextureCache, "UpdateTextureCacheThread", arg.mHeap, arg.mPriority);
    mUpdateTextureCacheThread->setAffinity(arg.mCoreMask);
    mUpdateTextureCacheThread->start();

    graphics->unlockDrawContext();
}

// NON_MATCHING: the compiler schedules the two stores of the first branch in a different order and
// keeps the worker thread pointer in a different variable, so most instructions differ; the
// branches, calls and stores are identical.
void ScalableFontMgr::update() {
    if (mTextureCacheUpdateInProgress) {
        if (!mUpdateTextureCacheThread->mBusy) {
            mTextureCache->CompleteTextureCache();
            ++mTextureCacheVersion;
            mTextureCacheUpdateInProgress = false;
        }
        return;
    }

    if (mRequestTextureCacheReset) {
        mTextureCache->ResetTextureCache();
        u32 count = mFontCount;
        if (count != 0) {
            FontEntry* entry = mFonts;
            do {
                entry->font.RegisterAlternateCharGlyph();
                ++entry;
            } while (--count != 0);
        }
        ++mTextureCacheVersion;
        mRequestTextureCacheReset = false;
        return;
    }

    if (mRequestTextureCacheUpdate) {
        mUpdateTextureCacheThread->mBusy = true;
        if (mUpdateTextureCacheThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking)) {
            mRequestTextureCacheUpdate = false;
            mTextureCacheUpdateInProgress = true;
        } else {
            mUpdateTextureCacheThread->mBusy = false;
        }
    }
}

// NON_MATCHING: the loop index is widened differently and the font array and the name are kept in
// different variables, so most instructions differ; the loop, string comparison and control flow
// are identical.
nn::font::FontBase* ScalableFontMgr::getFont(const sead::SafeString& name) {
    const u32 count = mFontCount;
    for (u32 i = 0; i != count; ++i) {
        if (name == mFonts[i].name)
            return &mFonts[i].font;
    }

    return nullptr;
}

const char* ScalableFontMgr::findFontName(const nn::font::ScalableFont* font) const {
    if (mFontCount == 0)
        return nullptr;

    FontEntry* entry = mFonts;
    u32 count = mFontCount;
    do {
        if (&entry->font == font)
            return entry->name.cstr();
        ++entry;
    } while (--count != 0);

    return nullptr;
}

}  // namespace eui
