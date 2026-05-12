#include "src/MediaFiles.h"

#include <nlohmann/json.hpp>


std::string serializeMediaFiles(const MediaFiles& files) {
    const nlohmann::json mediaJson{
        {"audio", files.audio},
        {"video", files.video},
        {"images", files.images}
    };

    return mediaJson.dump() + "\n";
}
