 //Работа с памятью: на Android система убивает процесс в фоне, если он раздут.
// Освобождаем только НЕИСПОЛЬЗУЕМЫЕ текстуры (retainCount == 1) — это штатный механизм cocos2d,
// те, что держат спрайты/фреймы/батчи, не удаляются.
#include <Geode/Geode.hpp>
#include <Geode/modify/AppDelegate.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <atomic>
#include <chrono>
#include <thread>
#include "../utils/Settings.hpp"

using namespace geode::prelude;

// TODO: проверь наличие AppDelegate::applicationDidEnterBackground в bindings Android.
// Если метода нет — используй хук GJBaseGameLayer/PauseLayer или Loader-события.
class $modify(MoptAppDelegate, AppDelegate) {
    void applicationDidEnterBackground() {
        AppDelegate::applicationDidEnterBackground();
        if (!mopt::active() || !mopt::cfg().trimOnBackground.load()) return;
        // Освобождение GL-текстур не блокирует игру: удаляются только неиспользуемые.
        CCTextureCache::sharedTextureCache()->removeUnusedTextures();
    }
};

class $modify(MoptPlayLayer, PlayLayer) {
    void onQuit() {
        PlayLayer::onQuit();
        if (!mopt::active() || !mopt::cfg().trimOnLevelExit.load()) return;

        // Сцена уровня освобождается только после перехода — чистим с задержкой,
        // иначе текстуры ещё удерживаются и ничего не освободится.
        static std::atomic_bool pending{false};
        if (pending.exchange(true)) return;

        std::thread([] {
            std::this_thread::sleep_for(std::chrono::milliseconds(1500));
            Loader::get()->queueInMainThread([] { // все GL-операции — только в главном потоке
                pending = false;
                if (PlayLayer::get()) return;     // игрок уже зашёл в новый уровень
                CCTextureCache::sharedTextureCache()->removeUnusedTextures();
            });
        }).detach();
    }
};
