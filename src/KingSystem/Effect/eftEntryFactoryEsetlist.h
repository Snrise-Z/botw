#pragma once

#include "KingSystem/Effect/eftEsetlistResource.h"
#include "KingSystem/Resource/resEntryFactory.h"

namespace ksys::eft {

class EntryFactoryEsetlist : public res::EntryFactoryBase {
    // NON_MATCHING: clang emits checkDerivedRuntimeTypeInfoStatic out of line and tail calls it
    // from checkDerivedRuntimeTypeInfo; the original inlined the static body (same logic).
    SEAD_RTTI_OVERRIDE(EntryFactoryEsetlist, res::EntryFactoryBase)
public:
    EntryFactoryEsetlist(f32 size_multiplier = 1.0, u32 size_constant = 0)
        : EntryFactoryBase(size_multiplier, size_constant) {}
    ~EntryFactoryEsetlist() override;

    u32 getResourceSize() const override { return sizeof(EsetlistResource); }
    u32 getLoadDataAlignment() const override { return mResource.getLoadDataAlignment(); }

    sead::DirectResource* newResource_(sead::Heap* heap, s32 alignment) override;

private:
    EsetlistResource mResource;
};

}  // namespace ksys::eft
