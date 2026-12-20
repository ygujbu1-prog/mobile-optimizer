//Mobile Optimizer — точка входа.
// Вся логика разнесена по src/hooks/* (хуки) и src/utils/* (настройки, мониторинг кадра).
#include <Geode/Geode.hpp>
#include "utils/Settings.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    mopt::initConfig();
    log::info("Mobile Optimizer loaded (safe mode: {})", mopt::cfg().safeMode.load());
}
