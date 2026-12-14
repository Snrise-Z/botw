#include <gsys/gsysShaderHolder.h>

#include <common/aglResBinaryShaderArchive.h>
#include <common/aglResShaderArchive.h>
#include <common/aglShaderProgram.h>
#include <resource/seadArchiveRes.h>

#include <gsys/gsysORUtil.h>

namespace gsys {

ShaderHolder::ShaderHolder() = default;

ShaderHolder::~ShaderHolder() = default;

// NON_MATCHING: the compiler keeps the object pointer on the stack around every shader-program
// lookup instead of keeping it live, and lowers the program-name switch to a table of string
// pointers instead of a jump table; every call, load and store is otherwise identical.
void ShaderHolder::initialize(sead::ArchiveRes* archive, sead::Heap* heap1, sead::Heap* heap2) {
    agl::ResBinaryShaderArchive binary_shader_archive;
    {
        sead::FormatFixedSafeString<1024> name("%s.%s", "common",
                                               agl::ResBinaryShaderArchiveData::getExtension());
        binary_shader_archive = archive->getFile(name);
    }

    agl::ResShaderArchive shader_archive;
    {
        sead::FormatFixedSafeString<1024> name("%s.%s", "common",
                                               agl::ResShaderArchiveData::getExtension());
        shader_archive = archive->getFile(name);
    }

    mArchive.createWithOption(binary_shader_archive, shader_archive, 4, heap1);

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("g_buffer"));
        program->createUniformBlock(1, heap1);
        program->setUniformBlockName(0, "GBufferContext");
        program->createSamplerLocation(5, heap1);
        program->setSamplerLocationName(0, "cAlbedo");
        program->setSamplerLocationName(1, "cNormal");
        program->setSamplerLocationName(2, "cMaterialID");
        program->setSamplerLocationName(3, "cEmission");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("g_buffer_depth_mask"));
        program->createUniformBlock(1, heap1);
        program->setUniformBlockName(0, "GBufferContext");
        program->createSamplerLocation(5, heap1);
        program->setSamplerLocationName(0, "cAlbedo");
        program->setSamplerLocationName(1, "cNormal");
        program->setSamplerLocationName(2, "cMaterialID");
        program->setSamplerLocationName(3, "cEmission");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("clear_material_id"));
        program->createUniformBlock(1, heap1);
        program->setUniformBlockName(0, "GBufferContext");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("render_buffer_depth"));
        program->createUniformBlock(1, heap1);
        program->setUniformBlockName(0, "Context");
        program->createSamplerLocation(3, heap1);
        program->setSamplerLocationName(0, "cDepth");
        program->setSamplerLocationName(2, "cHalfNormalizedLinearDepth");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("render_buffer_color"));
        program->createUniformBlock(1, heap1);
        program->setUniformBlockName(0, "Context");
        program->createSamplerLocation(3, heap1);
        program->setSamplerLocationName(1, "cColor");
        program->setSamplerLocationName(0, "cDepth");
        program->setSamplerLocationName(2, "cHalfNormalizedLinearDepth");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("kcol_drawer_color"));
        program->createUniform(1, heap1);
        program->setUniformName(0, "cPVW[0]");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("kcol_drawer_black"));
        program->createUniform(1, heap1);
        program->setUniformName(0, "cPVW[0]");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("ffl_simple"));
        program->createSamplerLocation(0x21, heap1);
        program->createUniformBlock(0xf, heap1);
        program->setSamplerLocationName(0x20, "cTexAlbedo");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("upsampling"));
        program->createSamplerLocation(2, heap1);
        program->setSamplerLocationName(0, "cTextureBase");
        program->setSamplerLocationName(1, "cTextureUpsample");
        program->createUniform(6, heap1);
        program->setUniformName(0, "cParam0");
        program->setUniformName(1, "cParam1");
        program->setUniformName(2, "cParam2");
        program->setUniformName(3, "cParam3");
        program->setUniformName(4, "cLight");
        program->setUniformName(5, "cCombineRatio");
    }

    {
        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex("expansion_color"));
        program->createSamplerLocation(1, heap1);
        program->setSamplerLocationName(0, "cColor");
        program->createUniform(10, heap1);
        program->setUniformName(0, "cInvViewport");
        program->setUniformName(1, "cTexcoordOffset[0]");
        program->setUniformName(2, "cTexcoordOffset[1]");
        program->setUniformName(3, "cTexcoordOffset[2]");
        program->setUniformName(4, "cTexcoordOffset[3]");
        program->setUniformName(5, "cTexcoordOffset[4]");
        program->setUniformName(6, "cTexcoordOffset[5]");
        program->setUniformName(7, "cTexcoordOffset[6]");
        program->setUniformName(8, "cTexcoordOffset[7]");
        program->setUniformName(9, "cTexcoordOffset[8]");
    }

    for (s32 i = 0; i < 4; i++) {
        const char* program_name;
        switch (i) {
        default:
            program_name = "sh_vs_quad";
            break;
        case 1:
            program_name = "sh_ps_quad";
            break;
        case 2:
            program_name = "probe_color";
            break;
        case 3:
            program_name = "voxel_color";
            break;
        }

        agl::ShaderProgram* program =
            mArchive.getShaderProgram(mArchive.searchShaderProgramIndex(program_name));
        program->createUniformBlock(3, heap1);
        program->setUniformBlockName(0, "Camera");
        if (i < 2) {
            program->setUniformBlockName(1, "ProbeWorldPosScale");
            program->setUniformBlockName(2, "ProbeSH");
        } else if (i == 2) {
            program->setUniformBlockName(1, "ProbeWorldPosScale");
            program->setUniformBlockName(2, "ProbeAttribute");
        } else {
            program->setUniformBlockName(1, "VoxelWorldPosSize");
            program->setUniformBlockName(2, "VoxelAttribute");
        }
    }

    mArchive.setUp();

    ORUtil::setNodeMeta(this, ORUtil::Category::Detail, ORUtil::Attribute::Folder, heap2);
}

SEAD_SINGLETON_DISPOSER_IMPL(ShaderHolder)

}  // namespace gsys
