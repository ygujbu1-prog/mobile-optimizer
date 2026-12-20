#include "Settings.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace mopt {

Config& cfg() {
    static Config c;
    return c;
}

// Читаем значение один раз и подписываемся на изменения.
// TODO: проверь сигнатуру listenForSettingChanges в установленной версии Geode SDK
// (Geode/loader/SettingV3.hpp). В некоторых версиях шаблонный параметр —
// тип значения (bool/int64_t/double), в новых может быть тип настройки (BoolSetting...).
template <class T>
static void bind(char const* key, std::atomic<T>& target) {
    target.store(Mod::get()->getSettingValue<T>(key));
    listenForSettingChanges<T>(key, [&target](T v) {
        target.store(v);
    });
}

void initConfig() {
    auto& c = cfg();
    bind<bool>("safe-mode", c.safeMode);
    bind<bool>("particle-limiter", c.particleLimiter);
    bind<bool>("particle-culling", c.particleCulling);
    bind<bool>("label-dedup", c.labelDedup);
    bind<bool>("trim-on-background", c.trimOnBackground);
    bind<bool>("trim-on-level-exit", c.trimOnLevelExit);
    bind<int64_t>("target-fps", c.targetFps);
    bind<int64_t>("max-particles-per-system", c.maxParticlesPerSystem);
    bind<int64_t>("cull-margin", c.cullMargin);
    bind<double>("min-particle-scale", c.minParticleScale);
}

} // namespace mopt
