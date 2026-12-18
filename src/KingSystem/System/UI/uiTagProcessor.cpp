#include "KingSystem/System/UI/uiTagProcessor.h"

namespace ksys::ui {

// NON_MATCHING: the compiler schedules the member stores in a different order than the original
// (the same stores and values are emitted, just interleaved differently with the vtable setup).
TagProcessor::TagProcessor(eui::MessageMgr* msgMgr, eui::FontMgr* fontMgr)
    : eui::TagProcessor(msgMgr, fontMgr), mAppTagDelegate(nullptr), mPictFontScale(1.4f),
      mSystemTagFlags(0) {
    mCopySystemTagText = 0;
}

}  // namespace ksys::ui
