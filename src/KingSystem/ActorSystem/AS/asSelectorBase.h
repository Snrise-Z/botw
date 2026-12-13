#pragma once

#include "KingSystem/ActorSystem/AS/asElement.h"

namespace ksys::as {

/// Base class for the selectors. Manages the list of child elements.
class SelectorBase : public Element {
    SEAD_RTTI_OVERRIDE(SelectorBase, Element)
public:
    SelectorBase();
    ~SelectorBase() override;

    bool m8(const InitArg& arg) override;
    bool m10(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m11(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m12(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m13(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m14() override;
    void m15(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m16(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m17() override;
    void m19(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m20(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m21(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m22(const InitArg& arg, res::ASResource* resource) override;
    s64 m23(const InitArg& arg, res::ASResource* resource) override;
    void* m24(const InitArg& arg, res::ASResource* resource) override;
    void* m25(const InitArg& arg, res::ASResource* resource) override;
    void* m26(const InitArg& arg, res::ASResource* resource) override;
    void* m27(const InitArg& arg, res::ASResource* resource) override;
    void m28(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m29(const InitArg& arg, res::ASResource* resource, f32 value) override;
    s64 m30() override;
    s64 m31(const InitArg& arg, res::ASResource* resource) override;
    s64 m33() override;
    void m34() override;
    void m35(const InitArg& arg, res::ASResource* resource) override;
    void m36() override;

private:
    u32 mNumChildren = 0;        // 0x08
    void** mChildren = nullptr;  // 0x10
};

}  // namespace ksys::as
