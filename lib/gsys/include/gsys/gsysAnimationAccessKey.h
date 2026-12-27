#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitUtil.h>

namespace gsys {

/// A reference to one animation of a model resource, made up of the animation type and an index
/// within that type.
template <typename T>
class AnimationAccessKey {
public:
    AnimationAccessKey() : mType(0), mIndex(0) {}
    AnimationAccessKey(T type, s16 index = 0) : mType(s16(type)), mIndex(index) {}

    T getType() const { return static_cast<T>(mType); }
    s16 getIndex() const { return mIndex; }

    bool operator!=(const AnimationAccessKey& other) const {
        return sead::BitUtil::bitCast<u32>(*this) != sead::BitUtil::bitCast<u32>(other);
    }

    /// Marks the key as referring to no animation.
    void reset() {
        mIndex = -1;
        mType = -1;
    }

    bool isValid() const {
        const u32 key = sead::BitUtil::bitCastPtr<u32>(this);
        return key <= 0xfffeffff && (~key & 0xffff) != 0;
    }

private:
    s16 mType;   // 0x00
    s16 mIndex;  // 0x02
};

}  // namespace gsys
