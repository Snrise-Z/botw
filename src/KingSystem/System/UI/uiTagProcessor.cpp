#include "KingSystem/System/UI/uiTagProcessor.h"

namespace ksys::ui {

// NON_MATCHING: the compiler schedules the member stores in a different order than the original
// (the same stores and values are emitted, just interleaved differently with the vtable setup).
TagProcessor::TagProcessor(eui::MessageMgr* msgMgr, eui::FontMgr* fontMgr)
    : eui::TagProcessor(msgMgr, fontMgr), _50(0), _58(1.4f), _5c(0) {
    _48 = 0;
}

}  // namespace ksys::ui
