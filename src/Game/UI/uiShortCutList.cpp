#include "Game/UI/uiShortCutList.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/UI/uiShortCutListItem.h"

namespace uking::ui {

void ShortCutList::initGuideStatePart(eui::LayoutEx* layout) {
    mGuideState.init(layout);
}

template <typename GetFrame>
f32 ShortCutList::findNeighbourAnimFrame(s32 index, GetFrame get_frame) {
    // Only search backwards if the slot immediately to the right isn't in view.
    s32 step = 1;
    s32 neighbour = index + 1;
    auto* content = getContentByIndexInAll(neighbour);
    if (!content) {
        step = -1;
        neighbour = index - 1;
        content = getContentByIndexInAll(neighbour);
    }

    f32 frame = 0.0f;
    while (content) {
        if (auto* item = sead::DynamicCast<ShortCutListItem>(content)) {
            frame = get_frame(item->mIconPart);
            if (!sead::Mathf::equalsEpsilon(frame, 0.0f, 0.001f))
                break;
        }
        neighbour += step;
        content = getContentByIndexInAll(neighbour);
    }
    return frame;
}

f32 ShortCutList::findNeighbourBombLoopAnimFrameMaybe(s32 index) {
    return findNeighbourAnimFrame(
        index, [](const ShortCutItemIconPart& icon) { return icon.getBombLoopAnimFrameMaybe(); });
}

f32 ShortCutList::findNeighbourIconNowAnimFrameMaybe(s32 index) {
    return findNeighbourAnimFrame(
        index, [](ShortCutItemIconPart& icon) { return icon.getIconNowAnimFrameMaybe(); });
}

eui::LayoutEx* ShortCutList::findOpenEffectLayoutNearIndex(s32 index, s32 effect) {
    if (effect == 2)
        return nullptr;

    // Search the visible run from its left edge, excluding the slot being refreshed.
    s32 neighbour = index - 1;
    if (getContentByIndexInAll(neighbour)) {
        while (getContentByIndexInAll(neighbour - 1))
            --neighbour;
    } else {
        neighbour = index + 1;
    }

    while (auto* content = getContentByIndexInAll(neighbour)) {
        if (auto* item = sead::DynamicCast<ShortCutListItem>(content)) {
            if (auto* layout = item->mIconPart.getOpenEffectLayoutMaybe(effect))
                return layout;
        }
        ++neighbour;
        if (neighbour == index)
            ++neighbour;
    }
    return nullptr;
}

}  // namespace uking::ui
