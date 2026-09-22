#ifndef LOAD_SEQUENCE_H
#define LOAD_SEQUENCE_H

#include <filesystem>
#include <memory>
#include <vector>


class Model;


namespace AssetManager
{

class LoadSequence
{

public:

    // ========================================================
    // Find and load every supported model under modelsRoot
    // ========================================================

    [[nodiscard]]
    static std::vector<std::unique_ptr<Model>>
    loadModels(
        const std::filesystem::path& modelsRoot
    );

};

} // namespace AssetManager

#endif
