#pragma once

#include <basis/seadTypes.h>

namespace ksys::frm {

class SeadController;

class Controller {
public:
    static Controller* instance() { return sInstance; }

    // Name comes from the function list; the purpose is not clear yet.
    void __auto0(s64 value, bool enabled);

    void addSeadController(SeadController* controller);
    void removeSeadController(SeadController* controller);

private:
    static Controller* sInstance;
};

}  // namespace ksys::frm
