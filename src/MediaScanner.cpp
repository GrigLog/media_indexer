#include "src/MediaScanner.h"

#include <algorithm>
#include <cctype>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>


enum class EMediaType {
    Audio,
    Video,
    Image
};

static std::string toLowerAscii(std::string_view value) {
    std::string result;
    result.reserve(value.size());

    for(const auto symbol : value)
        result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(symbol))));

    return result;
}

static bool contains(std::string_view extension, const std::initializer_list<std::string_view>& extensions) {
    return std::ranges::find(extensions, extension) != extensions.end();
}

static std::optional<EMediaType> detectMediaType(const std::filesystem::path& path) {
    const auto extension = toLowerAscii(path.extension().string());

    if(contains(extension, {".mp3", ".wav", ".flac", ".ogg", ".aac", ".m4a"}))
        return EMediaType::Audio;

    if(contains(extension, {".mp4", ".mkv", ".avi", ".mov", ".mpg", ".mpeg", ".webm"}))
        return EMediaType::Video;

    if(contains(extension, {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".webp", ".tiff"}))
        return EMediaType::Image;

    return std::nullopt;
}

static std::string makeRelativeGenericPath(const std::filesystem::path& path, const std::filesystem::path& rootPath) {
    std::error_code error;
    const auto relativePath = std::filesystem::relative(path, rootPath, error);

    if(error)
        return path.filename().generic_string();

    return relativePath.generic_string();
}

static void sortResults(MediaFiles& files) {
    std::ranges::sort(files.audio);
    std::ranges::sort(files.video);
    std::ranges::sort(files.images);
}

MediaScanner::MediaScanner(std::filesystem::path rootPath)
    : rootPath(std::move(rootPath)) {
}

MediaFiles MediaScanner::scan() const {
    MediaFiles files;
    std::error_code error;
    const auto options = std::filesystem::directory_options::skip_permission_denied;

    for(std::filesystem::recursive_directory_iterator iterator(rootPath, options, error), end; iterator != end;) {
        if(error) {
            error.clear();
            iterator.increment(error);
            continue;
        }

        const auto& entry = *iterator;
        const auto mediaType = detectMediaType(entry.path());

        if(mediaType && entry.is_regular_file(error) && !error) {
            auto relativePath = makeRelativeGenericPath(entry.path(), rootPath);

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

        error.clear();
        iterator.increment(error);
    }

    sortResults(files);
    return files;
}
