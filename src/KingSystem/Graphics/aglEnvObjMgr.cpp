#include <environment/aglEnvObjMgr.h>

namespace agl::env {

void EnvObjMgr::clear(int group_index) {
    for (EnvObj*& object : mObjects) {
        const agl::utl::INamedObj& named_obj = *object;
        if (group_index == -1 || mGroups[group_index].mName == named_obj.getGroupName())
            object->clear_();
    }
    markActiveListDirty();
    INamedObjMgr::mFlags |= cFlagNeedsUpdate;
}

}  // namespace agl::env
