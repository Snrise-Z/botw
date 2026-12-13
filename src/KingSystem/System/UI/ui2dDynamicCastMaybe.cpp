#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/uiTagProcessor.h"

namespace nn::ui2d {

template ksys::ui::TagProcessor*
DynamicCastMaybe<ksys::ui::TagProcessor*, nn::font::TagProcessorBase<unsigned short>>(
    nn::font::TagProcessorBase<unsigned short>* obj);

}  // namespace nn::ui2d
