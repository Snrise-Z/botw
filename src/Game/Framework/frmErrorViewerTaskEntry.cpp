#include "Game/Framework/frmErrorViewerTask.h"

namespace uking::frm {

ErrorViewerTask::Entry::Entry() : mId(0), mValue(0) {}

bool ErrorViewerTask::Entry::isValid() const {
    return mId != 0 || mValue != 0;
}

}  // namespace uking::frm
