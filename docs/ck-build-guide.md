# Сборка HMD_Core.esp в Creation Kit (пошагово)

Цель: собрать esp с квестом-контейнером, ability-спеллами ранений, keyword'ами
ПБ и калибрами. Все числовые значения — из `data/HMD_AmmoTable.csv` (единый
источник правды: поменяли в CSV — поменяли в CK).

> Все editorID ниже — новые, с префиксом HMD_, конфликтов с ванилью нет.

## 0. Подготовка

- CK NG + F4SE NG, распакованные ванильные архивы (Materials/Textures для HUD-моделей не нужны).
- Создать плагин `HMD_Core.esp`, добавить мастера: Fallout4.esm + DLC (DLCRobot, DLCworkshop01, DLCCoast, DLCNukaWorld).
- Пометить ESL-флагом (при большом числе новых записей — оставить esp).

## 1. Квест-контейнер

| Форма | editorID | Параметры |
| --- | --- | --- |
| Quest | `HMD_Main` | Start Game Enabled = **да**; Hidden from Local Map; не «Run Once» |
| ReferenceAlias | `HMD_AliasPlayer` | Forced Reference: PlayerRef; Scripts: `HMD_MainQuest` (квест) + `HMD_PlayerHUD` (алиас) |

На квесте заполнить свойства скриптов:
- `HMD_MainQuest.AliasPlayer` -> `HMD_AliasPlayer`.
- `HMD_PlayerHUD`: `SpellInjuryLight/Medium/Severe` -> спеллы из §2;
  `KW_PAFrame` -> keyword §3; `PAModelKeywords` -> FormList §3; `SleepNeed` -> ванильный `SleepNeed` AV.

## 2. Спеллы ранений (виньетка + скорость)

Три ability (Constant Effect, Able to Absorb/Healing нет — только эффекты):

| editorID | Порог HP (логика в скрипте) | MGEF-состав |
| --- | --- | --- |
| `HMD_AB_InjuryLight` | <= 70% | MGEF `HMD_MGEF_BloodLight` (Archetype: **Apply Imod**, IMAD ванильная «лёгкая кровь»), MGEF `HMD_MGEF_SpeedLight` (Archetype: **Value Mod** -> `SpeedMult`, magnitude **-10%**, Run On: Target) |
| `HMD_AB_InjuryMedium` | <= 45% | `HMD_MGEF_BloodMedium` (IMAD средняя), `HMD_MGEF_SpeedMedium` (SpeedMult **-12%**, суммарно -22%) |
| `HMD_AB_InjurySevere` | <= 20% | `HMD_MGEF_BloodHeavy` (IMAD тяжёлая), `HMD_MGEF_SpeedSevere` (SpeedMult **-13%**, суммарно -35%) |

Почему спеллы, а не SetValue(SpeedMult): скорость через AV персистентна в
сейве — правки «навес/снятие» ability откатываются снятием спелла, и
`HMD_Uninstall` гарантирует чистый откат.

## 3. Определение ПБ и моделей

- Keyword `HMD_KW_PAFrame` навесить на ванильную `PowerArmorFrame` (и на рамы DLC, если есть отдельные формы).
- Keyword'ы моделей: `HMD_KW_PA_T45`, `HMD_KW_PA_T51`, `HMD_KW_PA_T60`, `HMD_KW_PA_X01`, `HMD_KW_PA_Raider`, `HMD_KW_PA_Excavator` — навесить на соответствующие рамы (Frame forms по моделям).
- FormList `HMD_FL_PAModelKeywords` — перечислить keyword'ы в том порядке, который станет индексом модели в SWF (1-based; порядок = порядок в списке).

## 4. Калибры (AMMO)

Три новых формы (значения из CSV):

| editorID | FULL | Damage | Weight | Value | KWDA |
| --- | --- | --- | --- | --- | --- |
| `HMD_Ammo9x19` | 9x19mm Parabellum | 16 | 0.015 | 2 | `HMD_KW_Ammo9x19` |
| `HMD_Ammo556x45` | 5.56x45mm NATO | 24 | 0.012 | 3 | `HMD_KW_Ammo556x45` |
| `HMD_Ammo762x39` | 7.62x39mm M43 | 27 | 0.016 | 4 | `HMD_KW_Ammo762x39` |

Ванильные правки (в том же esp как переопределения):

| AMMO | Damage | Примечание |
| --- | --- | --- |
| .38 Round | 12 | |
| .45 Round | 20 | |
| 10mm Round | 18 | |
| .44 Round | 26 | |
| .308 Round | 32 | FULL переименовать в «7.62x51mm NATO» |
| .50 Caliber | 45 | оставить только тяжёлым ресиверам |

Переназначение калибров WEAP (проверьте editorID своей локали):

| WEAP | Новый AMMO |
| --- | --- |
| Assault Rifle | `HMD_Ammo556x45` |
| Handmade Rifle | `HMD_Ammo762x39` |
| Submachine Gun | `HMD_Ammo9x19` |

Базовый урон WEAP: пистолеты 4, винтовки 5, ПП 3, труба 3, дробовики 6
(урон несёт калибр; тело ствола — только «механика»).

## 5. Крафт и LL

- COBJ на химической станции: по рецепту на каждый новый калибр (сталь/свинец/медь, выход 10-15 патронов) — keyword станции `WorkbenchChemLab`.
- Leveled lists: инъекция LL-саблистов боеприпасов вендоров/лута (3-5% новых калибров на старте игры, больше после Unlikely Valentine — хардкор-дефицит).

## 6. Квест отката

- Quest `HMD_Uninstall`, Start Game Enabled = **нет**, скрипт `HMD_Uninstall`,
  свойства: спеллы §2, `MainQuest` -> `HMD_Main`. Запуск из консоли:
  `startquest HMD_Uninstall`.

## Проверка после сборки

`HMD_Main` стартует с игрой: консоль `showquestvars HMD_Main` / лог F4SE.
Далее — docs/testing-plan.md.
