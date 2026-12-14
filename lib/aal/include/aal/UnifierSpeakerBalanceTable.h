#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {

/// Look-up table of precomputed speaker balances for the unified sound sources.
class UnifierSpeakerBalanceTable {
public:
    UnifierSpeakerBalanceTable();
    ~UnifierSpeakerBalanceTable();

    void initialize(sead::Heap* heap);
    void makeTable();

private:
    void* mTable;      // 0x00
    void* mData;       // 0x08
    s32 mNumInterior;  // 0x10
};
KSYS_CHECK_SIZE_NX150(UnifierSpeakerBalanceTable, 0x18);

}  // namespace aal
