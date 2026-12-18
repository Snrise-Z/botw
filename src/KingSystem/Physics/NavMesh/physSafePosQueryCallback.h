#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {

/// The interface the nav mesh system calls back into while it runs the query.
class SafePosQueryCallback {
public:
    /// Called for the faces around the query point; returns whether the face was accepted.
    virtual bool acceptFace(void* face);
    /// Called once the query has finished.
    virtual void onQueryFinished();
    /// Called when the query is reset.
    virtual bool onReset();
};

}  // namespace ksys::phys
