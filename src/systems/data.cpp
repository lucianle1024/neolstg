//
// Created by lucianle1024 on 12/12/26.
//

#include "data.h"
#include <stdexcept>
#include <string>
#include <fstream>
#include <iostream>

namespace DataUtil {
    float Positive(const json& e, std::string_view key) {
        const float v = e.at(std::string(key)).get<float>();
        if (v <= 0.0f) throw std::runtime_error(std::string(key) + " must be positive");
        return v;
    }

    int ReadInt(const json& e, std::string_view key) {
        const auto& v = e.at(std::string(key));
        if (!v.is_number_integer()) {
            throw std::runtime_error(std::string(key) + " must be an integer");
        }
        return v.get<int>();
    }

    int PositiveInt(const json& e, std::string_view key) {
        const int v = ReadInt(e, key);
        if (v <= 0) throw std::runtime_error(std::string(key) + " must be positive");
        return v;
    }

    int NonNegativeInt(const json& e, std::string_view key) {
        const int v = ReadInt(e, key);
        if (v < 0) throw std::runtime_error(std::string(key) + " must be 0 or more");
        return v;
    }
}

namespace DataLoader {
    bool LoadFile(const std::string& path, std::string_view prefix, const ApplyFn& apply) {
        std::ifstream stream(path);
        if (!stream.is_open()) {
            std::cerr << "[" << prefix << "] Cannot open " << path << "\n";
            return false;
        }

        try {
            return apply(json::parse(stream));
        }
        catch (const std::exception& e) {
            std::cerr << "[" << prefix << "] " << path << ": " << e.what() << "\n";
            return false;
        }
    }
}