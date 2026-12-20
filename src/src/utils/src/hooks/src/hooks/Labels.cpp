 //Меньше лишних relayout/аллокаций в меню и игровом UI.
#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <cstring>
#include "../utils/Settings.hpp"

using namespace geode::prelude;

// EXPERIMENTAL (по умолчанию выключено).
// Многие лейблы (счётчики, проценты, таймеры) вызывают setString с тем же текстом
// каждый кадр, а это пересборка спрайтов символов. Если строка не изменилась — пропускаем.
// TODO: проверь имя члена m_sInitialStringUTF8 и сигнатуру setString(char const*, bool)
// в bindings (Geode/cocos/label_nodes/CCLabelBMFont.h и Cocos2d.bro).
// Риск: если другой мод меняет внутреннее состояние лейбла напрямую и рассчитывает на
// принудительный setString с тем же текстом — он перестанет обновляться. Тогда выключи опцию.
class $modify(MoptLabel, CCLabelBMFont) {
    void setString(char const* newString, bool needUpdateLabel) {
        if (mopt::active() &&
            mopt::cfg().labelDedup.load(std::memory_order_relaxed) &&
            newString != nullptr &&
            std::strcmp(m_sInitialStringUTF8.c_str(), newString) == 0) {
            return;
        }
        CCLabelBMFont::setString(newString, needUpdateLabel);
    }
};
