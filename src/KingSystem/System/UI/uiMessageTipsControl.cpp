#include "KingSystem/System/UI/uiMessageTipsControl.h"

namespace ksys::ui {

// The empty asm keeps the compiler from tail-calling the zero-fill helper: the original calls it
// with a return sequence afterwards.
MessageTipsControl::MessageTipsControl() : _8{} {
#ifdef MATCHING_HACK_NX_CLANG
    asm("");
#endif
}

MessageTipsControl::~MessageTipsControl() = default;

}  // namespace ksys::ui
