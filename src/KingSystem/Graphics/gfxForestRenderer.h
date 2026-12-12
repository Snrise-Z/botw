#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class ForestRenderer {
public:
    void x_2();
    void x_3(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance);
    void x_4();
    void x_5();
    void x_6(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance, f32 arg);
    void x();

    s32 x_7(const sead::Vector3f& vec);

    s32 getState() const { return mState; }

private:
    u8 _0[0x54];  // 0x00
    s32 mState;   // 0x54
};

// File format used by the .blwp resources that initForestRendererFiles loads.
struct ForestRendererFileHeader {
    char magic[4];          // 0x00
    u8 version;             // 0x04
    u8 flag;                // 0x05
    u16 _06;                // 0x06
    u32 endian;             // 0x08
    u32 data_size;          // 0x0c
    u32 _10;                // 0x10
    u32 num_entries;        // 0x14
    u32 name_table_offset;  // 0x18
    u32 _1c;                // 0x1c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileHeader, 0x20);

struct ForestRendererFileEntry {
    u32 size;         // 0x00
    u32 num_items;    // 0x04
    u32 name_offset;  // 0x08
    u32 _0c;          // 0x0c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileEntry, 0x10);

struct ForestRendererFileItem {
    sead::Vector3f pos_a;  // 0x00
    sead::Vector3f pos_b;  // 0x0c
    f32 distance;          // 0x18
    u32 _1c;               // 0x1c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileItem, 0x20);

}  // namespace ksys::gfx
