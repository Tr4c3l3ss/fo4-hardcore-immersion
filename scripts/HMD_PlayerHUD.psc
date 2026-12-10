Scriptname HMD_PlayerHUD extends ReferenceAlias
{Диегетический HUD-состояние игрока. Вешается на ReferenceAlias игрока квеста
HMD_Main. Обязанности:
   1. Виньетка крови + штрафы скорости: 3 порога HP -> 3 ability-спелла
      (сами IMAD и entry-point скорости живут в MGEF в CK — Papyrus только
      надевает/снимает спеллы; ноль прямых IMAD-вызовов и правок AV).
   2. Определение силовой брони: keyword рамы + индекс модели ПБ
      (отличие HUD от модели к модели — через paModel в нативный мост).
   3. Усталость: читаем ванильный SleepNeed (Survival). Вне Survival — 0:
      не дублируем ванильную механику.
   4. Пуш состояния в натив -> HUDMenu.swf.

ОПТИМИЗАЦИЯ (правила проекта):
   - ОДИН таймер RegisterForSingleUpdate(0.75) — итеративный, не рекурсивный стек.
   - 2-4 нативных вызова за тик; строковые/массивные переменные — локальные,
     script-level хранит только скаляры. Никаких массивов форм-холдеров.
   - Парность: OnPlayerLoadGame -> StartLoop; OnQuestStop -> Shutdown
     (UnregisterForUpdate + снятие спеллов).}

; ---- Forms (заполняются в CK на квесте) ------------------------------------
Spell Property SpellInjuryLight  Auto  ; MGEF: IMAD лёгкой крови + скорость -10%
Spell Property SpellInjuryMedium Auto  ; IMAD средняя + скорость -22%
Spell Property SpellInjurySevere Auto  ; IMAD тяжёлая + скорость -35%

Keyword Property KW_PAFrame Auto        ; навешивается в CK на PowerArmorFrame
FormList Property PAModelKeywords Auto  ; keyword'ы моделей ПБ: T-45, X-01, ...
{Порядок в списке = индекс paModel для SWF (1-based; 0 = неизвестная модель)}

ActorValue Property SleepNeed Auto      ; ванильный AV сурвайвала (усталость)

; ---- Пороги HP (доля 0..1) -------------------------------------------------
Float Property ThresholdBloodLight = 0.70 Auto
Float Property ThresholdBloodMedium = 0.45 Auto
Float Property ThresholdBloodSevere = 0.20 Auto

; ---- Состояние (только скаляры!) -------------------------------------------
Bool  _running = False
Int   _injuryLevel = 0     ; 0..3 — какие спеллы сейчас надеты
Bool  _inPA = False
Int   _paModel = 0
Bool  _survival = False

Int Function GetNativeVersion() Global
        Return HMD_F4SE.GetVersion()
EndFunction

; ==== Жизненный цикл ========================================================

Function StartLoop()
        If _running
                Return
        EndIf
        _running = True
        _survival = Game.IsSurvivalMode()      ; [verify] имя функции в вашей версии Papyrus
        HMD_F4SE.ResetCameraState()
        UpdateState(True)
        RegisterForSingleUpdate(0.75)
        Debug.Trace("HMD: player HUD loop started, survival=" + _survival)
EndFunction

Function Shutdown()
        {Вызывается квестом (OnQuestStop) и на выгрузке. Гарантирует:
         таймер снят, спеллы сняты, нативу сообщено нулевое состояние.}
        _running = False
        UnregisterForUpdate()
        ClearInjury()
        HMD_F4SE.SetHudState(False, 0, 1.0, 0.0)
        Debug.Trace("HMD: player HUD loop stopped")
EndFunction

Event OnPlayerLoadGame()
        {После загрузки сейва Papyrus-таймеры всегда мертвы — перезапускаем.
         Заодно сбрасываем нативное состояние камеры.}
        StartLoop()
EndEvent

Event OnUpdate()
        If !_running
                Return
        EndIf
        UpdateState(False)
        RegisterForSingleUpdate(0.75)
EndEvent

Event OnItemEquipped(Form akItem)
        {Дешёвый немедленный ре-детект ПБ (экипировка рамы/снятие). Тело функции
         тривиально — полный расчёт всё равно на следующем тике.}
        UpdatePAState()
