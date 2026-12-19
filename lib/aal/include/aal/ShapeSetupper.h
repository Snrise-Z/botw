#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadEndian.h>

#include "KingSystem/Utils/Types.h"
#include "aal/ShapeSetupperHeader.h"

namespace sead {
class Heap;
}

namespace aal {

class ShapeMgr;

/// Loads a "SHST" shape set and registers its records as shape templates.
class ShapeSetupper {
public:
    ShapeSetupper(ShapeMgr* mgr);
    virtual ~ShapeSetupper();

    /// Parses the given SHST data and registers every record as a shape template.
    bool setup(const void* data, sead::Heap* heap);

private:
    /// An entry of the record offset table. The offset points at a record within the file.
    struct Entry {
        u32 mOffset;  // 0x00
        u32 _4;       // 0x04
    };

    /// A shape record of the current (version 2) file format.
    struct Record {
        u32 mType;             // 0x00
        sead::Vector3f mVec1;  // 0x04
        sead::Vector3f mVec2;  // 0x10
        sead::Vector3f mVec3;  // 0x1c
        u32 mFlags;            // 0x28
        u8 mFlag1;             // 0x2c
        u8 mFlag2;             // 0x2d
        u8 mFlag3;             // 0x2e
        char mName[];          // 0x2f
    };

    /// A shape record of the legacy (version 1) file format, which has no third flag.
    struct RecordOld {
        u32 mType;             // 0x00
        sead::Vector3f mVec1;  // 0x04
        sead::Vector3f mVec2;  // 0x10
        sead::Vector3f mVec3;  // 0x1c
        u32 mFlags;            // 0x28
        u8 mFlag1;             // 0x2c
        u8 mFlag2;             // 0x2d
        char mName[];          // 0x2e
    };

    bool setupOld_(const void* data, sead::Endian::Types endian, sead::Heap* heap);

    ShapeMgr* mShapeMgr;  // 0x08
};

KSYS_CHECK_SIZE_NX150(ShapeSetupper, 0x10);

}  // namespace aal
