#include "MediaType.h"

#include <algorithm>


std::optional<EMediaType> MediaTypes::parse(const std::filesystem::path &path) {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), 
        [](unsigned char c){ return std::tolower(c); }
    ); //casting to unsigned char is MANDATORY

    //calculating std::map<std::string, EMediaType> once would be more efficient but also more bothersome
    if (EXT_AUDIO.contains(ext))
        return EMediaType::Audio;
    if (EXT_VIDEO.contains(ext))
        return EMediaType::Video;
    if (EXT_IMAGE.contains(ext))
        return EMediaType::Image;
    return std::nullopt;
}