Scriptname HMD_F4SE Native Hidden
{Нативные функции DLL HMD_F4SE.dll (F4SE NG). Регистрация — в papyrus.cpp.
Все функции Global — вызывать как HMD_F4SE.GetVersion() и т.п.}

; Версия DLL (для проверки соответствия при обновлениях)
Int Function GetVersion() Global Native

; Перечитать Data/F4SE/HMD_F4SE.ini без перезапуска игры
Function ReloadSettings() Global Native

; Передать состояние HUD (вызывает HMD_PlayerHUD.psc по таймеру):
;   inPA      — игрок в силовой броне
;   paModel   — индекс модели ПБ (по FormList keyword'ов), 0 = неизвестна
;   hp01      — здоровье 0..1
;   fatigue01 — усталость 0..1 (SleepNeed в Survival, иначе 0)
Function SetHudState(Bool inPA, Int paModel, Float hp01, Float fatigue01) Global Native

; Аварийное выключение lean (например, при конфликте с другим lean-модом)
Function SetLeanEnabled(Bool enable) Global Native

; Сброс накопленных доворотов камеры/инерции. Вызывать из OnPlayerLoadGame,
; иначе после загрузки сейва камеру может «повести».
Function ResetCameraState() Global Native
