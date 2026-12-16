#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Material;
}  // namespace nn::ui2d

namespace ksys::res {
class Handle;
}  // namespace ksys::res

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

/// One slot of a TextureSlotArray: the handle that loads the texture, and the material and
/// animator that display it.
struct TextureSlot {
    ksys::res::Handle* mHandle = nullptr;     // 0x00
    nn::ui2d::Material* mMaterial = nullptr;  // 0x08
    s32 mTexMapIndex = 0;                     // 0x10, texture map of the material to write
    bool mIsLoaded = false;                   // 0x14
    eui::Animator* mAnimator = nullptr;       // 0x18
};
KSYS_CHECK_SIZE_NX150(TextureSlot, 0x20);

/// An array of texture slots that all load the resource with the same name.
class TextureSlotArray {
public:
    TextureSlotArray();
    virtual ~TextureSlotArray();

    void releaseSlot(s32 index);
    void updateLoads();
    bool isSlotLoaded(s32 index);
    void requestSlotLoad(const sead::SafeString& name, s32 index);
    void setSlotMaterial(s32 index, nn::ui2d::Material* material, s32 tex_map_index,
                         bool set_texture);
    void setIconSlotMaterial(s32 index, nn::ui2d::Material* material, bool set_texture);
    void setIconSlotAnimator(s32 index, eui::LayoutEx* layout, const sead::SafeString& anim_name);

private:
    s32 mNumSlots;                       // 0x08
    TextureSlot* mSlots;                 // 0x10
    nn::ui2d::TextureInfo mTextureInfo;  // 0x18
    s32 mLoadMode;                       // 0x30, 0 tries a synchronous load first
    sead::FixedSafeString<128> mName;    // 0x38
};
KSYS_CHECK_SIZE_NX150(TextureSlotArray, 0xd0);

/// Initializes @a array with @a num_slots slots that all load the resource named @a name.
void initIconTextureSlotsMaybe(TextureSlotArray* array, sead::Heap* heap, s32 load_mode,
                               s32 num_slots, const sead::SafeString& name);

}  // namespace uking::ui
