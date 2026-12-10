Scriptname HMD_Uninstall extends Quest
{АВАРИЙНЫЙ ОТКАТ. Вешается на скрытый квест HMD_Uninstall (не Start Game
Enabled). Запуск из консоли:  startquest HMD_Uninstall
Полный откат состояния мода в сейве, после чего esp можно снять:
   1. Снятие ability-спеллов ранений (единственное персистентное изменение).
   2. Сброс нативного состояния (lean/camera/hud).
   3. Остановка главного квеста.
ВАЖНО: SpeedMult и AV мы сознательно не трогаем никогда (штрафы скорости
только через ability) — поэтому откат не требует правки AV.}

Spell Property SpellInjuryLight Auto
Spell Property SpellInjuryMedium Auto
Spell Property SpellInjurySevere Auto
Quest Property MainQuest Auto

Event OnInit()
        Debug.Trace("HMD uninstall: откат состояния...")
        Actor p = Game.GetPlayer()
        If p != None
                p.RemoveSpell(SpellInjuryLight)
                p.RemoveSpell(SpellInjuryMedium)
                p.RemoveSpell(SpellInjurySevere)
        EndIf
        HMD_F4SE.SetLeanEnabled(False)
        HMD_F4SE.ResetCameraState()
        HMD_F4SE.SetHudState(False, 0, 1.0, 0.0)
        If MainQuest != None && MainQuest.IsRunning()
                MainQuest.Stop()
        EndIf
        Debug.Trace("HMD uninstall: OK. Теперь снимите esp (сохраниться ПОСЛЕ снятия).")
        Stop()
EndEvent
