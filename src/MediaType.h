#pragma once

#include <filesystem>
#include <optional>
#include <set>


enum class EMediaType {
    Audio,
    Video,
    Image
};

// I wish C++ had proper enum classes like C#
struct MediaTypes { 
    static inline const std::set<std::string> EXT_AUDIO {".mp3", ".wav", ".flac", ".ogg", ".aac", ".m4a"};
    static inline const std::set<std::string> EXT_VIDEO {".mp4", ".mkv", ".avi", ".mov", ".mpg", ".mpeg", ".webm"};
    static inline const std::set<std::string> EXT_IMAGE {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".webp", ".tiff"};
    
    static std::optional<EMediaType> parse(const std::filesystem::path& path);
};