EndEvent

Event OnItemUnequipped(Form akItem)
        UpdatePAState()
EndEvent

; ==== Ядро ==================================================================

Function UpdateState(Bool bForce)
        Actor p = GetActorReference()
        If p == None
                Return
        EndIf

        Float hpMax = p.GetBaseValue(Health)
        Float hp = 1.0
        If hpMax > 0.0
                hp = p.GetValue(Health) / hpMax
        EndIf
        If hp < 0.0
                hp = 0.0
        EndIf

        ApplyInjury(hp)
        UpdatePAState()

        Float fatigue01 = 0.0
        If _survival
                ; SleepNeed: 0 = выспался, 100 = изнеможение (ванильные пороги CK).
                fatigue01 = p.GetValue(SleepNeed) / 100.0
                If fatigue01 < 0.0
                        fatigue01 = 0.0
                ElseIf fatigue01 > 1.0
                        fatigue01 = 1.0
                EndIf
        EndIf

        ; Натив сам решает, пушить ли в SWF (пуш по факту изменения — hudDirty).
        HMD_F4SE.SetHudState(_inPA, _paModel, hp, fatigue01)
EndFunction

Function ApplyInjury(Float hp)
        {Спелл = MGEF(IMAD) + MGEF(entry point speed) в CK. Papyrus не трогает
         ни AV, ни IMAD напрямую — вся визуаль в данных, откат тривиален.}
        Int level = 0
        If hp <= ThresholdBloodSevere
                level = 3
        ElseIf hp <= ThresholdBloodMedium
                level = 2
        ElseIf hp <= ThresholdBloodLight
                level = 1
        EndIf

        If level == _injuryLevel
                Return
        EndIf

        Actor p = GetActorReference()
        ; Снимаем старое
        If _injuryLevel >= 1 && level < 3
                p.RemoveSpell(SpellInjuryLight)
        EndIf
        If _injuryLevel >= 2 && level < 3
                p.RemoveSpell(SpellInjuryMedium)
        EndIf
        If _injuryLevel >= 3
                p.RemoveSpell(SpellInjurySevere)
        EndIf
        ; Надеваем новое (только нарастание — тяжёлая рана включает весь набор)
        If level >= 1
                p.AddSpell(SpellInjuryLight, False)
        EndIf
        If level >= 2
                p.AddSpell(SpellInjuryMedium, False)
        EndIf
        If level >= 3
                p.AddSpell(SpellInjurySevere, False)
        EndIf
        _injuryLevel = level
EndFunction

Function ClearInjury()
        Actor p = GetActorReference()
        If p != None
                p.RemoveSpell(SpellInjuryLight)
                p.RemoveSpell(SpellInjuryMedium)
                p.RemoveSpell(SpellInjurySevere)
        EndIf
        _injuryLevel = 0
EndFunction

Function UpdatePAState()
        {Рама ПБ ищется по keyword (KW_PAFrame навешивается в CK на
         PowerArmorFrame и все ванильные рамы через патч). Модель определяется
         первым совпавшим keyword'ом из PAModelKeywords.
         GetWornItems() возвращает ЛОКАЛЬНЫЙ массив — он не сохраняется между
         тиками, ссылочных удержаний нет.}
        Actor p = GetActorReference()
        If p == None
                Return
        EndIf

        Bool inPA = False
        Int modelIdx = 0

        WornItem[] worn = p.GetWornItems()
        Int i = 0
        While i < worn.Length
                Form item = worn[i].Item
                If item != None && item.HasKeyword(KW_PAFrame)
                        inPA = True
                        Int k = 0
                        While k < PAModelKeywords.GetSize() && modelIdx == 0
                                Keyword kw = PAModelKeywords.GetAt(k) as Keyword
                                If kw != None && item.HasKeyword(kw)
                                        modelIdx = k + 1   ; 1-based индекс модели для SWF
                                EndIf
                                k += 1
                        EndWhile
                        ; Найдена рама — дальше перебирать смысла нет
                        i = worn.Length
                EndIf
                i += 1
        EndWhile

        _inPA = inPA
        _paModel = modelIdx
EndFunction
