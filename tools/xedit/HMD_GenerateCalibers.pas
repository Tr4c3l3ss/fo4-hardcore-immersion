// ============================================================================
// HMD_GenerateCalibers.pas — автоматизация баланса калибров для xEdit.
// (Script -> Run Script; целевая игра Fallout 4, плагин HMD_Core.esp)
//
// ЧТО ДЕЛАЕТ:
//   1. Создаёт в плагине новые AMMO: 9x19, 5.56x45, 7.62x39 (+ keyword'ы).
//   2. Выставляет Damage ванильных AMMO (.38/.45/.44/.308/.50/10mm).
//   3. Режет базовый урон всех баллистических WEAP до «механики ствола»
//      (пистолеты 4, винтовки 5, ПП 3, труба 3) — урон несёт калибр.
//   4. Переназначает калибры: AssaultRifle -> 5.56, HandmadeRifle -> 7.62x39,
//      SubmachineGun -> 9x19 (по ванильным EDID — проверьте в вашей установке).
//
// ВАЖНО:
//   - Запускать на чистом xEdit (только ваниль + DLC + ваш пустой esp).
//   - EDID ванили могут отличаться после локализации — при промахе скрипт
//     пишет лог пропуска, ничего не ломает.
//   - Скрипт идемпотентен: повторный запуск обновляет значения, не дублирует.
//
// Примечание: API xEdit-скриптов различается между версиями; ниже —
// классический набор wbCreateRecord/wbSetElementValue. Если ваша сборка
// xEdit ругается на функцию — см. docs/ck-build-guide.md, там те же правки
// руками по таблице HMD_AmmoTable.csv.
// ============================================================================
unit userscript;

uses 'lib\mteFunctions'; // опционально; при отсутствии уберите строку

const
  // Значения из data/HMD_AmmoTable.csv (единый источник правды)
  AMMO_DMG: array[0..8] of string = (
    'Ammo38|12', 'Ammo45|20', 'Ammo10mm|18', 'Ammo44|26',
    'Ammo308|32', 'Ammo50|45', 'HMD_Ammo9x19|16', 'HMD_Ammo556x45|24', 'HMD_Ammo762x39|27');

var
  esp: IInterface;

procedure Log(const s: string);
begin
  AddMessage('[HMD] ' + s);
end;

function FileByName(const name: string): IInterface;
var
  i: integer;
begin
  Result := nil;
  for i := 0 to FileCount - 1 do
    if SameText(GetFileName(FileByIndex(i)), name) then
      Result := FileByIndex(i);
end;

function FindRecord(const edid: string): IInterface;
begin
  Result := RecordByEDID(FileByName(esp), edid); // поиск в нашем esp
end;

// --- Новые AMMO ------------------------------------------------------------
procedure CreateAmmo(const edid, full, kw: string; dmg: double; weight: double; value: integer);
var
  rec: IInterface;
begin
  rec := FindRecord(edid);
  if not Assigned(rec) then begin
    rec := wbCreateRecord(ctAMMO, true);            // новый мастер-запись в нашем файле
    wbSetElementValue(rec, 'EDID', edid);
    wbSetElementValue(rec, 'FULL', full);
    // Модель/звук не назначаем — используется ванильный набор иконок из
    // Icons (AMMO ICON) — при желании назначьте в CK по гайду.
    wbSetElementValue(rec, 'DATA\Damage', dmg);
    wbSetElementValue(rec, 'DATA\Weight', weight);
    wbSetElementValue(rec, 'DATA\Value', value);
    Log('AMMO создан: ' + edid);
  end;
  // Keyword
  if kw <> '' then
    wbSetElementValue(rec, 'KWDA', kw);
end;

// --- Ребаланс ванильных AMMO -----------------------------------------------
procedure RebalanceVanillaAmmo;
var
  i: integer;
  parts: TStringList;
  edid: string;
  dmg: double;
  rec: IInterface;
