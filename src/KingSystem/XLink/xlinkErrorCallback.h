#pragma once

#include "xlink2/xlink2Error.h"

namespace xlink2 {
class User;

// Callback interface used by ErrorMgr to report xlink2 errors.
class ErrorCallback {
public:
    virtual void errorOccurred(const Error& error, const User& user, const char* message);
    virtual void debugBreakRequested();
};
}  // namespace xlink2
