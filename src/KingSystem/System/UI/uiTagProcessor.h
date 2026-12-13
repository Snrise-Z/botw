#pragma once

#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class MessageSet;
}

namespace ksys::ui {

class TagProcessor : public eui::TagProcessor {
public:
    NN_RUNTIME_TYPEINFO(eui::TagProcessor)

    TagProcessor(eui::MessageMgr* msgMgr, eui::FontMgr* fontMgr);

private:
    eui::MessageSet* mMessageSet = nullptr;  // 0x50
    f32 mPictFontScale = 0.0f;               // 0x58
    u16 mSystemTagFlags = 0;                 // 0x5c
};

KSYS_CHECK_SIZE_NX150(TagProcessor, 0x60);

}  // namespace ksys::ui
