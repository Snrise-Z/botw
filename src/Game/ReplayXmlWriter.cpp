#include "Game/ReplayXmlWriter.h"

namespace uking {

// NON_MATCHING: the generated destructor and its thunks store the secondary base vtable
// redundantly because that store is not eliminated; everything else is identical
ReplayXmlWriter::~ReplayXmlWriter() {
    if (mFlags & 2)
        saveReplayXmlToFile(this);

    delete mDocument;
    mDocument = nullptr;
}

}  // namespace uking
