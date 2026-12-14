#include "aal/DebugFileIOMgr.h"

#include <prim/seadSafeString.h>

namespace aal {

namespace {
const sead::SafeString cDefaultDirectory("aal_debug_file_io");
}  // namespace

DebugFileIOMgr::DialogArg::DialogArg()
    : mExtension(sead::SafeString::cEmptyString), mFileName(sead::SafeString::cEmptyString),
      mDirectory(cDefaultDirectory), mBaseName(sead::SafeString::cEmptyString),
      mPath(sead::SafeString::cEmptyString), mAlignment(0x20) {}

}  // namespace aal
