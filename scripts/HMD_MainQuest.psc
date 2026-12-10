Scriptname HMD_MainQuest extends Quest
{Главный квест-контейнер мода. Настройки в CK:
   - Start Game Enabled, не в бежевом меню (RunOnStart=нет), Hidden от журнала
   - Алиас Player (ReferenceAlias), заполняется PlayerRef, скрипт HMD_PlayerHUD
Оптимизация: квест ничего не делает сам — только время жизни подсистем и
корректный teardown (парность Register/Unregister, очистка алиасов).}

ReferenceAlias Property AliasPlayer Auto
{Обязательно заполнен алиас игрока}

Int Property Version = 1 Auto ReadOnly

Event OnInit()
        Debug.Trace("HMD: main quest init, version=" + Version)
        ; Первый вход в игру: OnPlayerLoadGame алиаса сработает сам.
EndEvent

Event OnQuestInit()
        ; На случай если квест стартует после загрузки сохранения (для
        ; установки на существующий сейв).
        Debug.Trace("HMD: quest init on save load")
EndEvent

Event OnQuestStop()
        {Teardown: гасим поллинг алиаса и сбрасываем нативное состояние.
        Правильная очистка — обязательна: иначе после uninstall останутся
        зарегистрированные таймеры и довороты камеры.}
        HMD_PlayerHUD hud = AliasPlayer as HMD_PlayerHUD
        If hud != None
                hud.Shutdown()
        EndIf
        HMD_F4SE.ResetCameraState()
        HMD_F4SE.SetHudState(False, 0, 1.0, 0.0)
        Debug.Trace("HMD: quest stopped, state cleaned")
EndEvent
