#include <gsys/gsysModelSharedResource.h>

namespace gsys {

// The values are written by the constructor, so the static lives in .bss like in the original. The
// compiler folds the twelve stores into vector stores, hence the NON_MATCHING note on
// createInstance.
sead::Matrix34f ModelSharedResource::sDefaultMtx;

ModelSharedResource::ModelSharedResource() {
    sDefaultMtx =
        sead::Matrix34f(0.5f, -0.0f, 0.0f, 0.5f, 0.0f, -0.5f, 0.0f, 0.5f, -0.0f, -0.0f, 1.0f, 0.0f);
}

// NON_MATCHING: the macro-generated function is identical apart from the twelve stores that
// initialise the default matrix above, which this compiler folds into vector stores instead of the
// original's scalar stores. The values and the singleton handling are the same.
SEAD_SINGLETON_DISPOSER_IMPL(ModelSharedResource)

}  // namespace gsys
