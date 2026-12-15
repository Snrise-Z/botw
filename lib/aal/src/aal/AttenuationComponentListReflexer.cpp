#include "aal/AttenuationComponentListReflexer.h"

#include "aal/AttenuationDirectivity.h"
#include "aal/Attenuator.h"

namespace aal {

// The managers expose debug host objects for the attenuator and directivity component lists, so
// their shared reflexer base is instantiated for those component types.
template class AttenuationComponentListReflexer<Attenuator>;
template class AttenuationComponentListReflexer<AttenuationDirectivity>;

}  // namespace aal
