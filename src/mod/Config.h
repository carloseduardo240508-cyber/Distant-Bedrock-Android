#pragma once

#include <string>
#include <string_view>
#include <pl/Config.hpp>

namespace distant_bedrock {

struct ModConfig {
    int version = 1;
    bool enabled = true;
    std::string message = "Distant Bedrock initialized successfully";
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

}

template <>
struct pl::config::Schema<distant_bedrock::ModConfig> {
    static constexpr std::string_view title = "Distant Bedrock Config";
    static constexpr std::string_view description = "Configuration for Distant Bedrock.";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version") {
            return {.title = "Version", .readOnly = true};
        }

        if (name == "enabled") {
            return {
                .title = "Enabled",
                .description = "Enables or disables Distant Bedrock."
            };
        }

        if (name == "message") {
            return {
                .title = "Message",
                .description = "Initialization message."
            };
        }

        return {};
    }
};
