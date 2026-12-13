#pragma once

#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>
#include "Game/Actor/actPlayerCreateTrace.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class InstParamPack;
class Actor;
}  // namespace ksys::act

namespace uking::ui {
enum class PouchItemType;
enum class EquipmentSlot;
}  // namespace uking::ui

namespace uking::act {
struct WeaponModifierInfo;

enum class CreateEquipmentSlot : u8 {
    WeaponSword = 0,
    WeaponShield = 1,
    WeaponBow = 2,
    ArmorHead = 3,
    ArmorUpper = 4,
    ArmorLower = 5,
    Length = 6,
};

inline bool isArmorCreateEquipmentSlot(s32 slot) {
    return slot == (s32)CreateEquipmentSlot::ArmorHead ||
           slot == (s32)CreateEquipmentSlot::ArmorUpper ||
           slot == (s32)CreateEquipmentSlot::ArmorLower;
}

// Used in both CreatePlayerEquipActorMgr and CreatePlayerTrashActorMgr.
// The class is stubbed out in release builds: only the constructor and init() exist, so the
// members that hold rendering parameters are named after the values init() writes.
class PlayerCreateDebugStub {
public:
    void init();

private:
    s32 mType = 3;                                   // 0x00
    sead::SafeString mDebugStatus;                   // 0x08
    f32 mFontScale = 1;                              // 0x18
    u32 mFlags = 0;                                  // 0x1c
    sead::Color4f mColor20 = sead::Color4f::cBlack;  // 0x20
    sead::Color4f mColor30 = sead::Color4f::cBlack;  // 0x30
    sead::Vector2f mOffset{0, 0};                    // 0x40
    sead::Vector2f mSize{1, 1};                      // 0x48
    sead::Color4f mColor50 = sead::Color4f::cBlue;   // 0x50
    // Reserved for the stubbed-out debug board: only zero-initialised, never read.
    u64 _60 = 0;                                     // 0x60
    u64 _68 = 0;                                     // 0x68
    u64 _70 = 0;                                     // 0x70
    sead::Vector3f mPosition{0, 0, 0};               // 0x78
    sead::Color4f mColor84 = sead::Color4f::cBlack;  // 0x84
};
KSYS_CHECK_SIZE_NX150(PlayerCreateDebugStub, 0x98);

inline void PlayerCreateDebugStub::init() {
    struct MsgStub {
        sead::SafeString msg;
        u64 unused{};
    } stub{};
    stub.msg = "読み込み中デバッグボード";  // Loading Debug Board
    mType = 3;
    mDebugStatus = "◎読み込み中◎";  // Loading
    mFontScale = 0.9;
    mFlags = 0;
    mColor20 = {1.0f, 1.0f, 1.0f, 1.0f};
    mColor30 = {0.2f, 0.2f, 0.2f, 1.0f};
    mOffset.set(1.8, 0);
    mSize.set(198.638428, 34.742115);
    mColor50 = {0.0f, 0.8f, 0.8f, 0.3f};
    _60 = 0;
    _68 = 0;
    _70 = 0;
    mPosition = {-506.679992, -256.519989, 0};
    mColor84 = {0.0f, 0.0f, 0.0f, 1.0f};
}

class CreatePlayerEquipActorMgr {
    SEAD_SINGLETON_DISPOSER(CreatePlayerEquipActorMgr)
    CreatePlayerEquipActorMgr();
    virtual ~CreatePlayerEquipActorMgr();

public:
    void init();
    void postCalc();
    void resetAll();
    void reset(s32 slot_idx);
    bool areAllWeaponActorsReady() const;
    bool isEquipmentProcReady(s32 slot_idx) const;
    ksys::act::Actor* tryGetEquipmentActor(s32 slot_idx);

    void requestCreateWeapon(s32 slot_idx, const sead::SafeString& name, int value,
                             const WeaponModifierInfo* modifier, const sead::SafeString& caller);
    void requestCreateWeapon(const sead::SafeString& name, int value,
                             const WeaponModifierInfo* modifier, const sead::SafeString& caller);

    void requestCreateArmor(s32 slot_idx, const sead::SafeString& name, int dye_color,
                            const sead::SafeString& caller);
    void requestCreateArmor(const sead::SafeString& name, int dye_color,
                            const sead::SafeString& caller);

    void requestCreateDefaultArmor(s32 slot_idx, const sead::SafeString& caller);
    void requestCreateArmorHeadB(const sead::SafeString& name, int dye_color,
                                 const sead::SafeString& caller);

private:
    enum class EntryStatus : s32 { Idle = 0, Loading = 1, Ready = 2 };

    template <typename T>
    class Slots {
    private:
        sead::SafeArray<T, (s32)CreateEquipmentSlot::Length> mArray;

    public:
        T& operator[](s32 idx) { return mArray[idx]; }
        const T& operator[](s32 idx) const { return mArray[idx]; }
        s32 size() const { return mArray.size(); }
    };

    class Entry {
        friend class CreatePlayerEquipActorMgr;
        sead::FixedStringBuilder<64> mActorName;
        EntryStatus mStatus = EntryStatus::Idle;
        ksys::act::BaseProcLink mProcLink;

        void reset() {
            mActorName.clear();
            mStatus = EntryStatus::Idle;
            mProcLink.reset();
        }
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x68);

    // inlined helpers
    bool isSlotLoading(s32 slot_idx) const;
    void deleteLoadingProc(s32 slot_idx);
    void onSlotLoadingRequested(s32 slot_idx, const sead::SafeString& name);

    Slots<ksys::act::BaseProcHandle> mProcHandles{};
    sead::BitFlag8 mIsLoading;
    PlayerCreateTracer mTracer;
    Slots<Entry> mEntries{};

    // stubbed in release builds
    ksys::StringBoard mStringBoard;
    // Initialised to zero by the constructor and never read; reserved for the stubbed debug
    // board. Needed to keep the following member at its original offset.
    u64 _310 = 0;

    PlayerCreateDebugStub mDebugStub;
};
KSYS_CHECK_SIZE_NX150(CreatePlayerEquipActorMgr, 0x3B0);

bool needsArmorHeadB(const sead::SafeString& armor_head_name,
                     const sead::SafeString& armor_upper_name);
bool isArmorHeadMantleType2(const sead::SafeString& armor_head_name);
bool isArmorUpperNotUseMantleType0(const sead::SafeString& armor_upper_name);

}  // namespace uking::act
