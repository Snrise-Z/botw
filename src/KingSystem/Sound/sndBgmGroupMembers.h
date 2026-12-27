#pragma once

#include <container/seadObjList.h>
#include <prim/seadDelegate.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Sound/sndBgmType.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class Bgm;
struct BgmArg;

/// Owns a group's players. A player can have several requests for the same BGM type.
class BgmGroupMembers {
public:
    BgmGroupMembers();
    ~BgmGroupMembers();

    void allocBuffer(s32 capacity, sead::Heap* heap);
    void setOnAdd(sead::IDelegate1<Bgm*>* on_add) { mOnAdd = on_add; }

    void calc();
    void start(f32 fade_sec);
    void stop(f32 fade_sec);

    /// Retain an existing player, or request a new one with asynchronous loading.
    void acquire(BgmType type, sead::Heap* heap);
    /// Return a borrowed player without incrementing its request count.
    Bgm* find(BgmType type);
    /// Drop one request. Removal is deferred until the player can finish.
    void release(BgmType type);

private:
    struct Entry {
        Bgm* bgm = nullptr;
        u32 refCount = 0;
    };

    Entry* findEntry(BgmType type) const;
    Entry* createEntry(const BgmArg& arg);
    /// Unregister and delete the players before releasing the list storage.
    void clear();

    sead::ObjList<Entry> mEntries;
    sead::IDelegate1<Bgm*>* mOnAdd = nullptr;
    sead::IDelegate1<Bgm*>* mOnRemove = nullptr;
    sead::CriticalSection mCriticalSection;
    bool mHasPlayingMember = false;
    bool mShouldDuckBattleEnv = false;
};
KSYS_CHECK_SIZE_NX150(BgmGroupMembers, 0x88);

}  // namespace ksys::snd
