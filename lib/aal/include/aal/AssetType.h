#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadEnum.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>

namespace aal {

/// Kind of audio asset an "AMTA" record describes. The enumerators use the values from the
/// original binary.
class AssetType {
public:
    enum ValueType {
        Wave = 0,
        Stream = 1,
        Unknown = 0xFF,
    };

    struct IndexTag {};

    AssetType() : mIdx(0) {}
    AssetType(ValueType value) : AssetType(static_cast<int>(value)) {}
    AssetType(int value) {
        int idx = findRelativeIndex_(static_cast<ValueType>(value));
        if (idx == -1)
            idx = 0;
        setRelativeIndex(idx);
    }
    AssetType(IndexTag, int index) : mIdx(index) {}

    AssetType& operator=(const AssetType& other) = default;
    bool operator==(const AssetType& rhs) const { return mIdx == rhs.mIdx; }
    bool operator!=(const AssetType& rhs) const { return mIdx != rhs.mIdx; }
    bool operator==(ValueType value) const { return mIdx == findRelativeIndex_(value); }
    bool operator!=(ValueType value) const { return mIdx != findRelativeIndex_(value); }

    /// Returns the asset kind stored at this object's index.
    int getArray_();

    int getRelativeIndex() const { return mIdx; }
    void setRelativeIndex(int idx) { mIdx = idx; }

    constexpr static int size() { return cCount; }
    constexpr static int getLastIndex() { return size() - 1; }

private:
    class ValueArray {
    public:
        ValueArray() {
            sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getInitValueArrayCS_());
            if (mBuffer)
                return;
            struct Array : sead::SafeArray<int, cCount> {
                Array() : sead::SafeArray<int, cCount>{0, 1, 0xFF} {}
            };
            static Array sArray{};
            mSize = sArray.size();
            mBuffer = sArray.getBufferPtr();
        }

        s32 size() const { return mSize; }

        int& operator[](s32 idx) { return *get(idx); }
        const int& operator[](s32 idx) const { return *get(idx); }

        int* get(s32 idx) {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

        const int* get(s32 idx) const {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

    private:
        s32 mSize = 0;
        int* mBuffer = nullptr;
    };
    friend class ValueArray;

    static ValueArray& getValueArray_() {
        static ValueArray sBuffer;
        return sBuffer;
    }

    /// Relative index of `value`, or -1 if it is not a known enumerator. Defined out of line so
    /// that callers do not pay for the lookup.
    static int findRelativeIndex_(ValueType value);

    static constexpr int cCount = 3;

    int mIdx;
};

}  // namespace aal
