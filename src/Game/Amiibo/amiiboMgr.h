#pragma once

#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class AmiiboHistory;

class AmiiboMgr {
    SEAD_SINGLETON_DISPOSER(AmiiboMgr)

    AmiiboMgr();
    virtual ~AmiiboMgr();

public:
    void init(sead::Heap* heap);

    bool queryHistoryTodayWithWorldMgrCheck(AmiiboHistory* history, bool arg) const;
    bool guaranteedEpona() const;
    void registerAmiibo(AmiiboHistory* history);

    // TODO: the rest of the class layout has not been decompiled yet.
};

}  // namespace uking
