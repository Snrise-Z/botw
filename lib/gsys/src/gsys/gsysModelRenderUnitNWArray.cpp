#include "gsys/gsysModelRenderUnitNWArray.h"

namespace gsys {

ModelRenderUnitNWArray::~ModelRenderUnitNWArray() {
    // Keep the derived vtable installed while the base subobject is destroyed; the optimisation
    // barrier stops the compiler from dropping the store for an otherwise empty destructor.
    asm("");
}

}  // namespace gsys
