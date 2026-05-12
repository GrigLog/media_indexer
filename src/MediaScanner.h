#pragma once

#include <filesystem>
#include <initializer_list>
#include <optional>
#include <set>
#include <string>
#include <string_view>

#include "src/MediaType.h"
#include "src/MediaFiles.h"


//TODO: add some kind of caching? But task specification didn't mention optimization at all...
class MediaScanner {
    const std::filesystem::path rootPath;

public:
    explicit MediaScanner(std::filesystem::path rootPath);
    MediaFiles scan();

protected:
    std::string getRelativePath(const std::filesystem::path& path) const;
    void sortResults(MediaFiles& files);
};
