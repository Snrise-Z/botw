#include "aal/ShapeSetupper.h"

#include <prim/seadEndian.h>

#include "aal/ShapeMgr.h"
#include "aal/ShapeParam.h"

namespace aal {

ShapeSetupper::ShapeSetupper(ShapeMgr* mgr) : mShapeMgr(mgr) {}

ShapeSetupper::~ShapeSetupper() = default;

// NON_MATCHING: instruction scheduling only; the conversion function pointer and the field being
// converted are loaded in the opposite order, the instruction sequence and size are identical.
bool ShapeSetupper::setup(const void* data, sead::Heap* heap) {
    const auto* header = static_cast<const ShapeSetupperHeader*>(data);

    if (header->mMagic[0] != 'S' || header->mMagic[1] != 'H' || header->mMagic[2] != 'S' ||
        header->mMagic[3] != 'T')
        return false;

    const sead::Endian::Types endian = sead::Endian::markToEndian(header->mEndian);
    if (endian != sead::Endian::cBig)
        return false;

    const u16 version = sead::Endian::toHostU16(endian, header->mVersion);

    if (version == 1) {
        setupOld_(data, endian, heap);
        return true;
    }

    if (version == 2) {
        const s32 count = static_cast<s32>(sead::Endian::toHostU32(endian, header->mCount));
        const Entry* entries = reinterpret_cast<const Entry*>(header + 1);
        for (s32 i = 0; i < count; i++) {
            const u32 offset = sead::Endian::toHostU32(endian, entries[i].mOffset);
            const Record* record =
                reinterpret_cast<const Record*>(reinterpret_cast<const u8*>(header) + offset);

            ShapeParam param;
            param.mType = sead::Endian::toHostU32(endian, record->mType);
            param.mVec1 = sead::Vector3f(
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.x)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.y)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.z)));
            param.mVec2 = sead::Vector3f(
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.x)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.y)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.z)));
            param.mVec3 = sead::Vector3f(
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.x)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.y)),
                sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.z)));
            param.mFlags = sead::Endian::toHostU32(endian, record->mFlags);
            param.mFlag1 = record->mFlag1 == 1;
            param.mFlag2 = record->mFlag2 == 1;
            param.mFlag3 = record->mFlag3 == 1;

            sead::SafeStringBase<char> name(record->mName);
            mShapeMgr->createAndRegisterTemplate(name, param, heap);
        }

        return true;
    }

    return false;
}

// NON_MATCHING: instruction scheduling only; the conversion function pointer and the field being
// converted are loaded in the opposite order, the instruction sequence and size are identical.
bool ShapeSetupper::setupOld_(const void* data, sead::Endian::Types endian, sead::Heap* heap) {
    const auto* header = static_cast<const ShapeSetupperHeader*>(data);

    const s32 count = static_cast<s32>(sead::Endian::toHostU32(endian, header->mCount));
    const Entry* entries = reinterpret_cast<const Entry*>(header + 1);
    for (s32 i = 0; i < count; i++) {
        const u32 offset = sead::Endian::toHostU32(endian, entries[i].mOffset);
        const RecordOld* record =
            reinterpret_cast<const RecordOld*>(reinterpret_cast<const u8*>(header) + offset);

        ShapeParam param;
        param.mType = sead::Endian::toHostU32(endian, record->mType);
        param.mVec1 = sead::Vector3f(
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.x)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.y)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec1.z)));
        param.mVec2 = sead::Vector3f(
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.x)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.y)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec2.z)));
        param.mVec3 = sead::Vector3f(
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.x)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.y)),
            sead::Endian::toHostF32(endian, reinterpret_cast<const u32*>(&record->mVec3.z)));
        param.mFlags = sead::Endian::toHostU32(endian, record->mFlags);
        param.mFlag1 = record->mFlag1 == 1;
        param.mFlag2 = record->mFlag2 == 1;

        sead::SafeStringBase<char> name(record->mName);
        mShapeMgr->createAndRegisterTemplate(name, param, heap);
    }

    return true;
}

}  // namespace aal
