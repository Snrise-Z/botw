#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resResourceMgrTask.h"

namespace ksys::res {

bool stubbedLogFunction() {
    return true;
}

void registerEntryFactory(EntryFactoryBase* factory, const sead::SafeString& name) {
    ResourceMgrTask::instance()->registerFactory(factory, name);
}

void unregisterEntryFactory(EntryFactoryBase* factory) {
    ResourceMgrTask::instance()->unregisterFactory(factory);
}

bool isHostPath(const sead::SafeString& path) {
    return ResourceMgrTask::instance()->isHostPath(path);
}

bool returnFalse() {
    return false;
}

bool returnFalse2(const sead::SafeString&) {
    return false;
}

bool returnFalse3(const sead::SafeString&) {
    return false;
}

s32 getDefaultAlignment() {
    return 8;
}

void registerPackExtension(bool has_extension, const sead::SafeString& extension) {}

void stubbedBool(bool) {}

bool return_0__() {
    return false;
}

void stubbedLogFileLoad(const sead::SafeString& path, bool isCompressed) {}

void writeResourceListToCsv() {}

void clearAllCaches() {
    ResourceMgrTask::instance()->requestClearAllCachesAndTexHandleCache();
}

void clearAllCaches2() {
    ResourceMgrTask::instance()->requestClearAllCaches();
}

void clearAllCaches3() {
    ResourceMgrTask::instance()->requestClearAllCachesForSync();
}

bool isCompactionStopped() {
    ResourceMgrTask* const task = ResourceMgrTask::instance();
    if (task->isCompactionStopped())
        return true;
    if (task->mCompactionRequestedMain != 0)
        return true;
    return task->mCompactionRequestedMip0 != 0;
}

void setCompactionStopped(bool stopped) {
    ResourceMgrTask::instance()->setCompactionStopped(stopped);
}

void texHandleMgrSetSomeFlags(bool flag) {
    ResourceMgrTask::instance()->setTexHandleMgrRepairEnabled(flag);
}

bool isResourceMgrOom() {
    return ResourceMgrTask::instance()->isOutOfMemory();
}

bool return1() {
    return ResourceMgrTask::instance()->return1();
}

void setResourceMgrPack(Handle* pack) {
    ResourceMgrTask::instance()->setPack(pack);
}

}  // namespace ksys::res
