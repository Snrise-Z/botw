#include "KingSystem/World/worldElementChemiFire.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

ElementChemiFire::ElementChemiFire(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, true),
      mElementType(arg.mElementType), mFlags(arg.mFlags), mRigidBody(arg.mRigidBody) {}

ElementChemiFire::~ElementChemiFire() = default;

// NON_MATCHING: Element's unused first constructor argument is a reference to the stack ElementName
// local, which the original materializes and passes before it is constructed; here the init
// argument is passed instead, as in ElementWater/ElementSpark. clang also copies the two leading
// init argument words separately instead of as a single 8-byte value. The element state is
// otherwise identical.
ElementChemiFire* ElementChemiFire::create(chm::World* world, const InitArg& arg) {
    auto* system = chm::System::instance();
    if (!system)
        return nullptr;

    sead::Heap* heap = system->getHeap();
    if (!heap)
        return nullptr;

    sead::CriticalSection& cs = system->getCriticalSection();
    cs.lock();

    sead::Heap* elem_heap = sead::ExpHeap::tryCreate(0x2000, "ElementHolder", heap, 8,
                                                     sead::Heap::cHeapDirection_Forward, true);
    if (!elem_heap) {
        if (!(system->getUpdateFlags() & 4))
            elementEmitMaybe(world);
        cs.unlock();
        return nullptr;
    }

    auto* element = new (heap, std::nothrow) ElementChemiFire(arg, elem_heap);
    if (!element) {
        elementEmitMaybe(world);
        elem_heap->destroy();
        cs.unlock();
        return nullptr;
    }

    chm::ElementName name;
    name.mName = "chemi_fire";
    name.mType = arg.mElementType;
    element->emitWrap(name, Manager::instance()->getElementHolderMaybe());
    if (world->getElementHeapSize() < elem_heap->getSize())
        world->setElementHeapSize(elem_heap->getSize());

    if (element->isEmitted()) {
        cs.unlock();
        return element;
    }

    elementEmitMaybe(world);
    element->m32();
    delete element;

    cs.unlock();
    return nullptr;
}

ElementChemiFirePlant::ElementChemiFirePlant(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, true), mUser(arg.mUser) {}

ElementChemiFirePlant::~ElementChemiFirePlant() = default;

}  // namespace ksys::world
