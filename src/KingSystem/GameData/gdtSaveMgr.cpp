#include "KingSystem/GameData/gdtSaveMgr.h"

#include <cstring>
#include <thread/seadDelegateThread.h>
#include <thread/seadMessageQueue.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Resource/resResourceGameSaveData.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(SaveMgr)

bool SaveMgr::enableGdtMgrChangeOnlyMode(s32 save_number) {
    if (mMode != 0)
        return false;

    mMode = 1;
    mSaveNumbers[0] = save_number;

    gdt::Manager* mgr = gdt::Manager::instance();
    if (!mgr)
        return false;

    mgr->setChangeOnlyMode();
    mThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

// NON_MATCHING: clang hoists the size comparison above the mode check and materializes the
// early-return path in an extra block; the logic is otherwise identical.
bool SaveMgr::saveAlbumPicture(const sead::SafeString& name, const u8* data, s32 data_size,
                               s32 buffer_size) {
    if (data_size == 0)
        return false;
    if (mMode != 0)
        return false;
    if (data_size > buffer_size)
        return false;
    if (mSaveDataBufferCapacity <= static_cast<u32>(buffer_size))
        return false;

    mMode = 2;
    mPictureDirty = true;
    sead::MemUtil::fillZero(mPictureBuffer, buffer_size);
    sead::MemUtil::copy(mPictureBuffer, data, data_size);
    mPictureSize = buffer_size;

    mFilePath.copy(name);

    mThread->sendMessage(3, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

// NON_MATCHING: clang hoists the size comparison above the mode check and materializes the
// early-return path in an extra block; the logic is otherwise identical.
bool SaveMgr::saveJpegToFile(const sead::SafeString& name, const u8* data, s32 data_size,
                             s32 buffer_size) {
    if (data_size == 0)
        return false;
    if (mMode != 0)
        return false;
    if (data_size > buffer_size)
        return false;
    if (mSaveDataBufferCapacity <= static_cast<u32>(buffer_size))
        return false;

    mMode = 2;
    mPictureDirty = true;
    sead::MemUtil::fillZero(mPictureBuffer, buffer_size);
    sead::MemUtil::copy(mPictureBuffer, data, data_size);
    mPictureSize = buffer_size;

    mFilePath.copy(name);

    mThread->sendMessage(3, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

}  // namespace ksys