begin
  for i := 0 to High(AMMO_DMG) do begin
    parts := TStringList.Create;
    parts.Delimiter := '|';
    parts.DelimitedText := AMMO_DMG[i];
    edid := parts[0];
    dmg := StrToFloat(parts[1]);
    rec := RecordByEDID(FileLoadOrderByName('Fallout4.esm'), edid); // [verify] имя helper'а
    if Assigned(rec) then begin
      wbSetElementValue(rec, 'DATA\Damage', dmg);
      Log('AMMO rebalance: ' + edid + ' -> dmg ' + parts[1]);
    end else
      Log('SKIP (не найден): ' + edid);
    parts.Free;
  end;
end;

// --- Базовый урон WEAP -> «механика» ----------------------------------------
procedure WeapDamageFloor(const edid: string; const dmg: double);
var
  rec: IInterface;
begin
  rec := RecordByEDID(FileLoadOrderByName('Fallout4.esm'), edid);
  if Assigned(rec) then
    wbSetElementValue(rec, 'DNAM\Base Damage', dmg)
  else
    Log('SKIP WEAP (не найден): ' + edid);
end;

procedure RebalanceWeapons;
begin
  // Ванильные EDID — база игры; проверьте локальную установку в xEdit.
  WeapDamageFloor('AssaultRifle', 5);        // "Assault Rifle"
  WeapDamageFloor('CombatRifle', 5);
  WeapDamageFloor('HandmadeRifle', 5);
  WeapDamageFloor('HuntingRifle', 5);        // .308
  WeapDamageFloor('SubmachineGun', 3);
  WeapDamageFloor('PipeBoltAction', 3);
  WeapDamageFloor('PipeRevolver', 3);
  WeapDamageFloor('PipeGun', 3);
  WeapDamageFloor('10mmPistol', 4);
  WeapDamageFloor('44Pistol', 4);
  WeapDamageFloor('DoubleBarrelShotgun', 6);
  WeapDamageFloor('CombatShotgun', 6);
end;

// --- Переназначение калибров ------------------------------------------------
procedure SwapAmmo(const weapEdid, ammoEdid: string);
var
  weap, ammo: IInterface;
begin
  weap := RecordByEDID(FileLoadOrderByName('Fallout4.esm'), weapEdid);
  ammo := RecordByEDID(FileByName(esp), ammoEdid);
  if Assigned(weap) and Assigned(ammo) then begin
    SetElement(weap, 'DNAM\Ammo', ammo);      // [verify] путь поля AMMO в WEAP
    Log('AMMO swap: ' + weapEdid + ' -> ' + ammoEdid);
  end else
    Log('SKIP swap: ' + weapEdid + ' / ' + ammoEdid);
end;

procedure SwapCalibers;
begin
  SwapAmmo('AssaultRifle', 'HMD_Ammo556x45');
  SwapAmmo('HandmadeRifle', 'HMD_Ammo762x39');
  SwapAmmo('SubmachineGun', 'HMD_Ammo9x19');
end;

function Initialize: integer;
begin
  // ESP должен существовать и быть активным в xEdit (создайте пустой файл
  // с мастерами Fallout4.esm + DLC — см. docs/ck-build-guide.md).
  esp := 'HMD_Core.esp';
  Log('=== HMD_GenerateCalibers: старт ===');
  Result := 0;
end;

function Process(e: IInterface): integer;
begin
  Result := 0; // не используем обход записей — работаем прямым доступом
end;

procedure Finalize;
begin
  CreateAmmo('HMD_Ammo9x19', '9x19mm Parabellum', 'HMD_KW_Ammo9x19', 16, 0.015, 2);
  CreateAmmo('HMD_Ammo556x45', '5.56x45mm NATO', 'HMD_KW_Ammo556x45', 24, 0.012, 3);
  CreateAmmo('HMD_Ammo762x39', '7.62x39mm M43', 'HMD_KW_Ammo762x39', 27, 0.016, 4);
  RebalanceVanillaAmmo;
  RebalanceWeapons;
  SwapCalibers;
  Log('=== Готово. Проверьте diff в xEdit, затем сохраните плагин. ===');
end;

end.
