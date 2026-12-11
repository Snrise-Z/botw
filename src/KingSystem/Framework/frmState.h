#pragma once

#include <basis/seadTypes.h>

namespace ksys::frm {

class StateBase {
public:
    StateBase() = default;
    virtual ~StateBase() = default;

    virtual const char* getName() const { return mName; }
    virtual s32 getId() const { return mId; }

    virtual void enter() {}
    virtual void run() {}
    virtual void leave() {}

private:
    s32 mId = 0;                  // 0x08
    const char* mName = nullptr;  // 0x10
};

template <typename T>
class State : public StateBase {
public:
    ~State() override = default;
};

}  // namespace ksys::frm
