#include "Game/UI/uiMapIconEntry.h"

#include "Game/UI/uiMapIconLocationNameEntry.h"
#include "Game/UI/uiMapIconMapNameEntry.h"
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

MapIconEntry::~MapIconEntry() {
    mLayout = nullptr;
    mMassDrawPane = nullptr;
    mOwnerMarker = nullptr;
    mParentPane = nullptr;
    mIconType = 0x21;
    mInstanceVisible = false;
}

void MapIconEntry::updateInstant() {
    attachToParentIfVisible();
    if (mOwnerMarker)
        mOwnerMarker->refreshScreenPos();
    updatePosition();
    updateVisibilityInstant();

    if (mOwnerMarker && mOwnerMarker->isVillageIcon()) {
        auto* marker = sead::DynamicCast<MapMarkerWithLocation>(mOwnerMarker);
        if (marker && marker->mLocationIconEntry)
            marker->mLocationIconEntry->updateInstant();
    }
}

void MapIconEntry::updateAnimated() {
    attachToParentIfShown();
    if (mOwnerMarker)
        mOwnerMarker->refreshScreenPos();
    updatePositionAnimated();
    updateVisibilityAnimated();

    if (mOwnerMarker && mOwnerMarker->isVillageIcon()) {
        auto* marker = sead::DynamicCast<MapMarkerWithLocation>(mOwnerMarker);
        if (marker && marker->mLocationIconEntry)
            marker->mLocationIconEntry->updateAnimated();
    }
    releaseFinishedMarker();
}

void MapIconEntry::attachToParentIfVisible() {
    if (!mMassDrawPane && mOwnerMarker && (mOwnerMarker->mFlags & 1) && mLayout) {
        auto* pane = mLayout->GetPane();
        if (!pane->GetParent() && mParentPane)
            mParentPane->AppendChild(pane);
    }
}

void MapIconEntry::attachToParentIfShown() {
    if (!mMassDrawPane && mOwnerMarker && (mOwnerMarker->mFlags & 3) == 3 && mLayout) {
        auto* pane = mLayout->GetPane();
        if (!pane->GetParent() && mParentPane)
            mParentPane->AppendChild(pane);
    }
}

void MapIconEntry::setLayout(eui::LayoutEx* layout) {
    mLayout = layout;
    if (layout) {
        mParentPane = layout->GetPane()->GetParent();
        if (mParentPane)
            mParentPane->RemoveChild(layout->GetPane());
    }
}

void MapIconEntry::detachFromParent() {
    if (mLayout && mLayout->GetPane()->GetParent() && mParentPane)
        mParentPane->RemoveChild(mLayout->GetPane());
}

s32 MapIconEntry::getIconVariant() {
    return 0;
}

MapIconLocationNameEntry::~MapIconLocationNameEntry() {
    mOffset = {0.0f, 0.0f};
}

void MapIconLocationNameEntry::updateInstant() {
    attachToParentIfVisible();
    updatePosition();
    updateVisibilityInstant();
}

void MapIconLocationNameEntry::updateAnimated() {
    attachToParentIfShown();
    updatePositionAnimated();
    updateVisibilityAnimated();
    releaseFinishedMarker();
}

void MapIconLocationNameEntry::updatePosition() {
    if (mOwnerMarker && (mOwnerMarker->mFlags & 1) && mLayout) {
        const auto& pos = mOwnerMarker->mScreenPos;
        mLayout->GetPane()->SetPosition({{{pos.x + mOffset.x, pos.y + mOffset.y, 0.0f}}});
    }
}

void MapIconLocationNameEntry::updatePositionAnimated() {
    if (mOwnerMarker && (mOwnerMarker->mFlags & 0x4001) == 0x4001 && mLayout) {
        const auto& pos = mOwnerMarker->mScreenPos;
        mLayout->GetPane()->SetPosition({{{pos.x + mOffset.x, pos.y + mOffset.y, 0.0f}}});
    }
}

void MapIconLocationNameEntry::attachToParentIfShown() {
    if (mOwnerMarker && (mOwnerMarker->mFlags & 3) == 3 && mLayout) {
        auto* pane = mLayout->GetPane();
        if (!pane->GetParent() && mParentPane)
            mParentPane->AppendChild(pane);
    }
}

MapIconMapNameEntry::~MapIconMapNameEntry() {
    mTypeAnim = nullptr;
}

void MapIconMapNameEntry::updateVisibilityInstant() {
    MapIconEntry::updateVisibilityInstant();
    if (mOwnerMarker && (mOwnerMarker->mFlags & 1)) {
        setMapMarkerAncientText(this);
        updateScaleForZoom();
    }
}

}  // namespace uking::ui
