#pragma once

#include <filesystem>
#include <string_view>


void writeAtomically(const std::filesystem::path& targetPath, std::string_view content);
