#include "src/MediaFiles.h"

#include <nlohmann/json.hpp>
#include "MediaFiles.h"


std::string MediaFiles::serialize() const {
    const nlohmann::json mediaJson{
        {"audio", audio},
        {"video", video},
        {"images", images}
    };

    return mediaJson.dump() + "\n";
}