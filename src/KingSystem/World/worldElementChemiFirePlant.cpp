#include "KingSystem/World/worldElementChemiFirePlant.h"

#include "KingSystem/Chemical/chmElementName.h"

namespace ksys::world {

ElementChemiFirePlant::ElementChemiFirePlant(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, true), mUser(arg.mUser) {}

ElementChemiFirePlant::~ElementChemiFirePlant() = default;

}  // namespace ksys::world
