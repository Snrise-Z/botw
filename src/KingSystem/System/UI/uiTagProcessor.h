#pragma once

#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

class TagProcessor : public eui::TagProcessor {
public:
    NN_RUNTIME_TYPEINFO(eui::TagProcessor)

    TagProcessor(eui::MessageMgr* msgMgr, eui::FontMgr* fontMgr);

private:
    u64 _50;  // 0x50
    f32 _58;  // 0x58
    u16 _5c;  // 0x5c
};

KSYS_CHECK_SIZE_NX150(TagProcessor, 0x60);

}  // namespace ksys::ui
