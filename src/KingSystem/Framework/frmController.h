#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace ksys::frm {

class SeadController;

class Controller : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Controller)

public:
    Controller() = default;
    virtual ~Controller();

    // Name comes from the function list; the purpose is not clear yet.
    void __auto0(s64 value, bool enabled);

    void addSeadController(SeadController* controller);
    void removeSeadController(SeadController* controller);
};

}  // namespace ksys::frm
