 #Mobile Optimizer (Geode, Android)

## План
| Модуль | Что делает | Файл |
|---|---|---|
| Particle Limiter | Адаптивно снижает эмиссию частиц при росте frame time + потолок на эмиттер | hooks/ParticleHooks.cpp |
| Particle Culling | Не рисует эмиттеры далеко за экраном (симуляция идёт) | hooks/ParticleHooks.cpp |
| Label Dedup (exp.) | Игнорирует setString с тем же текстом | hooks/UIHooks.cpp |
| Texture Trim | removeUnusedTextures при сворачивании и после выхода из уровня | hooks/MemoryHooks.cpp |
| Safe Mode | Рантайм-выключатель всех оптимизаций | utils/Settings.* |

Сознательно НЕ делается: правка физики/хитбоксов/триггеров, культинг игровых объектов (GD уже
делает свой, а ошибка ломает триггеры), патчи памяти по адресам, FPS-bypass, подмена аудио-пайплайна
(нет проверенного безопасного API).

## Риски (Android)
1. Адреса/сигнатуры: все хуки на классах cocos2d и AppDelegate помечены TODO — проверь их в
   `geode-sdk/bindings` для android32 и android64. Нет записи — хук не соберётся/не применится.
2. Culling: у эмиттеров с большим радиусом разлёта возможен "pop-in" у края — увеличь Culling Margin.
3. Limiter: если телефон намеренно ограничен 30 FPS, поставь Target FPS = 30, иначе частицы будут
   всегда на минимуме.
4. removeUnusedTextures при сворачивании: после возврата возможна короткая подгрузка текстур.
5. Label Dedup может конфликтовать с модами, правящими лейблы напрямую — поэтому выключено по умолчанию.
6. Конфликты: другие моды, хукающие CCParticleSystem::update / CCLabelBMFont::setString,
   исполняются в цепочке Geode; при странностях включи Safe Mode и отключай опции по одной.

## Сборка локально
```
geode sdk install            # один раз
geode sdk install-binaries   # бинарники нужной платформы
geode build -p android64     # затем -p android32
```
Нужны Android NDK (переменная ANDROID_NDK_HOME / см. `geode doctor`) и CMake ≥ 3.21.
Установка: скопируй `.geode` в
`/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`.

## Сборка через GitHub Actions
Запушь репозиторий — `.github/workflows/build.yml` соберёт Android32+Android64 и объединит в один
`.geode` (артефакт "Build Output").

## Чек-лист тестирования на телефоне
- [ ] Мод грузится, настройки видны, Safe Mode переключается без перезапуска
- [ ] Меню: нет лагов, лейблы/кнопки обновляются, тач работает
- [ ] Обычный уровень: физика и прохождение идентичны с модом и без (Safe Mode)
- [ ] Тяжёлый уровень с частицами: сравнить FPS/frame time с модом и в Safe Mode
- [ ] Края экрана: частицы не "выскакивают" (иначе увеличить Culling Margin)
- [ ] Свернуть игру на 1–2 мин и вернуться: нет чёрных текстур/вылета
- [ ] Выйти из уровня, зайти в другой: нет вылета, текстуры подгружаются
- [ ] Прогон 15–20 мин: нет роста температуры/памяти (adb shell dumpsys meminfo com.geode.launcher)
- [ ] Совместимость: запуск вместе с 2–3 популярными модами
- [ ] Проверка на android32 и android64
