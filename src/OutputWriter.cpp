#include "src/OutputWriter.h"

#include <fstream>
#include <stdexcept>


void writeAtomically(const std::filesystem::path& targetPath, std::string_view content) {
    auto temporaryPath = targetPath;
    temporaryPath += ".tmp";

    {
        std::ofstream output(temporaryPath, std::ios::binary | std::ios::trunc);

        if(!output)
            throw std::runtime_error("failed to open temporary output file: " + temporaryPath.string());

        output << content;

        if(!output)
            throw std::runtime_error("failed to write temporary output file: " + temporaryPath.string());
    }

    std::error_code error;
    std::filesystem::rename(temporaryPath, targetPath, error);

    if(error)
        throw std::runtime_error("failed to replace output file: " + error.message());
}
