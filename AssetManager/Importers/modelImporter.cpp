#include "modelImporter.hpp"

#include "fbxImporter.hpp"
#include "objImporter.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>


namespace AssetManager
{

ImportedModelData ModelImporter::Import(
    const std::filesystem::path& path
)
{
    const std::string extension =
        toLower(
            path.extension().string()
        );


    // ========================================================
    // FBX
    // ========================================================

    if (
        extension == ".fbx"
    )
    {
        std::cout
            << "MODEL_IMPORTER::USING_FBX_IMPORTER"
            << std::endl;


        return FBXImporter::Import(
            path
        );
    }


    // ========================================================
    // OBJ
    // ========================================================

    if (
        extension == ".obj"
    )
    {
        std::cout
            << "MODEL_IMPORTER::USING_OBJ_IMPORTER"
            << std::endl;


        return OBJImporter::Import(
            path
        );
    }


    // ========================================================
    // Unsupported
    // ========================================================

    std::cerr
        << "ERROR::MODEL_IMPORTER::UNSUPPORTED_FORMAT: "
        << extension
        << std::endl;


    return {};
}


// ============================================================
// Lowercase helper
// ============================================================

std::string ModelImporter::toLower(
    std::string value
)
{
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),

        [](unsigned char character)
        {
            return static_cast<char>(
                std::tolower(
                    character
                )
            );
        }
    );


    return value;
}

}
