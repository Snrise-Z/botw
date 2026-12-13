#pragma once

#include "aal/AuxBusDataCtrl.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class AuxBusCtrl;

/// Effect chain that is attached to an auxiliary bus.
class AuxBusRootFx {
public:
    virtual ~AuxBusRootFx();

    void calc();
    void clearAuxBusDataCtrl();
    void setAuxBusDataCtrl(AuxBusDataCtrl* ctrl);
};

}  // namespace aal
