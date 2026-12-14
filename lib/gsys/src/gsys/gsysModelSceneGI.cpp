#include <gsys/gsysModelSceneGI.h>

namespace gsys {

ModelSceneGI::CreateArg::CreateArg()
    : mNumViews(1), mLightMapArg(), mEnvObjMgr(nullptr), mSnapshotObjMgr(nullptr),
      mEnvObjSetMgr(nullptr) {}

}  // namespace gsys
