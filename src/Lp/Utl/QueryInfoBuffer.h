#pragma once

#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace Lp::Utl {

/// A preallocated buffer used by Lunchpack while an actor is being queried or created.
///
/// The real class lives in the Lunchpack library, which is not part of this repository. It is
/// declared here with the layout and construction/destruction semantics the decompiled callers
/// rely on: it holds the actor procedure handle that is released when the buffer is destroyed.
class QueryInfoBuffer {
public:
    ksys::act::BaseProcHandle mHandle;  // 0x00
};

KSYS_CHECK_SIZE_NX150(QueryInfoBuffer, 0x10);

}  // namespace Lp::Utl
