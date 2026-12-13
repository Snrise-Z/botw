#include "KingSystem/Event/evtActionContext.h"

namespace ksys::evt {

void ActionContext::resetParams() {
    mInlineParams.count = 0;
}

}  // namespace ksys::evt
