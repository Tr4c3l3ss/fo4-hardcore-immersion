# Hardcore Immersion Suite (HMD) — Fallout 4 Next-Gen

Единый автономный мод, консолидирующий лучшие механики популярных
иммерсивных оверхаулов в один оптимизированный плагин. Не требует других
модов: всё, что вошло в v1, реализовано с нуля по мотивам референсов.

> Целевая платформа: **Fallout 4 NG (1.10.980+), F4SE 0.7.x**, все DLC.
> На old-gen (1.10.163) DLL сознательно отказывается загружаться.

## Что вошло в v1 (и откуда взяты идеи)

| Модуль | Референс | Что взято | Что сделано иначе |
| --- | --- | --- | --- |
| BodyCAM-камера | Bodycam - 1st Person View (nexus 109072) | «оружие ведёт — камера догоняет», free-aim | Своё: порог+lerp с dt-независимым сглаживанием, всё в ini |
| Камера на голове | — | подъём камеры к глазам | `fHeadOffsetZ` поверх ванильной позы, без правки скелетов |
| Наклоны Q/E | Uneducated Shooter | lean по Q/E | **Капсула не двигается** — ноль проблем с физикой/хитбоксами |
| Инерция оружия | FP Gunplay Overhaul, Inertia | «оружие отстаёт» при повороте | Пружина stiffness/damping, только локальная нода, анимации не тронуты |
| Урон от калибра | TRUE DAMAGE | базовый урон = «механика ствола», калибр несёт урон | Таблица `HMD_AmmoTable.csv` + автоматизация в xEdit |
| Новые калибры | Munitions | набор боеприпасов (9x19, 5.56x45, 7.62x39; .308→7.62x51) | Автономные AMMO-формы + keyword'ы, без зависимости от Munitions |
| Диегетический HUD | — | состояние на экране: кровь/скорость/усталость | Виньетка через MGEF(ИMAD)-спеллы, HUD-мост через натив, различие ПБ по моделям |

**Сознательно НЕ вошло** (чтобы не ломать механики и не плодить конфликтов):
движение (slide/dodge — Enhanced Movement, ZK), дисмембрмент, AI-оверхаулы
(NPC accuracy, chems, takedowns), VATS-переработка, гранаты. Это отдельные
домены; их включение в один esp = формула урона из спагетти и previs-поломки.
Часть запланирована на v2 (см. roadmap ниже).

## Состав репозитория

```
native/          F4SE-плагин (C++17/23, CommonLibF4 NG)
  src/camera.cpp   BodyCAM + подъём камеры
  src/lean.cpp     Q/E наклоны
  src/inertia.cpp  инерция FP-оружия
  src/hal_fo4.cpp  ВСЕ точки контакта с движком ([verify] — см. «Сборка»)
scripts/         Papyrus: HMD_MainQuest, HMD_PlayerHUD, HMD_F4SE, HMD_Uninstall
data/            HMD_F4SE.ini (твики) + HMD_AmmoTable.csv (баланс калибров)
tools/xedit/     автоматизация генерации калибров для xEdit
docs/            гайды: CK-сборка esp, HUD-SWF, совместимость, тест-план
.github/         CI: сборка DLL на windows-latest (артефакт в Actions)
```

## Установка (после сборки)

1. Взять `HMD_F4SE.dll` из артефакта CI (Actions -> Build -> artifact) или
   собрать локально (`cmake -B build -A x64 native && cmake --build build --config Release`).
2. Папка мода в MO2:
   ```
   Data/
     F4SE/Plugins/HMD_F4SE.dll
     F4SE/HMD_F4SE.ini
     Scripts/HMD_MainQuest.pex, HMD_PlayerHUD.pex, HMD_F4SE.pex, HMD_Uninstall.pex
     HMD_Core.esp
   ```
3. Собрать `HMD_Core.esp` по docs/ck-build-guide.md (записи квеста, спеллов,
   keyword'ов) либо прогнать tools/xedit/HMD_GenerateCalibers.pas.
4. Порядок загрузки: `HMD_Core.esp` в конце группы малых плагинов (ESL-флаг желателен).

## Сборка DLL

Первая CI-сборка — валидация API: все контакты с движком изолированы в
`native/src/hal_fo4.cpp`, каждая сомнительная сигнатура помечена `[verify]`.
Если CI ругается на имя метода CommonLibF4 — правка точечная, математика
(BodyCAM lerp, пружина, lean) не меняется. После успешного прогона артефакт
`HMD_F4SE-dll` содержит готовую DLL.

## Безопасность сохранений

- Единственное персистентное изменение в сейве — надетые ability-спеллы
  (MGEF). AV (`SpeedMult`) скрипты не трогают никогда.
- Откат: `startquest HMD_Uninstall` -> снимает спеллы, гасит натив, останавливает
  квест -> сохранить -> снять esp. Процедура в docs/testing-plan.md.

## Roadmap v2 (обсуждаемо, по приоритету)

1. Инерция взгляда от веса инвентаря (hook look-input, без правки sensitivity AV).
2. Локационные множители по калибрам (entry points от keyword'ов AMMO).
3. MCM-панель (Mod Configuration Menu) вместо правки ini.
4. Кастомный виджет HUD (SWF-шаблон) как замена правке ванильного HUDMenu.

## Лицензия

MIT — см. LICENSE. Имена референс-модов упомянуты как источники идей;
код не копирует их реализацию.
