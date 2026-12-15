#include "aal/ListenerPoser.h"

#include <gfx/seadCamera.h>

#include "aal/ListenerMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: only register allocation differs; the same name, camera and list node are set up.
ListenerPoser::ListenerPoser(const sead::SafeStringBase<char>& name)
    : FixedNamedObj<32>(name), mCamera(nullptr) {
    SystemAccessor::getListenerMgr()->addListenerPoser(this);
}

ListenerPoser::~ListenerPoser() = default;

void ListenerPoser::destroy() {
    SystemAccessor::getListenerMgr()->removeListenerPoser(this);
    delete this;
}

void ListenerPoser::reset() {
    mCamera = nullptr;
}

void ListenerPoser::setCamera(sead::Camera* const& camera) {
    mCamera = camera;
}

// NON_MATCHING: only register allocation and instruction scheduling differ; the same matrix rows
// are copied and the same translation is computed.
void ListenerPoser::makeListenerMatrix_(sead::Matrix34f* matrix, const sead::Camera& camera,
                                        const sead::Vector3f& position,
                                        const sead::Vector3f& offset) {
    if (matrix == nullptr)
        return;

    sead::Vector3f right;
    sead::Vector3f up;
    sead::Vector3f look;
    camera.getRightVectorByMatrix(&right);
    camera.getUpVectorByMatrix(&up);
    camera.getLookVectorByMatrix(&look);

    *matrix = camera.getMatrix();
    matrix->m[0][3] = -(offset.x + right.dot(position));
    matrix->m[1][3] = -(offset.y + up.dot(position));
    matrix->m[2][3] = -(offset.z + look.dot(position));
}

}  // namespace aal
