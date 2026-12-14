#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>

namespace aal {

/// The kind of an audio asset. The raw value stored in an asset's meta record is mapped to a
/// relative index through getArray_; unknown values fall back to Wave.
class AssetType {
public:
    enum ValueType {
        Wave = 0,
        Stream = 1,
        Unknown = 0xFF,
    };

    AssetType() : mIdx(0) {}
    AssetType(ValueType value) : AssetType(static_cast<int>(value)) {}
    AssetType(int value) {
        int idx = findRelativeIndex_(static_cast<ValueType>(value));
        if (idx == -1)
            idx = 0;
        mIdx = idx;
    }

    AssetType& operator=(const AssetType& other) = default;
    bool operator==(const AssetType& rhs) const { return mIdx == rhs.mIdx; }
    bool operator!=(const AssetType& rhs) const { return mIdx != rhs.mIdx; }
    bool operator==(ValueType value) const { return mIdx == findRelativeIndex_(value); }
    bool operator!=(ValueType value) const { return mIdx != findRelativeIndex_(value); }

    ValueType value() const { return static_cast<ValueType>(mIdx); }
    operator int() const { return static_cast<int>(value()); }

    int getRelativeIndex() const { return mIdx; }
    void setRelativeIndex(int idx) { mIdx = idx; }

    static int findRelativeIndex(ValueType value) { return findRelativeIndex_(value); }
    static int findRelativeIndex_(ValueType value);

private:
    class ValueArray {
    public:
        ValueArray();
        s32 size() const { return mSize; }
        int& operator[](s32 idx) { return *get(idx); }
        const int& operator[](s32 idx) const { return *get(idx); }
        int* get(s32 idx) {
            if (static_cast<u32>(mSize) <= static_cast<u32>(idx))
                return mBuffer;
            return &mBuffer[idx];
        }
        const int* get(s32 idx) const {
            if (static_cast<u32>(mSize) <= static_cast<u32>(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

    private:
        s32 mSize = 0;
        int* mBuffer = nullptr;
    };

    static ValueArray& getArray_() {
        static ValueArray sBuffer;
        return sBuffer;
    }

    static constexpr int cCount = 3;

    int mIdx;
};

}  // namespace aal
