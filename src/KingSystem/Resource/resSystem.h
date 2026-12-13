#pragma once

#include <prim/seadSafeString.h>
#include "resHandle.h"

namespace ksys::res {

class EntryFactoryBase;

void registerEntryFactory(EntryFactoryBase* factory, const sead::SafeString& name);
void unregisterEntryFactory(EntryFactoryBase* factory);

bool isHostPath(const sead::SafeString& path);

// In release builds, the only thing this function does is return 1.
// TODO: figure out what this is used for. Stubbed log function?
bool stubbedLogFunction();

// In release builds, the only thing this function does is return 0.
// TODO: figure out what this is used for. Stubbed log function?
bool returnFalse();

// In release builds, the only thing this function does is return 0.
// TODO: figure out what this is used for. Stubbed log function?
bool returnFalse2(const sead::SafeString&);

bool returnFalse3(const sead::SafeString& path);

s32 getDefaultAlignment();

// In release builds, this function does nothing.
// TODO: figure out what this is used for. Stubbed log function?
void registerPackExtension(bool has_extension, const sead::SafeString& extension);

// In release builds, this function does nothing.
// TODO: figure out what this is used for. Stubbed log function?
void stubbedBool(bool);

// TODO: these two helpers are only referenced by ResourceUnit::load. Their purpose is unclear.
bool return_0__();
void nullsub_4709(sead::SafeString& path, bool flag);

/// Clears the ResourceUnit caches. Requests are submitted to the resource manager's task queues.
void clearAllCaches();
void clearAllCaches2();
void clearAllCaches3();

/// Whether resource compaction is currently stopped.
bool isCompactionStopped();
void setCompactionStopped(bool stopped);

void texHandleMgrSetSomeFlags(bool flag);

/// Whether the resource manager has run out of memory.
bool isResourceMgrOom();

bool return1();

/// Does nothing in release builds.
void writeResourceListToCsv();

/// The pointer that a resource load in flight registered with setResLoadArgAllocSize.
void* getResLoadArgAllocSize();

// These two helpers are only referenced by ResourceUnit::prepareLoad. They remember/clear a
// pointer that the resource manager reads while a load is in flight.
void setResLoadArgAllocSize(void* x);
void clearResLoadArgAllocSize();

void setResourceMgrPack(Handle* pack);

}  // namespace ksys::res
