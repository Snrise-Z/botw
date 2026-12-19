#pragma once

namespace ksys::act {

/// Manages the debug models that the actor debug text is drawn for.
///
/// The manager keeps a global array of models and exposes per-frame operations over it. Only the
/// members needed by ActorDebug are declared here; the rest of the class has not been decompiled
/// yet.
class ActorDebugModelMgr {
public:
    virtual ~ActorDebugModelMgr();

    /// Recomputes the frustum visibility of every debug model.
    void updateFrustumCulling();
};

}  // namespace ksys::act
