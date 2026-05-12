#include "src/MediaScanner.h"

#include <algorithm>
#include <cctype>
#include <utility>


MediaScanner::MediaScanner(std::filesystem::path rootPath)
    : rootPath(std::move(rootPath)) {
}

MediaFiles MediaScanner::scan() {
    MediaFiles files;
    std::error_code error;
    const auto options = std::filesystem::directory_options::skip_permission_denied;

    for (std::filesystem::recursive_directory_iterator iterator(rootPath, options, error), end; iterator != end;) {
        if (error) {
            error.clear();
            iterator.increment(error);
            continue;
        }
        const auto& entry = *iterator;
        bool bFile = entry.is_regular_file(error);
        if (error) {
            error.clear();
            iterator.increment(error);
            continue;
        }
        std::optional<EMediaType> mediaType = MediaTypes::parse(entry.path());
        if (bFile && mediaType) {
            std::string relativePath = getRelativePath(entry.path());
            switch(*mediaType) {
                case EMediaType::Audio:
                    files.audio.push_back(std::move(relativePath));
                    break;
                case EMediaType::Video:
                    files.video.push_back(std::move(relativePath));
                    break;
                case EMediaType::Image:
                    files.images.push_back(std::move(relativePath));
                    break;
            }
        }
        iterator.increment(error);
    }

    sortResults(files);
    return files;
}

std::string MediaScanner::getRelativePath(const std::filesystem::path& path) const{
    std::error_code error;
    std::filesystem::path relativePath = std::filesystem::relative(path, rootPath, error);
    if (error)
        return path.filename().generic_string();

    return relativePath.generic_string();
}

void MediaScanner::sortResults(MediaFiles& files) {
    std::ranges::sort(files.audio);
    std::ranges::sort(files.video);
    std::ranges::sort(files.images);
}
