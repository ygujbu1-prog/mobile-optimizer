//Частицы в GD — чисто визуальный эффект и не участвуют в физике/коллизиях/триггерах,
// поэтому их можно безопасно прореживать и не рисовать вне экрана.
#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include "../utils/Settings.hpp"
#include "../utils/FrameGovernor.hpp"

using namespace geode::prelude;

// ---- 1. Лимитер эмиссии --------------------------------------------------
// Не трогаем внутренние массивы частиц: на время одного update() временно
// умножаем emission rate и сразу возвращаем. Ноль аллокаций.
// TODO: проверь, что CCParticleSystem::update(float) есть в bindings для android32/android64
// (bindings/.../Cocos2d.bro). Если нет — хукни CCParticleSystem::addParticle().
class $modify(MoptParticleSystem, CCParticleSystem) {
    void update(float dt) {
        auto& c = mopt::cfg();
        if (!mopt::active() || !c.particleLimiter.load(std::memory_order_relaxed)) {
            CCParticleSystem::update(dt);
            return;
        }

        float const baseRate = this->getEmissionRate();
        float rate = baseRate * mopt::FrameGovernor::get().scale();

        // Жёсткий потолок живых частиц на эмиттер.
        if (this->getParticleCount() >= static_cast<unsigned>(c.maxParticlesPerSystem.load())) {
            rate = 0.f;
        }

        this->setEmissionRate(rate);
        CCParticleSystem::update(dt);
        this->setEmissionRate(baseRate); // обязательно вернуть, иначе настройки уровня "поплывут"
    }
};

// ---- 2. Пропуск draw() для эмиттеров далеко за экраном ---------------------
// Пропускается ТОЛЬКО отрисовка. Симуляция (update) продолжается, поэтому
// при возвращении в кадр частицы выглядят корректно.
// TODO: проверь, что CCParticleSystemQuad::draw() есть в bindings.
class $modify(MoptParticleQuad, CCParticleSystemQuad) {
    bool moptShouldCull() {
        // Для Free-режима частицы живут в мировых координатах и могут быть на экране,
        // даже когда сам эмиттер далеко — такие не трогаем.
        if (this->getPositionType() == kCCPositionTypeFree) return false;

        auto* parent = this->getParent();
        if (!parent || !this->isVisible()) return false;

        CCPoint world = parent->convertToWorldSpace(this->getPosition());
        CCSize win = CCDirector::sharedDirector()->getWinSize();
        float m = static_cast<float>(mopt::cfg().cullMargin.load());

        return world.x < -m || world.x > win.width + m ||
               world.y < -m || world.y > win.height + m;
    }

    void draw() {
        if (mopt::active() &&
            mopt::cfg().particleCulling.load(std::memory_order_relaxed) &&
            this->moptShouldCull()) {
            return;
        }
        CCParticleSystemQuad::draw();
    }
};
