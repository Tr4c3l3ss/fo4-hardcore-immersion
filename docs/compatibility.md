# Совместимость

## Стек из референсов (если решите добавить их ПОЗЖЕ)

Мод автономен, но набор механик пересекается с референсами. Правила:

| Референс | Конфликт | Решение |
| --- | --- | --- |
| Bodycam - 1st Person View (109072) | Двойная связка камера<-оружие | Включать только один: наш `bBodycamEnabled=0` в ini, либо не ставить референс |
| FP Gunplay Overhaul | Двойная инерция FP-оружия | `bInertiaEnabled=0`, инерцию отдаём ему; BodyCAM и lean остаются нашими |
| Uneducated Shooter | Двойной lean Q/E | `bLeanEnabled=0` |
| Enhanced Movement / Inertia / ZK's Fluid Movement | Движение (slide/dodge/step-up) не трогаем — совместимость полная; Inertia (turn slowdown) дублирует будущую v2-механику | Ставить без ограничений |
| Manual Reload / Sprint Reload / Better Casing Ejection / Put Ur Gun In / Steady Hands / No Automatic Recoil / Easier Crouched Steadying | Не пересекаются (обработка оружия/анимации) | Совместимы |
| TRUE DAMAGE | Двойной ребаланс урона | **Выбрать один**: либо наш csv-баланс, либо TRUE DAMAGE (его patch repository закрывает Munitions-контент). Одновременно — нельзя |
| Munitions | Дубли калибров (наши AMMO vs Munitions) | Не ставить оба в один стак; либо наши калибры, либо Munitions + наш esp без блока калибров (скрипт xEdit: прокомментировать CreateAmmo) |
| Munitions Ballistics / Weapons of Fate Redux | Трассировка/полёт пули не трогаем | Совместимы с нашим блоком калибров при единственном источнике AMMO-форм |
| Better Locational Damage / Whisky's Locational Damage / DirectHit / Deadeye / Helmet Popper | Локационные множители независимы от калибр-урона | Совместимы; из локационных — только ОДИН мод (BLD и Whisky's конфликтуют между собой по правкам BOD2) |
| Live Dismemberment / Dynamic Dismember / Slow Motion Dismemberment | Не пересекаются (визуаль смерти) | Совместимы |
| Cookable Grenade / Grenade Timer Overhaul | Не пересекаются | Совместимы |
| Knockout / Commonwealth Intimidation / Stealthy Takedowns / NPCs Use Items / Adaptive NPC Aim / NPC Accuracy Revised / Chemfluence / VATS Unchained | AI/VATS-домен нами не трогается | Совместимы; VATS Unchained — свой натив, проверить версию F4SE NG |

## Что ломает наш мод

- Другие правки `HUDMenu.swf` (DEF_UI, HUDFramework-виджеты поверх — ок,
  правка того же SWF — нет).
- Моды, меняющие FirstPersonState camera каждый кадр (правые camera-fixed
  фиксы) — координация через ini (отключить наш bodycam/headOffset).

## Порядок загрузки

`HMD_Core.esp` — последним в группе малых esp; ESL-флаг сокращает слоты.
Натив (DLL) в порядок загрузки не влияет.
