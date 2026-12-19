#pragma once

#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>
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

/// In release builds this helper only returns false.
bool return_0__();

/// Empty in release builds. ResourceUnit::load calls it only for resources read from a real file
/// device, passing the path and whether it needs decompression, so it looks like a stubbed debug
/// log of the file load.
void stubbedLogFileLoad(const sead::SafeString& path, bool isCompressed);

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

// These three helpers are only referenced by ResourceUnit::load/prepareLoad. They remember, read
// and clear the pointer that the resource manager keeps while a load is in flight.
void* getResLoadArgAllocSize();
void setResLoadArgAllocSize(void* load_arg);
void clearResLoadArgAllocSize();

void setResourceMgrPack(Handle* pack);

/// Extracts the file extension of the resource at the given path and stores it in `extension`.
/// Returns whether the path has an extension.
bool getResourceExtension(sead::BufferedSafeString& extension, const sead::StringBuilder& path);

}  // namespace ksys::res
