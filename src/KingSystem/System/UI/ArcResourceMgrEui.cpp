#include <filedevice/seadFileDevice.h>
#include <filedevice/seadFileDeviceMgr.h>
#include <filedevice/seadPath.h>
#include <new>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>

#include "KingSystem/System/UI/ArcResourceMgrEui.h"

namespace eui {

ArcResourceMgr::ArcResourceMgr() = default;

ArcResourceMgr::~ArcResourceMgr() = default;

void ArcResourceMgr::loadArchivesInDirectory(sead::Heap* heap, const sead::SafeString& path) {
    sead::FixedSafeString<256> archivePath;
    sead::FileDevice* device =
        sead::FileDeviceMgr::instance()->findDeviceFromPath(path, &archivePath);

    sead::DirectoryHandle dirHandle;
    if (!device->tryOpenDirectory(&dirHandle, archivePath))
        return;

    sead::DirectoryEntry entry;
    while (dirHandle.read(&entry, 1)) {
        if (entry.is_directory)
            continue;

        loadArchive(
            heap, sead::FormatFixedSafeString<256>("%s/%s", archivePath.cstr(), entry.name.cstr()));
    }
}

// NON_MATCHING: the stack frame assigns the resource factory and the load arguments different
// slots and keeps one extra value in a callee-saved register; the control flow and the logic are
// identical.
void ArcResourceMgr::loadArchive(sead::Heap* heap, const sead::SafeString& path) {
    OneTimeBinaryResourceFactory factory;

    bool hasTriedToCreateWithDecomp = false;
    sead::ResourceMgr::LoadArg arg;
    arg.path = path;
    arg.instance_heap = heap;
    arg.load_data_heap = heap;
    arg.instance_alignment = sead::DirectResource::cLoadDataAlignment;
    arg.load_data_alignment = 0x1000;
    arg.factory = &factory;
    arg.assert_on_alloc_fail = true;
    arg.has_tried_create_with_decomp = &hasTriedToCreateWithDecomp;

    sead::Resource* resource = sead::ResourceMgr::instance()->tryLoad(arg, "", nullptr);
    auto* directResource = sead::DynamicCast<sead::DirectResource>(resource);
    if (directResource) {
        sead::FixedSafeString<64> name;
        sead::Path::getBaseFileName(&name, path);

        auto* arc = new (heap, 8) ArcResource(this, name, directResource->getRawData());
        insertBefore(&mStartEnd, objToListNode(arc));
    }
}

void* ArcResourceMgr::findArchiveData(const sead::SafeString& name) const {
    const s32 offset = mNodeOffset;
    ArcResource* arc = listNodeToObj(mStartEnd.next());
    ArcResource* end = listNodeToObj(&mStartEnd);
    while (arc != end) {
        if (arc->mName.isEqual(name))
            return arc->mData;

        auto* node = static_cast<sead::ListNode*>(sead::PtrUtil::addOffset(arc, offset));
        arc = static_cast<ArcResource*>(sead::PtrUtil::addOffset(node->next(), -offset));
    }
    return nullptr;
}

const ArcResourceMgr::ArcResource* ArcResourceMgr::findArcResource(const sead::SafeString& name,
                                                                   s32) const {
    const s32 offset = mNodeOffset;
    ArcResource* end = listNodeToObj(&mStartEnd);
    for (ArcResource* arc = listNodeToObj(mStartEnd.next()); arc != end;) {
        if (arc->mName.isEqual(name))
            return arc;

        auto* node = static_cast<sead::ListNode*>(sead::PtrUtil::addOffset(arc, offset));
        arc = static_cast<ArcResource*>(sead::PtrUtil::addOffset(node->next(), -offset));
    }
    return nullptr;
}

// NON_MATCHING: the compiler emits an explicit null check for the delete expression and keeps the
// list node offset live instead of carrying the node pointer across iterations; the logic is
// identical.
void ArcResourceMgr::unloadAllArchives() {
    const s32 offset = mNodeOffset;
    ArcResource* arc = listNodeToObj(mStartEnd.next());
    ArcResource* end = listNodeToObj(&mStartEnd);
    while (arc != end) {
        auto* node = static_cast<sead::ListNode*>(sead::PtrUtil::addOffset(arc, offset));
        sead::ListNode* next = node->next();
        void* data = arc->mData;

        delete arc;
        sead::FileDeviceMgr::instance()->unload(static_cast<u8*>(data));

        arc = static_cast<ArcResource*>(sead::PtrUtil::addOffset(next, -offset));
    }
}

void ArcResourceMgr::addArchiveToList(ArcResource* archive) {
    insertBefore(&mStartEnd, objToListNode(archive));
}

void ArcResourceMgr::eraseArchiveFromList(ArcResource* archive) {
    erase(objToListNode(archive));
}

sead::DirectResource* ArcResourceMgr::OneTimeBinaryResourceFactory::newResource_(sead::Heap*, s32) {
    mResourceCreated = true;
    return new (mResourceStorage) sead::DirectResource;
}

}  // namespace eui
