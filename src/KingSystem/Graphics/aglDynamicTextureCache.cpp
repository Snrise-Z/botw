#include <utility/aglDynamicTextureCache.h>

#include <common/aglTextureData.h>
#include <mc/seadCoreInfo.h>
#include <utility/aglDynamicTextureAllocator.h>

namespace agl::utl {

namespace {

bool isContextOverflowed() {
    return DynamicTextureAllocator::instance()
        ->getContext(sead::CoreInfo::getCurrentCoreId())
        .isOverflowed();
}

}  // namespace

DynamicTextureCache::DynamicTextureCache()
    : mIsDynamic(false), mMaxTextureCount(0), mTextures(nullptr) {}

DynamicTextureCache::~DynamicTextureCache() {
    mTexturesInUse.freeBuffer();
    if (mTextures) {
        delete[] mTextures;
        mTextures = nullptr;
        mMaxTextureCount = 0;
    }
}

void DynamicTextureCache::initialize(s32 max_texture_count, sead::Heap* heap) {
    mTexturesInUse.allocBuffer(max_texture_count, heap, 8);
    if (max_texture_count > 0) {
        auto* textures = new (heap, 8, std::nothrow) TextureData[max_texture_count];
        if (textures) {
            mMaxTextureCount = max_texture_count;
            mTextures = textures;
        }
    }
}

// NON_MATCHING: Clearing the SDK bool stores zero directly instead of clearing bit 0.
// Construction clears the whole byte and only begin and end change it thereafter.
bool DynamicTextureCache::begin() {
    if (isContextOverflowed()) {
        mIsDynamic = false;
        mTexturesInUse.clear();
    }
    return true;
}

// NON_MATCHING: The SDK bool takes the overflow bit directly instead of merging it into
// the old byte. The other seven bits remain zero throughout the cache's lifetime.
void DynamicTextureCache::end() {
    mIsDynamic = isContextOverflowed();
}

void DynamicTextureCache::pushBack_(TextureData* texture) {
    if (!isContextOverflowed())
        return;

    // The backing buffer falls back to slot zero even when the pointer queue is full.
    const auto next_slot = [this] {
        const s32 index = mTexturesInUse.size();
        return u32(mMaxTextureCount) > u32(index) ? &mTextures[index] : mTextures;
    };
    *next_slot() = *texture;
    mTexturesInUse.pushBack(next_slot());
}

// NON_MATCHING: The bool test puts the replay path first. PtrArray::popFront calls the
// out-of-line erase instead of inlining the overlapping move and queue size decrement.
TextureData* DynamicTextureCache::alloc(DrawContext* draw_context,
                                        const sead::SafeString& debug_label, TextureFormat format,
                                        u32 width, u32 height, u32 mip_level_num,
                                        GPUMemVoidAddr* gpu_mem_addr, AllocateType allocate_type,
                                        bool allocator_option) {
    if (!mIsDynamic) {
        auto* texture = DynamicTextureAllocator::instance()->alloc(
            draw_context, debug_label, format, width, height, mip_level_num, gpu_mem_addr,
            static_cast<DynamicTextureAllocator::AllocateType>(allocate_type), allocator_option,
            false);
        pushBack_(texture);
        return texture;
    }
    if (mTexturesInUse.size() < 1)
        return nullptr;
    return mTexturesInUse.popFront();
}

}  // namespace agl::utl
