#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {
class ResShaderProgram;
}

namespace gsys {

class G3dResShaderProgramEx;

class ModelShaderProgram {
public:
    ModelShaderProgram();
    ~ModelShaderProgram();

    void clear();
    void set(const nn::g3d::ResShaderProgram* res, G3dResShaderProgramEx* shader_program);
    void copyTo(ModelShaderProgram* other) const;

    /// The shader program resource the object is bound to, or null if none is bound.
    const nn::g3d::ResShaderProgram* getResShaderProgram() const { return mResShaderProgram; }
    /// The extended shader program of the resource, or null if it has not been created yet.
    G3dResShaderProgramEx* getShaderProgram() const { return mShaderProgram; }

private:
    const nn::g3d::ResShaderProgram* mResShaderProgram;  // 0x0
    G3dResShaderProgramEx* mShaderProgram;               // 0x8
};

}  // namespace gsys
