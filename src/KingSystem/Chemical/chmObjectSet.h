#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// A set of chemical bodies belonging to one object.
class ObjectSet : public sead::hostio::Node {
public:
    ObjectSet();
    virtual ~ObjectSet();

    /// Applies |flag| to all bodies in the set.
    void update(bool flag);

private:
    sead::CriticalSection mCriticalSection;  // 0x08
    bool _48 = false;                        // 0x48
    void* _50 = nullptr;                     // 0x50
    sead::Buffer<Body> mBodies;              // 0x58
    void* _68 = nullptr;                     // 0x68
    sead::Buffer<Body> mBodies2;             // 0x70
    u32 _80 = 0;                             // 0x80
};
KSYS_CHECK_SIZE_NX150(ObjectSet, 0x88);

}  // namespace ksys::chm
