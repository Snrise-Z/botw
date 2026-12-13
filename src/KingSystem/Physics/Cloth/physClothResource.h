#pragma once

#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

namespace ksys::phys {

class ClothResource : public sead::DirectResource {
public:
    ClothResource();
    ~ClothResource() override;

    void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap) override;

private:
    void* _20{};
    int _28{};
    void* _30{};
    int _38{};
    void* _40{};
    u8 _48{};
    sead::FixedSafeString<128> _50;
};

/// Writes the given stiffness value to every cloth particle owned by the resource's Havok cloth.
/// This is the unnamed function at 0x710121E184; it is declared here until it can be decompiled.
void setClothStiffness(ClothResource* resource, f32 stiffness);

}  // namespace ksys::phys
