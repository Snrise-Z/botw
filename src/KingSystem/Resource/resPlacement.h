#pragma once

#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resResource.h"
#include "resource/seadResource.h"

namespace ksys::res {

/// The header of the placement table in a .bplacement file.
struct PlacementTableHeader {
    u8 _00[8];             // 0x00
    s8 mNumEntries;        // 0x08
    u8 _09[3];             // 0x09
    s32 mNameTableOffset;  // 0x0c
};
KSYS_CHECK_SIZE_NX150(PlacementTableHeader, 0x10);

/// One entry of the placement table in a .bplacement file. Both offsets are relative to the start
/// of the file.
struct PlacementEntry {
    u32 mDataOffset;  // 0x00
    u32 mNameOffset;  // 0x04
};
KSYS_CHECK_SIZE_NX150(PlacementEntry, 0x08);

class Placement : public Resource {
    SEAD_RTTI_OVERRIDE(Placement, Resource)
public:
    Placement() = default;
    ~Placement() override = default;

    static void registerFactory(sead::Heap* heap);

    void doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap) override;

    const PlacementTableHeader* mTable = nullptr;  // 0x38
    const PlacementEntry* mEntries = nullptr;      // 0x40
};

}  // namespace ksys::res
