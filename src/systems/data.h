//
// Created by lucianle1024 on 12/12/26.
//

#ifndef NEOLSTG_DATA_H
#define NEOLSTG_DATA_H

#include <nlohmann/json.hpp>
#include <string_view>
#include <functional>
#include <string>

using json = nlohmann::json;

namespace DataUtil {
    float Positive(const json& e, std::string_view key);
    int ReadInt(const json& e, std::string_view key);
    int PositiveInt(const json& e, std::string_view key);
    int NonNegativeInt(const json& e, std::string_view key);
}

namespace DataLoader {
    using ApplyFn = std::function<bool(const json&)>;

    // Returns false (and logs) if the file is missing, malformed, or apply throws/returns false.
    bool LoadFile(const std::string& path, std::string_view prefix, const ApplyFn& apply);
}

#endif //NEOLSTG_DATA_H
