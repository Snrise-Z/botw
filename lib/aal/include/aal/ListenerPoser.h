#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace sead {
class Camera;
}  // namespace sead

namespace aal {

/// Positions a listener from a camera. The camera matrix is refined by the derived poser's
/// updateListenerMatrix implementation.
class ListenerPoser : public FixedNamedObj<32>, public sead::hostio::Node {
    SEAD_RTTI_BASE(ListenerPoser)

public:
    explicit ListenerPoser(const sead::SafeStringBase<char>& name);
    virtual ~ListenerPoser();

    /// Removes the poser from the listener manager and deletes it.
    void destroy();

    virtual void reset();

    /// Sets the camera the listener is positioned from.
    virtual void setCamera(sead::Camera* const& camera);
    /// Builds the listener matrix from @a camera_matrix; implemented by the derived posers.
    virtual void updateListenerMatrix(sead::Matrix34f* listener_matrix,
                                      sead::Matrix34f* camera_matrix) = 0;

protected:
    /// Builds a listener matrix that looks along the camera's axes from @a position, displaced by
    /// @a offset.
    static void makeListenerMatrix_(sead::Matrix34f* matrix, const sead::Camera& camera,
                                    const sead::Vector3f& position, const sead::Vector3f& offset);

private:
    sead::Camera* mCamera;  // 0x58

public:
    sead::ListNode mListNode;  // 0x60
};
KSYS_CHECK_SIZE_NX150(ListenerPoser, 0x70);

}  // namespace aal
