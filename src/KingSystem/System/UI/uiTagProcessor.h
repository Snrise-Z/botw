#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

class TagProcessor : public eui::TagProcessor {
public:
    NN_RUNTIME_TYPEINFO(eui::TagProcessor)

    TagProcessor(eui::MessageMgr* msgMgr, eui::FontMgr* fontMgr);

    void setAppTagDelegate(sead::IDelegate2R<void*, void*, bool>* delegate) {
        mAppTagDelegate = delegate;
    }

private:
    /// Callback that resolves application-specific message tags while the text is being printed.
    sead::IDelegate2R<void*, void*, bool>* mAppTagDelegate = nullptr;  // 0x50
    f32 mPictFontScale = 0.0f;                                         // 0x58
    u16 mSystemTagFlags = 0;                                           // 0x5c
};

KSYS_CHECK_SIZE_NX150(TagProcessor, 0x60);

}  // namespace ksys::ui
