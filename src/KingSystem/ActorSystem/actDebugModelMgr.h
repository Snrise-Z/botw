#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Manages the debug models that the actor debug text is drawn for.
///
/// The manager keeps a global array of models and exposes per-frame operations over it. Only the
/// members needed by ActorDebug are declared here; the rest of the class has not been decompiled
/// yet.
class DebugModelMgr {
public:
    DebugModelMgr();
    virtual ~DebugModelMgr();

    /// Updates the debug models: refreshes the links to the actors and objects that the models
    /// are bound to.
    void update();

    /// Recomputes the frustum visibility of every debug model.
    void updateFrustumCulling();
};
KSYS_CHECK_SIZE_NX150(DebugModelMgr, 0x8);

}  // namespace ksys::act
