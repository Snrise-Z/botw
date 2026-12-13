#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <nn/font/font_Util.h>
#include <nn/ui2d/ui2d_Pane.h>

// Declaration for the (not yet decompiled) nn::ui2d animation base class that eui::Animator
// derives from. Only the members and virtual functions that the decompiled code needs are
// declared.

namespace nn::ui2d {

class Group;
class Material;
class ResAnimationBlock;
class ResAnimationContent;
class ResExtUserData;
class ResourceAccessor;

/// Base class of eui::Animator.
class AnimTransformBasic {
public:
    AnimTransformBasic();

    virtual const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const;  // 0x00

    static const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() {
        static const nn::font::detail::RuntimeTypeInfo s_TypeInfo(getBaseTypeInfoStatic_());
        return &s_TypeInfo;
    }

    virtual ~AnimTransformBasic();            // 0x08/0x10
    virtual void UpdateFrame(f32);            // 0x18
    virtual void SetEnabled(bool);            // 0x20
    virtual void Animate();                   // 0x28
    virtual void AnimatePane(Pane*);          // 0x30
    virtual void AnimateMaterial(Material*);  // 0x38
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
    bool mEnabled = true;      // 0x24
    u64 _28 = 0;               // 0x28
    u64 _30 = 0;               // 0x30
    u64 _38 = 0;               // 0x38

private:
    /// The original class derives from a ui2d base whose type info is the root of the chain.
    static const nn::font::detail::RuntimeTypeInfo* getBaseTypeInfoStatic_() {
        static const nn::font::detail::RuntimeTypeInfo s_BaseTypeInfo(nullptr);
        return &s_BaseTypeInfo;
    }
};

}  // namespace nn::ui2d
