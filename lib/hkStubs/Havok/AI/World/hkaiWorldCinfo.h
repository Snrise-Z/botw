#pragma once

#include <Havok/AI/NavVolumePathfinding/Utils/hkaiVolumePathfindingUtil.h>
#include <Havok/AI/Pathfinding/Utils/hkaiPathfindingUtil.h>
#include <Havok/Common/Base/Math/Vector/hkVector4.h>

/// Partial stub. Models the memory layout that the HavokAI system relies on.
class hkaiWorldCinfo {
public:
    hkaiWorldCinfo();
    ~hkaiWorldCinfo() = default;

    hkVector4 m_up;                                          // 0x00
    u8 m_field10;                                            // 0x10
    u8 m_field11;                                            // 0x11
    u8 _12[0x1c - 0x12];                                     // 0x12
    f32 m_field1c;                                           // 0x1c
    u8 _20[0x24 - 0x20];                                     // 0x20
    s32 m_field24;                                           // 0x24
    u8 _28[0x30 - 0x28];                                     // 0x28
    s32 m_field30;                                           // 0x30
    u8 _34[0x60 - 0x34];                                     // 0x34
    hkaiPathfindingUtil::FindPathInput m_pathInput;          // 0x60
    s32 m_fieldA8;                                           // 0xa8
    u8 _ac[0xe2 - 0xac];                                     // 0xac
    u8 m_fieldE2;                                            // 0xe2
    u8 m_fieldE3;                                            // 0xe3
    u8 _e4[0xfc - 0xe4];                                     // 0xe4
    s32 m_fieldFC;                                           // 0xfc
    s32 m_field100;                                          // 0x100
    s32 m_field104;                                          // 0x104
    s32 m_field108;                                          // 0x108
    u8 _10c[0x110 - 0x10c];                                  // 0x10c
    void* m_field110;                                        // 0x110
    void* m_field118;                                        // 0x118
    void* m_field120;                                        // 0x120
    void* m_field128;                                        // 0x128
    hkaiVolumePathfindingUtil::FindPathInput m_volumeInput;  // 0x130
    u8 _178[0x1e0 - 0x178];                                  // 0x178
};
