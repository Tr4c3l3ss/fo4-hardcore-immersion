// HMD_Hud.as — референс ActionScript для патча HUDMenu.swf
// Полная инструкция: docs/hud-swf-guide.md
// Вставлять в корневой кадр HUDMenu.swf через JPEXS FFDec.

_global.HMD_OnState = function(inPA, paModel, hp01, fatigue01) {
    // inPA:      Boolean — игрок в силовой броне
    // paModel:   Number  — индекс модели ПБ (1..N из FormList HMD_FL_PAModelKeywords), 0 = неизвестна
    // hp01:      Number  — здоровье 0..1
    // fatigue01: Number  — усталость 0..1 (Survival)
    _root.HMD_inPA = inPA;
    _root.HMD_paModel = paModel;
    _root.HMD_hp01 = hp01;
    _root.HMD_fatigue01 = fatigue01;

    // 1) Приглушение панелей вне ПБ
    var a = inPA ? 1.0 : 0.35;
    if (_root.health) _root.health._alpha = a;
    if (_root.rads)   _root.rads._alpha = a;

    // 2) Пресеты по модели ПБ (метки кадров HMD_PA1..N, при наличии)
    if (paModel > 0) {
        _root.gotoAndStop("HMD_PA" + paModel);
    } else {
        _root.gotoAndStop("HMD_None");
    }

    // 3) (опционально) индикация усталости — лёгкая серая заливка краёв
    if (_root.HMD_fatigueOverlay) {
        _root.HMD_fatigueOverlay._alpha = Math.round(fatigue01 * 60);
    }
};

// handshake: SWF сообщает нативу, что патч жив (натив отвечает состоянием)
fscommand("HMD_Hello");
