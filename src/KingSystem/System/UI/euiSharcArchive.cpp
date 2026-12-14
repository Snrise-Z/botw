#include "KingSystem/System/UI/euiSharcArchive.h"

#include <basis/seadNew.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSharcArchiveRes.h>

namespace eui {

SharcArchive::SharcArchive() : mArchiveRes(nullptr) {}

SharcArchive::~SharcArchive() {
    finalize();
}

void SharcArchive::finalize() {
    if (mArchiveRes) {
        sead::ResourceMgr::instance()->unload(mArchiveRes);
        mArchiveRes = nullptr;
    }
}

void SharcArchive::initialize(sead::Heap* heap, void* data, u32 size) {
    sead::ResourceMgr::CreateArg arg;
    sead::DirectResourceFactory<sead::SharcArchiveRes> factory;

    arg.buffer = static_cast<u8*>(data);
    arg.file_size = size;
    arg.buffer_size = size;
    arg.factory = &factory;
    arg.heap = heap;

    mArchiveRes =
        sead::DynamicCast<sead::SharcArchiveRes>(sead::ResourceMgr::instance()->create(arg));
}

void SharcArchive::startFileReader(FileReader* reader) const {
    reader->mIndex = -1;
    reader->mArchive = mArchiveRes;
    reader->tryOpenDirectory(&reader->mHandle, sead::SafeString(""));
}

// NON_MATCHING: clang stores the object's table pointer at the start of the destructor while the
// original does not; the directory close and member/base destruction sequence is otherwise
// identical.
SharcArchive::FileReader::~FileReader() {
    if (mArchive)
        tryCloseDirectory(&mHandle);
}

bool SharcArchive::FileReader::readNext() {
    u32 num_read = 0;
    tryReadDirectory(&num_read, &mHandle, &mEntry, 1);

    if (num_read != 1)
        return false;

    ++mIndex;
    return true;
}

}  // namespace eui
