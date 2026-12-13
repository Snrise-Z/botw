#pragma once

#include <heap/seadDisposer.h>
#include <nn/os.h>
#include <thread/seadMutex.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class Rumble {
    SEAD_SINGLETON_DISPOSER(Rumble)
    Rumble() = default;
    virtual ~Rumble();

public:
    void init(sead::Heap* heap);
    void calc();

private:
    u16 _28{};
    u64 _30{};
    u64 _38{};
    nn::os::Tick _40 = nn::os::GetSystemTick();
    u32 _48{};
    u32 _4c;
    u32 _50{};
    sead::Mutex mMutex;
    u32 _98{};
};
KSYS_CHECK_SIZE_NX150(Rumble, 0xA0);

}  // namespace ksys
