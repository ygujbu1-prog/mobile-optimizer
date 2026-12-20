#pragma once
// Менеджер настроек. Хуки вызываются каждый кадр, поэтому значения кэшируются
// в atomic-переменных и обновляются через listenForSettingChanges —
// никаких поисков по map и аллокаций в горячем пути.
#include <atomic>
#include <cstdint>

namespace mopt {

struct Config {
    std::atomic_bool safeMode{false};
    std::atomic_bool particleLimiter{true};
    std::atomic_bool particleCulling{true};
    std::atomic_bool labelDedup{false};
    std::atomic_bool trimOnBackground{true};
    std::atomic_bool trimOnLevelExit{true};

    std::atomic<int64_t> targetFps{60};
    std::atomic<int64_t> maxParticlesPerSystem{200};
    std::atomic<int64_t> cullMargin{300};
    std::atomic<double>  minParticleScale{0.25};
};

Config& cfg();
void initConfig();

// true, если мод разрешено применять оптимизации (Safe Mode выключен).
inline bool active() { return !cfg().safeMode.load(std::memory_order_relaxed); }

} // namespace mopt
