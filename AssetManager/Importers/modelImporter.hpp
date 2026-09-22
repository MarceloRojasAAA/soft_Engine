#ifndef MODEL_IMPORTER_HPP
#define MODEL_IMPORTER_HPP

#include <filesystem>

#include "importedModelData.hpp"


namespace AssetManager
{

class ModelImporter
{

public:

    [[nodiscard]]
    static ImportedModelData Import(
        const std::filesystem::path& path
    );


private:

    [[nodiscard]]
    static std::string toLower(
        std::string value
    );

};

}


#endif
