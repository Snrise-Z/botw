#include <filedevice/seadPath.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/UI/ArcResourceMgr.h"

namespace ksys::ui {

ArcResourceMgr::ArcResourceMgr() = default;

ArcResourceMgr::~ArcResourceMgr() = default;

// NON_MATCHING: the original keeps one extra empty string temporary alive, so its stack frame
// is larger; every other difference is just a stack-relative offset. The logic is identical.
void ArcResourceMgr::loadArchive(sead::Heap* heap, const sead::SafeString& path) {
    sead::FixedSafeString<256> archivePath(path);

    if (path.findIndex("MultiFilter") != -1)
        return;

    if (!path.endsWith(".sblarc"))
        return;

    archivePath.chop(7);
    archivePath.append(".blarc");

    auto* handle = new (heap) res::Handle;

    res::LoadRequest req;
    req.mRequester = "ui::ArcResourceMgr";
    req.mLoadDataAlignment = 0x1000;
    req.mIsOnDemandLoad = false;
    req.mDeferUnload = false;

    res::Handle::Status status;
    sead::DirectResource* resource = handle->load(archivePath, &req, &status);
    if (resource && sead::DynamicCast<sead::DirectResource>(resource)) {
        sead::FixedSafeString<79> name;
        sead::Path::getFileName(&name, path);
        name.chop(7);

        auto* arc = new (heap) ksys::ui::ArcResource(this, name, resource->getRawData(), handle);
        pushBack(reinterpret_cast<sead::ListNode*>(reinterpret_cast<u8*>(arc) + mNodeOffset));
    }
}

// NON_MATCHING: register allocation differs and the compiler emits an explicit null check for
// the delete expression; the control flow and the logic are identical.
void ArcResourceMgr::findArcResource(const sead::SafeString& name) const {
    sead::ListNode* node = mStartEnd.next();
    const sead::ListNode* end = &mStartEnd;

    while (node != end) {
        sead::ListNode* next = node->next();
        auto* res =
            reinterpret_cast<ksys::ui::ArcResource*>(reinterpret_cast<u8*>(node) - mNodeOffset);
        if (res->mName != "BootUp" && res->mName != "Common" && res->mName != "Horse" &&
            res->mName != "Test" && res->mName != "Title") {
            delete res;
        }
        node = next;
    }
}

}  // namespace ksys::ui
