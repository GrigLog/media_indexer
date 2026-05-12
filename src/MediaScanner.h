#pragma once

#include "src/MediaFiles.h"

#include <filesystem>


class MediaScanner {
    std::filesystem::path rootPath;

public:
    explicit MediaScanner(std::filesystem::path rootPath);

    MediaFiles scan() const;
};
