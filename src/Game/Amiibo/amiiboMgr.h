#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "Game/Amiibo/amiiboHistory.h"

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class AmiiboMgr {
    SEAD_SINGLETON_DISPOSER(AmiiboMgr)

    AmiiboMgr();
    virtual ~AmiiboMgr();

public:
    void init(sead::Heap* heap);

    bool queryHistoryTodayWithWorldMgrCheck(AmiiboHistory* history, bool arg) const;
    bool guaranteedEpona() const;
    void registerAmiibo(AmiiboHistory* history);

    AmiiboHistory& getAmiiboHistory() { return mHistory; }
    const AmiiboHistory& getAmiiboHistory() const { return mHistory; }

    sead::Vector3f& getAmiiboPosition() { return mPosition; }

private:
    // TODO: the rest of the class layout has not been decompiled yet.
    u8 _28[0x74];              // 0x028
    sead::Vector3f mPosition;  // 0x09c
    u8 _a8[0xb8];              // 0x0a8
    AmiiboHistory mHistory;    // 0x160
};

}  // namespace uking
