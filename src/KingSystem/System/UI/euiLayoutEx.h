#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

// Declarations for the (not yet decompiled) eui UI library classes used by the pickup window.
// Only the members and virtual functions that the decompiled code needs are declared.

namespace nn::ui2d {
class Group;
class Material;
class ResAnimationBlock;
class ResAnimationContent;
class ResExtUserData;
class ResourceAccessor;
class ResourceTextureInfo;
class TexMap;
class TextureInfo;

/// Base class of eui::Animator.
class AnimTransformBasic {
public:
    virtual const sead::RuntimeTypeInfo::Interface* GetRuntimeTypeInfo() const;  // 0x00
    virtual ~AnimTransformBasic();                                               // 0x08/0x10
    virtual void UpdateFrame(f32);                                               // 0x18
    virtual void SetEnabled(bool);                                               // 0x20
    virtual void Animate();                                                      // 0x28
    virtual void AnimatePane(Pane*);                                             // 0x30
    virtual void AnimateMaterial(Material*);                                     // 0x38
    virtual void SetResource(nn::gfx::Device*, ResourceAccessor*,
                             const ResAnimationBlock*);  // 0x40
    virtual void SetResource(nn::gfx::Device*, ResourceAccessor*, const ResAnimationBlock*,
                             u16);                                                     // 0x48
    virtual void BindPane(Pane*, bool);                                                // 0x50
    virtual void BindGroup(Group*);                                                    // 0x58
    virtual void BindMaterial(Material*);                                              // 0x60
    virtual void ForceBindPane(Pane*, const Pane*);                                    // 0x68
    virtual void UnbindPane(const Pane*);                                              // 0x70
    virtual void UnbindGroup(const Group*);                                            // 0x78
    virtual void UnbindMaterial(const Material*);                                      // 0x80
    virtual void UnbindAll();                                                          // 0x88
    virtual void AnimatePaneImpl(Pane*, const ResAnimationContent*);                   // 0x90
    virtual void AnimateMaterialImpl(Material*, const ResAnimationContent*);           // 0x98
    virtual void AnimateExtUserDataImpl(ResExtUserData*, const ResAnimationContent*);  // 0xa0

    sead::ListNode mListNode;  // 0x08
    void* _18 = nullptr;       // 0x18
    f32 mFrame = 0;            // 0x20
    bool _24 = true;           // 0x24
    u64 _28 = 0;               // 0x28
    u64 _30 = 0;               // 0x30
    u64 _38 = 0;               // 0x38
};

/// A texture map describing how a material samples a texture.
class TexMap {
public:
    TexMap();
    TexMap(const TextureInfo* info);
    void Set(const TextureInfo* info);

    u64 _0 = 0;                       // 0x00
    TextureInfo* mTexture = nullptr;  // 0x08
};
KSYS_CHECK_SIZE_NX150(TexMap, 0x10);

}  // namespace nn::ui2d

namespace eui {

class Animator;
class LayoutEx;

/// A localized string that can be displayed by a UI widget.
class MessageString {
public:
    MessageString();
    MessageString(s32 index, const char16_t* str);
    MessageString(const sead::SafeStringBase<char16_t>& string);

    const char16_t* mString = nullptr;  // 0x00
    s32 mLength = 0;                    // 0x08
};
KSYS_CHECK_SIZE_NX150(MessageString, 0x10);

/// An animation player for a layout pane or material.
class Animator : public nn::ui2d::AnimTransformBasic {
public:
    enum class PlayType : s32;

    Animator();
    ~Animator() override;

    void UpdateFrame(f32 frame) override;
    void SetEnabled(bool enabled) override;

    virtual void Play(PlayType type, f32 frame);
    virtual void PlayAuto(f32 frame);
    virtual void PlayFromCurrent(PlayType type, f32 frame);
    virtual void Stop(f32 frame);
    virtual void StopCurrent();
    virtual void StopAtMin();
    virtual void StopAtMax();

private:
    u64 _40 = 0;    // 0x40
    u64 _48 = 0;    // 0x48
    f32 mRate = 0;  // 0x50
    u16 _54 = 0;    // 0x54
    u16 _56 = 0;    // 0x56
    u64 _58 = 0;    // 0x58
};

/// Extended layout, with animation and message helpers.
class LayoutEx : public nn::ui2d::Layout {
public:
    Animator* tryCreateAnimatorAuto(const char* name, bool make_active);
    void startAnimCloseImpl_(bool child_also, bool force);
    bool isAnimCloseEnd(bool child_also) const;
    bool setMessageStringForEachId(const char* id, const MessageString& message, bool recurse,
                                   void* ctx);
};

/// Sets the texture of the given texture info from a material's texture map.
void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map);

}  // namespace eui

namespace nn::ui2d {

/// Describes the texture that a UI material uses.
class TextureInfo {
public:
    virtual ~TextureInfo();

    ResourceTextureInfo* mTexture = nullptr;  // 0x08
    u32 _10 = 0;                              // 0x10
};
KSYS_CHECK_SIZE_NX150(TextureInfo, 0x18);

}  // namespace nn::ui2d
