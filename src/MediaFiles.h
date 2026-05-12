#pragma once

#include <string>
#include <vector>

struct MediaFiles {
    std::vector<std::string> audio;
    std::vector<std::string> video;
    std::vector<std::string> images;
};

std::string serializeMediaFiles(const MediaFiles& files);
