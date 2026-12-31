#include "mod/MyMod.h"

#include <filesystem>
#include <pl/Mod.hpp>

namespace distant_bedrock {

DistantBedrockMod& DistantBedrockMod::instance() {
    static DistantBedrockMod instance;
    return instance;
}

DistantBedrockMod::DistantBedrockMod()
    : mSelf(*ll::mod::NativeMod::current()) {}

bool DistantBedrockMod::load() {
    auto& self = getSelf();

    self.getLogger().debug("Loading Distant Bedrock...");

    std::error_code ec;

    std::filesystem::create_directories(self.getDataDir(), ec);

    if (ec) {
        self.getLogger().error("Failed to create data directory: {}", ec.message());
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);

    if (ec) {
        self.getLogger().error("Failed to create config directory: {}", ec.message());
        return false;
    }

    mConfigFile.emplace();

    if (!mConfigFile->load()) {
        self.getLogger().error("Failed to load configuration.");
        return false;
    }

    mConfig = mConfigFile->value();

    self.getLogger().info(
        "Distant Bedrock loaded from {}",
        self.getModDir().string()
    );

    return true;
}

bool DistantBedrockMod::enable() {
    auto& self = getSelf();

    self.getLogger().debug("Enabling Distant Bedrock...");

    if (!mConfig.enabled) {
        self.getLogger().info("Distant Bedrock is disabled by config.");
        return true;
    }

    self.getLogger().info("Configuration loaded successfully.");

    return true;
}

bool DistantBedrockMod::disable() {
    getSelf().getLogger().debug("Disabling Distant Bedrock...");
    return true;
}

bool DistantBedrockMod::unload() {
    getSelf().getLogger().debug("Unloading Distant Bedrock...");
    mConfigFile.reset();
    return true;
}

}
