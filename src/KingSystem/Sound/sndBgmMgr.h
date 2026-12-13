#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

class BgmEntryList;

/// Manages the BGM players and the sound effects that are tied to them.
class BgmMgr {
public:
private:
    u8 _00[0x78];

public:
    BgmEntryList* mBgmEntryList;  // 0x78
};

}  // namespace ksys::snd
