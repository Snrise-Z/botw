#include "KingSystem/World/worldElementSpark.h"

#include <heap/seadHeap.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

// NON_MATCHING: the original passes the (not yet constructed) stack ElementName local as Element's
// unused first constructor argument; here the init argument is passed instead, so clang uses a
// slightly smaller stack frame and a different callee-saved register. Every field is initialized
// identically and the element name is built the same way.
ElementSpark::ElementSpark(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, false) {
    mActor = arg.mActor;
    mPosition = arg.mPosition;
    mParams = arg.mParams;

    chm::ElementName name;
    name.mName = "spark";
    if (mActor != nullptr && mActor->getChemical() != nullptr)
        name.mType = mActor->getChemical()->mElementType;

    Element::emitWrap(name, Manager::instance()->getElementHolderMaybe());
    mActor = nullptr;
}

ElementSpark::~ElementSpark() {
    if (mRigidBody != nullptr) {
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    mEffect.fadeXLink();
}

}  // namespace ksys::world
