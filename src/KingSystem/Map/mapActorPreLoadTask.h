#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Thread/ManagedTaskHandle.h"
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorParam;
}

namespace ksys::map {

class ActorPreLoadMgr;

class ActorPreLoadTask : public ksys::TaskData {
    SEAD_RTTI_OVERRIDE(ActorPreLoadTask, TaskData)
    friend class ActorPreLoadMgr;

public:
    enum class State : u16 {
        Uninitialized = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
        _5 = 5,
        _6 = 6,
        _7 = 7,
    };

    ActorPreLoadTask() = default;
    virtual ~ActorPreLoadTask() = default;

    bool run();
    bool init(const sead::SafeString& name);
    void unload();

private:
    bool loadModelResources();

    sead::FixedSafeString<64> mActorName;  // 0x08
    res::Handle mPackHandle;               // 0x60
    u32 mExtraResFlags = 0;                // 0xb0
    res::Handle mExtraResHandles[32];      // 0xb8
    u16 mNumExtraRes = 0;                  // 0xab8
    u16 mRefCount = 0;                     // 0xaba
    State mState = State::Uninitialized;   // 0xabc
    bool mLoaded = false;                  // 0xabe
    bool mNeedsUpdate = false;             // 0xabf
    ksys::ManagedTaskHandle mTaskHandle;   // 0xac0
    void* mLoadContext = nullptr;          // 0xae8
    act::ActorParam* mParam = nullptr;     // 0xaf0
    u8 _af8[0x10];                         // 0xaf8
};
KSYS_CHECK_SIZE_NX150(ActorPreLoadTask, 0xb08);

}  // namespace ksys::map
