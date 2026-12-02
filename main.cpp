#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>

using namespace geode::prelude;

// Turns the text from the settings box into a 32-bit seed.
// Accepts 0 to 4294967295, and also negative numbers down to -2147483648
// (that is the same seed written the "signed" way).
static std::optional<uint32_t> parseSeed(std::string text) {
    text.erase(
        std::remove_if(text.begin(), text.end(), [](unsigned char c) { return std::isspace(c); }),
        text.end()
    );
    if (text.empty()) return std::nullopt;

    try {
        size_t used = 0;
        long long value = std::stoll(text, &used);
        if (used != text.size()) return std::nullopt;
        if (value < -2147483648LL || value > 4294967295LL) return std::nullopt;
        return static_cast<uint32_t>(value);
    } catch (...) {
        return std::nullopt;
    }
}

class $modify(SeedPlayLayer, PlayLayer) {
    void resetLevel() {
        // Let the game start the attempt (it picks its own random seed here)...
        PlayLayer::resetLevel();

        if (!Mod::get()->getSettingValue<bool>("enabled")) return;

        auto seed = parseSeed(Mod::get()->getSettingValue<std::string>("seed"));
        if (!seed) {
            log::warn("Seed Setter: the seed in settings is not a valid number");
            return;
        }

        // ...then overwrite it with ours before any random trigger can roll.
        m_recordSeed = static_cast<decltype(m_recordSeed)>(*seed);
        log::info("Seed Setter: seed set to {}", *seed);
    }
};
