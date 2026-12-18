#pragma once

#include <basis/seadRawPrint.h>
#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadEnum.h>
#include <prim/seadScopedLock.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A relative index into the table of raw amiibo character ids. Like sead::Enum, the wrapper
/// stores a relative index and the value the game data uses for it is looked up in a lazily
/// built value table.
class AmiiboCharacterId {
public:
    /// The raw character ids. An entry is (game id << 16) | (character id << 8) | character
    /// variant. The four entries named AmiiboNNN belong to the amiibo that use the generic drop
    /// tables "Item_Amiibo_DropTable_NNN".
    enum ValueType {
        None = 0xffffff,
        Link = 0x10000,
        ToonLink = 0x10001,
        Zelda = 0x10100,
        Sheik = 0x10101,
        Ganondorf = 0x10201,
        WolfLink = 0x10300,
        Amiibo012 = 0x10500,
        Amiibo015 = 0x10800,
        Amiibo014 = 0x10700,
        Amiibo013 = 0x10600,
        Guardian = 0x14000,
        Bokoblin = 0x14100,
    };
    static constexpr s32 cCount = 13;

    /// The raw character ids in enum order.
    class ValueArray {
    public:
        // NON_MATCHING: the final critical section unlock is a tail call here, while the original
        // calls it before returning; otherwise the generated code is identical.
        ValueArray() {
            sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getInitValueArrayCS_());
            if (mBuffer)
                return;

            struct Array : sead::SafeArray<s32, cCount> {
                Array()
                    : sead::SafeArray<s32, cCount>{{None, Link, ToonLink, Zelda, Sheik, Ganondorf,
                                                    WolfLink, Amiibo012, Amiibo015, Amiibo014,
                                                    Amiibo013, Guardian, Bokoblin}} {}
            };
            static Array sArray{};
            mSize = sArray.size();
            mBuffer = sArray.getBufferPtr();
        }

        s32 size() const { return mSize; }
        s32& operator[](s32 idx) { return *get(idx); }
        const s32& operator[](s32 idx) const { return *get(idx); }

        s32* get(s32 idx) {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

        const s32* get(s32 idx) const {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

    private:
        s32 mSize = 0;           // 0x00
        s32* mBuffer = nullptr;  // 0x08
    };

    AmiiboCharacterId() : mIdx(0) {}
    /// Looks up the index of the character id @a value; index 0 is used if it is unknown.
    AmiiboCharacterId(s32 value) {
        s32 idx = findRelativeIndex_(value);
        if (idx == -1) {
            SEAD_ASSERT_MSG(false, "could not convert to relative index: %d", idx);
            idx = 0;
        }
        setRelativeIndex(idx);
    }
    // The original wrappers are passed and returned indirectly, so the copy constructor must not
    // be trivial.
    AmiiboCharacterId(const AmiiboCharacterId& other) : mIdx(other.mIdx) {}

    AmiiboCharacterId& operator=(const AmiiboCharacterId& other) = default;

    /// The raw character id this object refers to.
    s32 value() const { return getArray_()[getRelativeIndex()]; }

    s32 getRelativeIndex() const { return mIdx; }
    void setRelativeIndex(s32 idx) { mIdx = idx; }

    static ValueArray& getArray_() {
        static ValueArray sBuffer;
        return sBuffer;
    }

    /// Returns the index of @a value in the value table, or -1 if it is not in it.
    static s32 findRelativeIndex_(s32 value) {
        const ValueArray& array = getArray_();
        for (s32 i = 0, n = array.size(); i < n; ++i) {
            if (array[i] == value)
                return i;
        }
        return -1;
    }

private:
    s32 mIdx;
};

/// A relative index into the table of amiibo series ids. The series id is the
/// (game id << 8) | character id part of a character id.
class AmiiboSeriesId {
public:
    /// The amiibo series ids. A series id is the (game id << 8) | character id part of a
    /// character id; the four entries named AmiiboNNN are the series of the amiibo that use the
    /// generic drop tables "Item_Amiibo_DropTable_NNN".
    enum ValueType {
        None = 0xffff,
        LinkToonLink = 0x100,
        ZeldaSheik = 0x101,
        Ganondorf = 0x102,
        WolfLink = 0x103,
        Amiibo012 = 0x105,
        Amiibo015 = 0x108,
        Amiibo014 = 0x107,
        Amiibo013 = 0x106,
        Guardian = 0x140,
        Bokoblin = 0x141,
    };
    static constexpr s32 cCount = 11;

    /// The amiibo series ids in enum order.
    class ValueArray {
    public:
        // NON_MATCHING: the final critical section unlock is a tail call here, while the original
        // calls it before returning; otherwise the generated code is identical.
        ValueArray() {
            sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getInitValueArrayCS_());
            if (mBuffer)
                return;

