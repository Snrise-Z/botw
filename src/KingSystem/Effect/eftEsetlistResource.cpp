#include "KingSystem/Effect/eftEsetlistResource.h"

// The vfx relocation helper is declared as a member of nn::vfx::Resource in the SDK headers, but
// the original code calls it without an object; declare it in the (equivalently mangled) namespace
// form so that the relocation data pointer is passed as the first argument.
namespace nn::vfx {
namespace Resource {
void Unrelocate(void* data);
}  // namespace Resource
}  // namespace nn::vfx

namespace ksys::eft {

void EsetlistResource::onDestroy_() {
    nn::vfx::Resource::Unrelocate(getRawData());
}

}  // namespace ksys::eft
