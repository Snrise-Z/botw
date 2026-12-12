#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class IResourceEditorCallback {
public:
    virtual void editorCallback0(void* arg) {}
    virtual void editorCallback1(void* arg) {}
    virtual void getModelFmdbPath(void* arg) {}
    virtual void editorCallback3(void* arg) {}
    virtual void editorCallback4(void* arg) {}
    virtual void editorCallback5(void* arg) {}
    virtual void editorCallback6(void* arg) {}
    virtual void editorCallback7(void* arg) {}
    virtual void editorCallback8(void* arg) {}
    virtual void editorCallback9(void* arg) {}
};

}  // namespace gsys
