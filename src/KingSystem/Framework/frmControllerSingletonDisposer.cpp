#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

SEAD_SINGLETON_DISPOSER_IMPL(Controller)

/// Returns the sead controller that is currently accepting input, or nullptr if there is none.
/// The original implementation has this helper in the same translation unit as the singleton.
sead::Controller* getSeadController() {
    return Controller::instance()->getSeadController();
}

}  // namespace ksys::frm
