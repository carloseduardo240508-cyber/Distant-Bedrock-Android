#include "mod/Config.h"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace {

bool writeJson(
    const std::filesystem::path& path,
    const nlohmann::json& value
) {
    std::ofstream file(path);

    if (!file) {
        std::cerr << "Failed to open: " << path << '\n';
        return false;
    }

    file << value.dump(4) << '\n';

    return static_cast<bool>(file);
}

}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: config_generator <output_directory>\n";
        return 2;
    }

    const std::filesystem::path outputDir = argv[1];

    std::error_code ec;
    std::filesystem::create_directories(outputDir, ec);

    if (ec) {
        std::cerr << "Failed to create output directory: "
                  << ec.message() << '\n';
        return 1;
    }

    if (!writeJson(
        outputDir / "config.json",
        distant_bedrock::makeDefaultConfigJson()
    )) {
        return 1;
    }

    if (!writeJson(
        outputDir / "config.schema.json",
        distant_bedrock::makeConfigSchemaJson()
    )) {
        return 1;
    }

    return 0;
}