            struct Array : sead::SafeArray<s32, cCount> {
                Array()
                    : sead::SafeArray<s32, cCount>{{None, LinkToonLink, ZeldaSheik, Ganondorf,
                                                    WolfLink, Amiibo012, Amiibo015, Amiibo014,
                                                    Amiibo013, Guardian, Bokoblin}} {}
            };
            static Array sArray{};
            mSize = sArray.size();
            mBuffer = sArray.getBufferPtr();
        }

        s32 size() const { return mSize; }
        s32& operator[](s32 idx) { return *get(idx); }
        const s32& operator[](s32 idx) const { return *get(idx); }

        s32* get(s32 idx) {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

        const s32* get(s32 idx) const {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

    private:
        s32 mSize = 0;           // 0x00
        s32* mBuffer = nullptr;  // 0x08
    };

    AmiiboSeriesId() : mIdx(0) {}
    /// Looks up the index of the series @a value; index 0 is used if it is unknown.
    AmiiboSeriesId(s32 value) {
        s32 idx = findRelativeIndex_(value);
        if (idx == -1) {
            SEAD_ASSERT_MSG(false, "could not convert to relative index: %d", idx);
            idx = 0;
        }
        setRelativeIndex(idx);
    }
    // The original wrappers are passed and returned indirectly, so the copy constructor must not
    // be trivial.
    AmiiboSeriesId(const AmiiboSeriesId& other) : mIdx(other.mIdx) {}

    AmiiboSeriesId& operator=(const AmiiboSeriesId& other) = default;

    bool operator==(const AmiiboSeriesId& rhs) const { return mIdx == rhs.mIdx; }
    bool operator!=(const AmiiboSeriesId& rhs) const { return mIdx != rhs.mIdx; }

    /// The series id this object refers to.
    s32 value() const { return getArray_()[getRelativeIndex()]; }

    s32 getRelativeIndex() const { return mIdx; }
    void setRelativeIndex(s32 idx) { mIdx = idx; }

    static ValueArray& getArray_() {
        static ValueArray sBuffer;
        return sBuffer;
    }

    /// Returns the index of @a value in the value table, or -1 if it is not in it.
    static s32 findRelativeIndex_(s32 value) {
        const ValueArray& array = getArray_();
        for (s32 i = 0, n = array.size(); i < n; ++i) {
            if (array[i] == value)
                return i;
        }
        return -1;
    }

private:
    s32 mIdx;
};

/// A relative index into the table of amiibo ids (the "numbering ids" that identify an amiibo).
class AmiiboId {
public:
    /// The amiibo ids. The table is built together with the item amiibo action code.
    class ValueArray {
    public:
        ValueArray();

        s32 size() const { return mSize; }
        s32& operator[](s32 idx) { return *get(idx); }
        const s32& operator[](s32 idx) const { return *get(idx); }

        s32* get(s32 idx) {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

        const s32* get(s32 idx) const {
            if (u32(mSize) <= u32(idx))
                return mBuffer;
            return &mBuffer[idx];
        }

    private:
        s32 mSize = 0;           // 0x00
        s32* mBuffer = nullptr;  // 0x08
    };

    AmiiboId() : mIdx(0) {}
    /// Looks up the index of the amiibo id @a value; index 0 is used if it is unknown.
    AmiiboId(s32 value) {
        s32 idx = findRelativeIndex_(value);
        if (idx == -1) {
            SEAD_ASSERT_MSG(false, "could not convert to relative index: %d", idx);
            idx = 0;
        }
        setRelativeIndex(idx);
    }
    // The original wrappers are passed and returned indirectly, so the copy constructor must not
    // be trivial.
    AmiiboId(const AmiiboId& other) : mIdx(other.mIdx) {}

    AmiiboId& operator=(const AmiiboId& other) = default;

    /// The amiibo id this object refers to.
    s32 value() const { return getArray_()[getRelativeIndex()]; }

    s32 getRelativeIndex() const { return mIdx; }
    void setRelativeIndex(s32 idx) { mIdx = idx; }

    static ValueArray& getArray_() {
        static ValueArray sBuffer;
        return sBuffer;
    }

    /// Returns the index of @a value in the value table, or -1 if it is not in it.
    static s32 findRelativeIndex_(s32 value) {
        const ValueArray& array = getArray_();
        for (s32 i = 0, n = array.size(); i < n; ++i) {
            if (array[i] == value)
                return i;
        }
        return -1;
    }

private:
    s32 mIdx;
};

}  // namespace uking
