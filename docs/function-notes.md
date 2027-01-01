# Function notes

Short descriptions of solved functions, written and checked by AI (Nemotron Super VL). They may contain mistakes, and some names may be out of date. The source in src/game is what counts.

This is a partial snapshot. Search by address, then check the current source, its callers and the type header.
Every new or improved saved attempt has a handover note `attempts/<address>.md`; `show` prints it.

## 14045e5d0.cpp

`sub_14045e5d0` initializes an `AActiveSubstance`. It calls `Unknown_141174200(self)`, clears bit 1 of the byte at offset `0x34`, and sets the object's vtable pointer to `VTable_141fa1968`. It then resets scalar fields: `substanceName` to an empty `FName`, `innerIndex` to 0, `neutralPurityPoint` to 0.5f, `goodPurityPoint` to 0.85f, `neutralQualityPoint` to 0.5f, `goodQualityPoint` to 0.85f, `fullToleranceAchiveIn` to 100.0f, `maxToleranceFactor` to 0.7f, `fullAddictionAchiveIn` to 100.0f, `toleranceRecoveryDays` to 5.0f, `addictionRecoveryDays` to 10.0f, and `pruityDebug`/`qualityDebug` to 0.0f. Finally it creates 16 impact subobjects, each only if not already set, (BaseFactors, Body/Spirit/Perception/BrainFuncs/Physical Fast/Addiction/Excretion Impact) through `CreateImpact`, each using its corresponding static class, and returns `self`. The purpose of `Unknown_141174200` and the exact role of the vtable swap are not clear from this file alone.

## 140462160.cpp

`ATrainRealSegment_Constructor` initializes an `ATrainRealSegment`. It calls `Unknown_141174200(self)`, clears bit 1 of the byte at offset `0x34`, and sets the vtable pointer to `VTable_141fa1968`. It sets scalar fields: `weigth` to 500.0f, `loadWeigth` to 0.0f, `isCargo` and `hasEngine` to false, `enginePower` to 1000.0f, `backwardDirectionEngine` to false, `axleLength` to 1700.0f, `axleWide` to 260.0f, `modelLength` to 2300.0f, `modelWidth` to 302.0f, and `lastAngle` to 0.0f. It then creates a `TrainSegmentMesh` `UStaticMeshComponent` subobject via `ConstructSubobject`, passes actor and component to `Unknown_141193da0`, and returns `self`. What `Unknown_141174200` and `Unknown_141193da0` do is not stated in this file.

## 140463690.cpp

`CopyConnectionData` copies every field of one `FTS_ConnectionData` into another. It copies scalar fields including `ConnectionIndex`, `EntIndexA`, `EntIndexB`, `TotalDistance`, `DugDistance`, `MoneyForDig`, `MoneySpend`, `CurrentDigSpeedPerHour`, `CurrentHourCost`, `CurrentMeterCost`, `CurrentWorkersWalkSpeed`, `CurrentWorkDigTime`, `CurrentDEASeekSpeedFactor`, `CurrentWorkersEffieciency`, `BaseWorkersCount`, `CreationTime`, `Done`, `RaidedCount`, `LastReportedProgress`, `NextProgressReport`, `LastReportedRaidProgress`, `NextRaidProgressReport`, `BeeingRaided`, `RaidedDistance`, `RaidedPerc`, `RaidedEntranceA`, `RaidedEntranceB`, `RaidTime`, `DoubleRaidTime`, `DoubleRaidProgress`, `EndRaidTime`, `RaidChainIndex`, `OldConnectionIndex`, and `RaidLeftTime`. It then copies the `PayLog` and `UpgradesLog` arrays via `CopyArray`, which resizes the destination array and `memcpy`s `num * 8` bytes from the source data. It returns `dst`.

## 140465840.cpp

`sub_140465840` destroys a `TArray<FEntry>`. For each `FEntry` it destroys `Second` then `First`: each `FEffectPart` has its `FEffectList` cleared (`Num` set to 0, `Data` freed) and its `Set` passed to `DestroyEffectSetElements`. After destroying all entries it frees `arr->Data` if non-null. The function does not touch `arr->Num` or `arr->Max`.

## 140465960.cpp

`FreeConnectionList` frees a `TArray<FTS_ConnectionData>`. For each entry it frees `entry->UpgradesLog.Data` and `entry->PayLog.Data` if non-null, then frees `list->Data` if non-null. It does not modify `list->Num`. The struct fields at offsets `0x00`–`0x3f` and `0x58`–`0xa7` are never accessed.

## 1404659d0.cpp

`FreeUpgradeList` frees a `TArray<FTS_ConnectionWorkUpgrade>`. For each upgrade it destroys the `WorkingInConnections` connection-index set (sets `HashSize` to 0, frees `Hash.Secondary` if present, calls `DestroySetElements` on `Elements`) and frees `UpgradeName.Text.Data` if present. After the loop it frees `list.Data` if non-null. It does not modify `list.Num`.

## 140465c10.cpp

`DestroySetElements` tears down an `FSetElements`. It sets `Num` to 0; if `Max` is non-zero it calls `FSparseElementsResize(self, 0)`; it sets `FirstFreeIndex` to -1 and `NumFreeIndices` to 0; it empties the inline bits (zeroes the count at `+0x18`, and if the count at `+0x1c` is non-zero it zeroes that count and calls `ResizeBitArray(bits, 0)`). Finally it frees `SecondaryBits` and `Data` if non-null.

## 140465c80.cpp

`DestroyEffectSetElements` tears down an `FSparseElements` set passed as `void* elements`. It sets `set->Num` to 0; if `set->Max` is non-zero it calls `ResizeSetElements(set, 0)`; it sets `FirstFreeIndex` to -1 and `NumFreeIndices` to 0; it empties `set->Flags` (`NumBits` to 0; if `MaxBits` non-zero, sets `MaxBits` to 0 and calls `ResizeBitArray(bits, 0)`). Finally it frees `Flags.Secondary` and `Data` if non-null.

## 140467110.cpp

`sub_140467110` move-assigns one `Unknown_140467110_Struct` to another, returning `to`. If `to` and `from` differ, it moves `to.items` from `from.items` (frees `to.items.data`, steals `from.items.data` and zeroes `from`'s pointer, then copies `num`/`max` to `to` and zeroes `from`'s counts). It then moves `to.bits` from `from.bits` when they are not the same object: copies inline data (16 bytes) if `from` has no heap data, frees `to`'s heap data if present, steals `from`'s heap pointer and clears `from`'s, copies `numBits`/`maxBits` to `to` and zeroes `from`'s. Finally it copies `firstFreeIndex` and `numFreeIndices` to `to`, zeroes `from`'s counts, and sets `from.firstFreeIndex` to -1.

## 1404683c0.cpp

`ALockpickPuzzle::ActionButtonPressed` handles a button press on a lockpick puzzle. If `flag440` or `flag43d` is already true it returns immediately. If `GetCurrentResistance()` is at least 0.98f it sets `flag440`, `flag441`, and `flag36a` to true, sets `unknown_454` to 0, sets `unknown_444` from `unknown_45c`, and calls `RandomizeShake`. Otherwise it sets `currentTime` from `tempTimer`, sets `flag43d` true and `flag43e`/`flag43f` false, zeroes `unknown_35c` and `unknown_360`, sets `flag47c` and `isUnlocked` to false, and sets `unknown_478` to -1.0f. The semantic meaning of the flag fields is not explained by this file.

## 140468460.cpp

ALockpickPuzzle::ActionButtonReleased handles releasing the lockpick action button. If the puzzle is taking damage it clears isTakingDamage and calls EndTakingDamage; it always clears flag36a. When flag43d is set, it clears flag43d and, if the lock is not already unlocked and the bobby pin angle is within the difficulty margin of the target angle and the screwdriver angle is at least 89.5f, it sets screwDriverAngle to 90.0f and, if bobbyPinHealth is above zero, sets isUnlocked and flag440 to true and calls UnlockedDone. Otherwise it records releaseScrewDriverAngle, clears flag43c and unknown_470, or increments extraReleaseCount when flag43d was not set. Fields changed: isTakingDamage, flag36a, flag43d, screwDriverAngle, isUnlocked, flag440, releaseScrewDriverAngle, flag43c, unknown_470, extraReleaseCount.

## 1404693e0.cpp

ATS_Manager::AfterRaidRelease finalizes raid state after a raid releases. It records LastRaidEntrancesLoss from RaidedEntrances.Num, clears HasCooldownLock, RaidReported, TunnelsBeeingRaided and LastEndRaidTime, and empties the RaidedEntrances array. For every connection being raided it increments RaidedCount and zeroes RaidedDistance, RaidedPerc, RaidTime, DoubleRaidTime, DoubleRaidProgress, EndRaidTime and RaidChainIndex. It then appends a raid log entry (type 10, timestamped, with the connection/entrance/upgrade losses) to RaidLog and calls OnAfterRaidRelease. Fields changed: LastRaidEntrancesLoss, HasCooldownLock, RaidReported, TunnelsBeeingRaided, LastEndRaidTime, RaidedEntrances, each raided connection's RaidedCount/RaidedDistance/RaidedPerc/RaidTime/DoubleRaidTime/DoubleRaidProgress/EndRaidTime/RaidChainIndex, and RaidLog.

## 140469860.cpp

ALockpickPuzzle::BeginPlay initializes the lockpick puzzle when play begins. It calls Unknown_141178e40(this), then randomizes targetedBobbyPinAngle and targetedScrewDriverAngle from difficulty-based ranges and sets bobbyPinHealth to 100.0f with all timers at 0.0f, bobbyPinAngle to 0.0f and screwDriverAngle to ScrewDriverStartAngle. It computes maxFailAngle from the difficulty margin and target angle (capped at 360.0f), then resets a group of boolean flags including hasReset, flag43c, flag43d, boobyPinBroke, isUnlocked, flag43f, flag440 and flag43e. Fields changed: targetedBobbyPinAngle, targetedScrewDriverAngle, hasReset, bobbyPinHealth, elapsedTime, tempTimer, currentTime, bobbyPinAngle, screwDriverAngle, maxFailAngle, flag43c, flag43d, boobyPinBroke, isUnlocked, flag43f, flag440, flag43e.

## 14046cb20.cpp

UAbsorbedSubstance::CalcInjection calculates the effect of injecting a substance into an actor. It reads the drug's inner index and the actor's addiction and tolerance levels/factors, stores those in the take* fields, then computes a purity factor from takenBase->purity and an alpha from the drug's quality points versus base Quality. calcPower is derived from alpha, purityFactor and takenMass, and the absorption, decomposition and excretion rates are calcPower times each base rate. It calls AddData on both the actor's AddictionData and ToleranceData, then sets stillEffective and injectionCalculated to true. Fields changed: takeAddictedLevel, takeAddictedFactor, takeToleranceLevel, takeToleranceFactor, calcPower, calcRateAbsorption, calcRateDecomposition, calcRateExcretion, stillEffective, injectionCalculated.

## 14046cd50.cpp

UAbsorbedSubstanceComp::CalcInjection calculates injection effects for a substance component, mirroring UAbsorbedSubstance::CalcInjection but using mass directly for the rates. It stores the actor's addiction/tolerance levels and factors in the take* fields, computes purity and alpha the same way, then sets calcPower from alpha, purityFactor and mass and MassToPowerFactor from calcPower divided by mass. Each rate is mass times the corresponding base rate (without the calcPower multiplier used in the other variant). It calls AddData on both AddictionData and ToleranceData and sets stillEffective and injectionCalculated to true. Fields changed: takeAddictedLevel, takeAddictedFactor, takeToleranceLevel, takeToleranceFactor, calcPower, MassToPowerFactor, calcRateAbsorption, calcRateDecomposition, calcRateExcretion, stillEffective, injectionCalculated.

## 14046de70.cpp

UShiroBlueprint::CheckPrice decides whether an offered price is accepted during bartering. It adds a bonus amount to the target price when useBonus is true, then adjusts the target price up or down by a delta derived from the factor scale and an inverse-lerp of the absolute factor. If the offered price meets the target, both outAccepted and outFullAccept become true; otherwise outFullAccept is set false, the target is discounted by 10 percent, and outAccepted reflects whether the offered price still meets it. Fields changed (via out parameters): outAccepted, outFullAccept.

## 140470ac0.cpp

UDayConditionsLogger_UE::ClassInit reinitializes the day conditions logger arrays and commit state. It empties calcProgresses and vals (freeing their Data and resetting Data/Num/Max), then sets commitingMode false, lastWriteIndex and firstCommitIndex to -1, startCommitVal and endCommitVal to -1.0f, curWriteIndex to 0 and tempDebProgress to 0.0f. Finally it populates vals with 0.0f and calcProgresses with -1.0f for every hour and markup-per-hour combination. Fields changed: calcProgresses, vals, commitingMode, lastWriteIndex, firstCommitIndex, startCommitVal, endCommitVal, curWriteIndex, tempDebProgress.

## 140473760.cpp

UAbsorbedSubstance::DeepCopyBaseF copies all base-factor stats from a source UEB_BaseFactors into this object's takenBase. If takenBase is null it first allocates a temporary base-factors object named "TempBaseFactors". It then copies Strength, purity, Quality, addictiveness, toleranceFactor, effectsEffectivnessFactor, rateAbsorption, rateDecomposition, rateExcretion and junkieHunger from source to takenBase. Fields changed: takenBase (allocated when null), takenBase->Strength, takenBase->purity, takenBase->Quality, takenBase->addictiveness, takenBase->toleranceFactor, takenBase->effectsEffectivnessFactor, takenBase->rateAbsorption, takenBase->rateDecomposition, takenBase->rateExcretion, takenBase->junkieHunger.

## 140473890.cpp

UAbsorbedSubstanceComp::DeepCopyBaseF copies base-factor stats from a source UEB_BaseFactors into the component's takenBase. If takenBase is null it allocates one via NewBaseFactorsObject using outerPrivate and the name "TempBaseFactors". It then copies Strength, purity, Quality, addictiveness, toleranceFactor, effectsEffectivnessFactor, rateAbsorption, rateDecomposition, rateExcretion and junkieHunger from source to takenBase. Fields changed: takenBase (allocated when null), takenBase->Strength, takenBase->purity, takenBase->Quality, takenBase->addictiveness, takenBase->toleranceFactor, takenBase->effectsEffectivnessFactor, takenBase->rateAbsorption, takenBase->rateDecomposition, takenBase->rateExcretion, takenBase->junkieHunger.

## 1404739f0.cpp

UAbsorbedSubstance::DeepCopyBrainFuncs copies brain-function stats from a source UEB_BrainFunctions into this object's takenBrainFuncs. If takenBrainFuncs is null it allocates one named "TempBrainFuncsFactors", testing the FName as a 64-bit value and reporting an error if it is empty. It then copies innerType, Mathematics, Navigation, Observation and Communication from source to takenBrainFuncs. Fields changed: takenBrainFuncs (allocated when null), takenBrainFuncs->innerType, takenBrainFuncs->Mathematics, takenBrainFuncs->Navigation, takenBrainFuncs->Observation, takenBrainFuncs->Communication.

## 140473ad0.cpp

`UAbsorbedSubstanceComp::DeepCopyBrainFuncs(class UEB_BrainFunctions* source)` creates a new brain-functions object via `NewBrainFuncsObject(outerPrivate, L"TempBrainFuncsFactors")` when `takenBrainFuncs` is null, then copies fields from `source`. It changes `takenBrainFuncs` (the pointer and the object it points to) and sets `takenBrainFuncs->innerType`, `takenBrainFuncs->Mathematics`, `takenBrainFuncs->Navigation`, `takenBrainFuncs->Observation`, and `takenBrainFuncs->Communication` from the source object.

## 140473bd0.cpp

`UAbsorbedSubstance::DeepCopyHealth(UEB_BodyHealth* source)` creates a temporary health object via `NewTempHealth(this, L"TempHealthFactors")` when `takenHealth` is null, then copies health fields from `source`. It changes `takenHealth` and sets `innerType`, `nervousSystem`, `digestiveSystem`, `urinaryTract`, `liver`, `kidneys`, `circulatory`, `respiratory`, and `heart` on that object.

## 140473cf0.cpp

`UAbsorbedSubstanceComp::DeepCopyHealth(class UEB_BodyHealth* source)` mirrors the previous file on `UAbsorbedSubstanceComp`, creating the temp object via `NewBodyHealthObject(outerPrivate, L"TempHealthFactors")` when `takenHealth` is null. It changes `takenHealth` and sets `innerType`, `nervousSystem`, `digestiveSystem`, `urinaryTract`, `liver`, `kidneys`, `circulatory`, `respiratory`, and `heart`.

## 140473fb0.cpp

`UAbsorbedSubstance::DeepCopyPerception(UEB_Perception* source)` creates a temporary perception object via `NewTempPerception(this, L"TempPerceptionFactors")` when `takenPerception` is null, then delegates field copying to `CopyPerceptionFields(&takenPerception, source)`. It changes `takenPerception`; which perception fields are modified inside `CopyPerceptionFields` is not visible in this file, so the exact fields changed are unclear from the code alone.

## 140474060.cpp

`UAbsorbedSubstanceComp::DeepCopyPerception(class UEB_Perception* source)` mirrors the previous file on `UAbsorbedSubstanceComp`, creating the temp object via `NewPerceptionObject(outerPrivate, L"TempPerceptionFactors")` when `takenPerception` is null, then calling `CopyPerceptionFields(&takenPerception, source)`. It changes `takenPerception`; which perception fields are modified inside `CopyPerceptionFields` is not visible in this file, so the exact fields changed are unclear from the code alone.

## 140474110.cpp

`UAbsorbedSubstance::DeepCopyPhysical(UEB_Physical* source)` creates a temporary physical object via `NewTempPhysical(this, L"TempPhysicalFactors")` when `takenPhysical` is null, then copies fields from `source`. It changes `takenPhysical` and sets `innerType`, `MovementSpeed`, `staminaMultiplier`, `MovementCoordination`, `IrisDisfunction`, and `Seizures`.

## 140474210.cpp

`UAbsorbedSubstanceComp::DeepCopyPhysical(class UEB_Physical* source)` mirrors the previous file on `UAbsorbedSubstanceComp`, creating the temp object via `NewPhysicalObject(outerPrivate, L"TempPhysicalFactors")` when `takenPhysical` is null. It changes `takenPhysical` and sets `innerType`, `MovementSpeed`, `staminaMultiplier`, `MovementCoordination`, `IrisDisfunction`, and `Seizures`.

## 140474320.cpp

`UAbsorbedSubstance::DeepCopySpirit(UEB_Spirit* source)` creates a temporary spirit object via `NewTempSpirit(this, L"TempSpiritFactors")` when `takenSpirit` is null, then copies emotion-related fields from `source`. It changes `takenSpirit` and sets `innerType`, `Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, and `Enraged`.

## 140474420.cpp

`UAbsorbedSubstanceComp::DeepCopySpirit(class UEB_Spirit* source)` mirrors the previous file on `UAbsorbedSubstanceComp`, creating the temp object via `NewSpiritObject(outerPrivate, L"TempSpiritFactors")` when `takenSpirit` is null. It changes `takenSpirit` and sets `innerType`, `Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, and `Enraged`.

## 1404746d0.cpp

`EmptySetElements(FSparseElements* set, int32 expected)` empties a sparse-element set: it sets `set->Num` to 0, resizes the element array via `ResizeSetElements` when `set->Max` differs from `expected`, sets `set->FirstFreeIndex` to -1 and `set->NumFreeIndices` to 0, then empties the bit flags via `EmptyBits(&set->Flags, expected)`. It changes `set->Num`, `set->FirstFreeIndex`, `set->NumFreeIndices`, `set->Flags.NumBits`, and possibly `set->Flags.MaxBits`; the element array and bit-array backing buffers may be resized by `ResizeSetElements` and `ResizeBitArray`.

## 140474ae0.cpp

`UDayConditionsLogger_UE::EndCommitSession(float endValue, bool fillRemaining)` sets `committingMode = false`. If `fillRemaining` is true, it clamps `lastWriteIndex` to -1 when it is below -1, then for each index from `lastWriteIndex + 1` up to `count = markupsPerHour * hoursCount` it sets `tempDebProgress` and `calcProgresses.Data[i]` to `step / remaining` and `vals.Data[i]` to `LerpClamped(start, endValue, step / remaining)`; `start` is `vals.Data[lastWriteIndex]` when `lastWriteIndex >= 0`, otherwise `startCommitVal` when it is >= 0.0f, otherwise 0.0f. It unconditionally sets `lastWriteIndex = -1` and `firstCommitIndex = -1` at the end.

## 140474ed0.cpp

`AWorldTimeAndConditions::ApplyEarlyNiceWeather(float normalValue, float earlyValue)` returns `earlyValue` when `earlyNiceWeatherEnabled` is true, and `normalValue` when `earlyWSCeremonyEnd` is true. Otherwise it computes elapsed hours since `enabledAbsHour` (`earlyWSEnabledDay * 24 + earlyWSEnabledHour`, with `day` from `timeProfileInstance->iDay` or 0), sets `earlyWSCeremonyEnd = true` and returns `normalValue` once `currentAbsHour >= earlyWSCeremonyHoursLength + enabledAbsHour`; before that it blends `earlyValue` toward `normalValue` by an `alpha` that depends on whether `ceremonyHours` is negative and on whether `elapsed` is positive or past the ceremony length.

## 140475370.cpp

`UAbsorbedSubstance::GetAbsorbedAmunt(float time)` computes `endTime = takenTime + calcRateAbsorption * (1.0f / 24.0f)` and returns `calcPower` when `endTime` is not greater than `time`, returns 0.0f when `takenTime > time`, and otherwise returns a lerp from 0.0f to `calcPower` using a clamped inverse lerp over `takenTime` to `endTime`. Per the comment, the game passes `endTime` (not `time`) to that inverse lerp. It changes no fields.

## 140475420.cpp

`UAbsorbedSubstanceComp::GetAbsorbedAmunt(float time)` computes `endTime = takenTime + calcRateAbsorption * (1.0f / 24.0f)` and returns `takenMass` when `endTime` is not greater than `time`, returns 0.0f when `takenTime > time`, and otherwise returns a lerp from 0.0f to `takenMass` using a clamped inverse lerp over `takenTime` to `endTime` evaluated at `time`. It changes no fields.

## 1404754d0.cpp

`AHumanoidActor::GetAddictionDataFactor(int32 index, float time)` reads `level = AddictionData->GetDataLevel(index, time)` and `sub = SAEptr->GetSubstanceByIndex(index)`; `maxTime` is 100.0f when `sub` is null, otherwise `sub->fullAddictionAchiveIn`. It returns a lerp from 0.0f to 1.0f by a clamped inverse lerp from 0 to `maxTime` evaluated at `level`. It changes no fields.

## 140475590.cpp

`AHumanoidActor::GetAddictionDataInFactor(int32 index, float value, float unused)` reads `sub = SAEptr->GetSubstanceByIndex(index)`; `maxTime` is 100.0f when `sub` is null, otherwise `sub->fullAddictionAchiveIn`. It returns a lerp from 0.0f to 1.0f by a clamped inverse lerp from 0 to `maxTime` evaluated at `value`; the `unused` parameter is not read. It changes no fields.

## 140475640.cpp

`UHumanoidComponent::GetAddictionFactor(class AActiveSubstance* substance)` looks `substance` up in `addictionList_raw`; the value is 0.0f when absent, otherwise the map entry's `Value`. It then computes `alpha` from `value` and `substance->fullAddictionAchiveIn`: inverse-lerped from `fullAddictionAchiveIn` to 0 when that field is negative, 0.0f when `value <= 0.0f`, 1.0f when `value >= fullAddictionAchiveIn`, otherwise `value / fullAddictionAchiveIn`, and returns a lerp from 0.0f to 1.0f by `alpha`. It changes no fields.

## 140475710.cpp

`UHumanoidComponent::GetAddictionLevel(class AActiveSubstance* substance)` returns 0.0f when `substance` is not present in `addictionList_raw`, and otherwise returns the `Value` of the map entry for that substance. It changes no fields.

## 1404757b0.cpp

`ABU_ManagerActor::GetAllUpgradeLines(TArray<ABU_UpgradeLineActor*>& lines)` copies `UpgradeLines` into `lines` through `CopyArray`, which does nothing when both arrays are the same object, otherwise sets `dst.Num = num`, resizes via `TArray8ResizeTo`, and moves `num * 8` bytes of element data with `FMemoryMove` (or sets `dst.Max = num` when there is nothing to copy). This changes `lines.Num`, `lines.Max`, and `lines.Data`; it only reads `UpgradeLines`.

## 140475860.cpp

`AWorldTimeAndConditions::GetAnyTimeCloudsSunFactor(int32 index, float hour)` reads the season-clouds logger at `weatherProfileInstance->rootHandler->seasonClouds.Data[index]` and gets `clouds = logger->GetValueByHour(hour, true)`. It returns 0.0f when `clouds <= 0.0f`, scales 0.0f–0.7f by `t * 0.7f` with `t = clouds / 1.5f` for `clouds` between 0 and 1.5, returns 0.95f when `clouds >= 3.0f`, and otherwise returns 0.7f + `t * 0.25f` with `t = (clouds - 1.5f) / 1.5f` for `clouds` between 1.5 and 3.0. It changes no fields.

## 1404763b0.cpp

`UDdsSteamHelpersFunctionLibrary::GetConfigBool` sets the output `value` parameter to `false`, then reads a boolean config entry from `GGameIni` through `GConfig->GetBool`, passing the `section` and `key` strings and writing the result into `value`. It changes only the `value` output parameter; the `FOwnedString` arguments own their buffers and free `Text.Data` via `FMemoryFree` when destroyed. There is no condition limiting when the config read happens.

## 140476d00.cpp

`AWorldTimeAndConditions::GetCurrentCloudsLevel` gets the current hour from `GetCurrentFloatHour` and computes a day index from `weather->currentTimeInstance->iDay`, wrapping it by subtracting `weather->yearDaysLen` while `day >= yearLen`; if `currentTimeInstance` is null, `dayIndex` is 0. It sets `currentFactors->cloudsLevel` to `weather->rootHandler->seasonClouds.Data[dayIndex]->GetValueByHour(hour, true)`, then stores the hour and level in `cloudSampleHours.Data[cloudSampleIndex]` and `cloudSampleLevels.Data[cloudSampleIndex]`, incrementing `cloudSampleIndex` and resetting it to 0 when it reaches `cloudSampleLimit`. It returns `ApplyEarlyNiceWeather(level, earlyWSCloudsLevel)`.

## 140476e50.cpp

`AHumanoidActor::GetCurrentConcentration` reinterprets `curConcetrations_raw` as a `ConcentrationMap` hash map and returns `Pair.Value` for the given `index` when `Contains(index)` is true, otherwise `0.0f`. It changes no fields; the lookup is read-only. The condition limiting a hit is that the index must be present in the map.

## 140477000.cpp

`UAbsorbedSubstanceComp::GetCurrentConcentration` only acts when `stillEffective == true`: it computes `tempCheckTime = (calcRateAbsorption + calcRateDecomposition + calcRateExcretion) / 24.0f`, sets `start = takenTime` and `end = start + tempCheckTime`, and if `end < time` it sets `stillEffective = false` and returns `0.0f`. Otherwise it returns `(GetDecompositedAmount(time) - ExcretedAmount(this, start, end, time)) * MassToPowerFactor`. When `stillEffective` is false it returns `0.0f`. The only field it changes is `stillEffective`, which it clears once `end < time`.

## 1404772a0.cpp

`ATS_Manager::GetCurrentGameTime` casts `GEngine->GameSingleton` to `UNextSingleton`, validating that it is a child of `UNextSingletonStaticClass` and passes `IsValidLowLevelFast`. If the singleton is non-null, `worldAssigned == 1`, `WTAC` is non-null, and `WTAC->timeProfileInstance` is non-null, it returns `singleton->WTAC->timeProfileInstance->dayFloatResult()`. It changes no fields and returns `0.0f` when any of those conditions fail.

## 1404773b0.cpp

`AWorldTimeAndConditions::GetCurrentMoonBrigthness` takes `day` from `timeProfileInstance->dayFloatResult()` (or `0.0f` when null), computes `offset` as `Unknown_141e3e440(day, moonPhaseLength) - moonPhaseLength * 0.5f`, negating it when negative, and writes `moonPhaseMidpointDistance = offset`. It then clamps `factor` between `0.0f` and `halfPhase` via `InverseLerpClamped`, returning `0.0f` when `factor <= 0.0f`, `0.3f` when `factor >= 1.0f`, and `factor * 0.3f` otherwise. The only field it changes is `moonPhaseMidpointDistance`.

## 140477550.cpp

`AWorldTimeAndConditions::GetCurrentNigthBrightness` computes the same `day`, `halfPhase`, and absolute `offset` from `Unknown_141e3e440(day, moonPhaseLength)`, writing `moonPhaseMidpointDistance = offset`. It blends `extra` (`0.0f` when `factor <= 0`, `0.3f` when `factor >= 1.0f`, otherwise `factor * 0.3f`, where `factor` comes from `InverseLerpClamped(0.0f, halfPhase, moonPhaseMidpointDistance)`) and always returns `0.3f + extra`. The only field it changes is `moonPhaseMidpointDistance`; there is no early-exit condition.

## 140477b60.cpp

`UAddictionComp::GetDataLevel` sums contributions over every mark in `AddictionData` whose `substanceIndex` matches `index`, but only when `AddictionData.Num > 0`. A matching mark contributes `mark.value` when `level` is in `[mark.startTime, mark.endTime)`, decaying as `mark.value - (mark.endTime - sustainEnd) / (level - sustainEnd) * mark.value` once `level > mark.startTime + mark.sustainTime`, and contributes `0.0f` outside the time window. It changes no fields and returns the accumulated `total`.

## 140477bf0.cpp

`UAbsorbedSubstanceComp::GetDecompositedAmount` computes `start = takenTime`, `duration = (calcRateDecomposition + calcRateAbsorption) * (1.0f / 24.0f)`, and `endTime = start + duration`; it returns `0.0f` when `time < start` and `takenMass` when `time >= endTime`. Between those bounds it computes `mass = takenMass`, `absorbedMass = GetAbsorbedAmunt(time)`, `fraction = absorbedMass / mass`, and `progress` from the time position (`0.0f` when `time <= start`, otherwise `(time - start) / duration`, with an inverted `InverseLerp` branch when `start > endTime`), returning `mass * progress * fraction`. It changes no fields.

## 140477e60.cpp

`ALockpickPuzzle::GetDifficultyMeta` switches on `metaIndex` 0 through 13, returning fields such as `dfcRangeMin.Data[difficultyLevel]`, `dfcRangeMax.Data[difficultyLevel]`, `screwDriverRangeMin/Max.Data[difficultyLevel]`, `difficultyAngleMargins.Data[difficultyLevel]`, `difficultyTimeMargins.Data[difficultyLevel]`, `difficultyUnlockingTimes.Data[difficultyLevel]`, `difficultyHealthDrops.Data[difficultyLevel]`, or combinations of `targetedBobbyPinAngle`, `targetedScrewDriverAngle`, `difficultyRotationMarginBefore/After.Data[difficultyLevel]`, and `difficultyScrewDriverFactorA/B.Data[difficultyLevel]`; cases 8 and 9 recurse into `GetDifficultyMeta(4)`. It changes no fields and returns `0.0f` for any `metaIndex` outside 0–13.

## 1404781a0.cpp
`ATS_Manager::GetEntrenceInnerIndex(FString name)` looks `name` up in `EntrancesIndex_raw`. If the key is absent, it frees `name.Text.Data` when non-null and returns -1; otherwise it returns the matched entry's `Value` field after freeing `name.Text.Data`. It changes no member fields; the only side effect is freeing the passed string's text buffer.

## 140478230.cpp
`ATS_Manager::GetEntrenceInnerIndexByActor(ATS_TunnelEntrence* entranceActor)` reads `entranceActor->namePrivate`, converts that `FName` to an `FString`, and searches `EntrancesIndex_raw`. If `StringIntMapFindId` reports `Index == -1`, it frees the string buffer and returns -1; otherwise it returns the matched entry's `Value` field after freeing the buffer. It changes no object fields.

## 140478330.cpp
`UAbsorbedSubstance::GetExcretedAmount(float time)` computes `start` and `end` from `calcRateDecomposition`, `calcRateAbsorption`, and `calcRateExcretion` (each divided by 24) plus `takenTime`. If `time < start` it returns 0; if `time >= end` it returns `calcPower`; otherwise it interpolates between `GetDecompositedAmunt(time - decomposition)` and `calcPower` using `InverseLerpClamped(start, end, time)`. It changes no fields.

## 140478420.cpp
`UAbsorbedSubstanceComp::GetExcretedAmount(float time)` sets `start = takenTime` and `endTime = start + (calcRateDecomposition + calcRateAbsorption + calcRateExcretion) / 24`. It returns 0 when `time < start`, returns `takenMass` when `time >= endTime`, and otherwise returns `mass * progress * fraction`, where `progress` is a clamped interpolation over `[start, endTime]` and `fraction = GetDecompositedAmount(time) / takenMass`. It changes no fields.

## 140478af0.cpp
`ABU_ManagerActor::GetMainLineUpgradeLevel()` returns -1 unless `ReadyToUse == true`. When ready, it looks `MainLineName` up in `LineNameIndex_raw` and returns the matched `ABU_UpgradeLineActor`'s `CurrentLevel` field. It changes no fields.

## 140479030.cpp
`UNextSingleton::GetPlayerLocation()` gets the player character via `GetPlayerCharacter(loadData_0e0, 0)`. If the character and its `RootComponent` exist, it reads `ComponentToWorld.Translation` (X, Y, Z) and returns it; if the component is null it returns `ZeroVector`; if there is no player it returns `FVector{0.0f, 0.0f, 1000.0f}`. It changes no fields.

## 140479410.cpp
`AWorldTimeAndConditions::GetRainValue()` reads `hour = GetCurrentFloatHour()` and computes `dayIndex` from `weatherProfileInstance->currentTimeInstance->iDay` wrapped against `yearDaysLen`, or 0 when that pointer is null. It reads `rain` from `weatherProfileInstance->rootHandler->seasonRainDetails.Data[dayIndex]` via `GetValueByHour(hour, true)` (the logger comes from `rootHandler`, not `weatherProfileInstance` itself), writes `currentFactors->rainValue = rain`, and returns `ApplyEarlyNiceWeather(rain, earlyWSRainLevel)`. The only field changed is `currentFactors->rainValue`.

## 1404794e0.cpp
`UShiroBlueprint::GetSingleton()` returns `CastNextSingleton(GEngine->GameSingleton)`. The cast succeeds only when the engine's game singleton is a child of `UNextSingleton`'s static class and passes `IsValidLowLevelFast`; otherwise it returns nullptr. It changes no fields.

## 140479610.cpp
`ASubstancesAndEffects::GetSubstanceByIndex(int32 index)` switches on `index`: 1 returns `BD_THC`, 2 `BD_THCSativa`, 3 `BD_Amfetamina`, 4 `BD_Metaamfetamina`, 5 `BD_MDMA`, 6 `BD_Ergolina`, 7 `BD_Tryptamina`, 8 `BD_Psylocybina`, 9 `BD_Alkaloid`, 10 `BD_Diamorfina`, 11 `BD_Piperydyna`; any other value returns nullptr. It changes no fields.

## 140479e40.cpp
`AHumanoidActor::GetToleranceDataInFactor(int32 index, float value, float unused)` reads `SAEptr` and calls `GetSubstanceByIndex(index)` twice. `fullTolerance` is `sub->fullToleranceAchiveIn` or 100.0f when null; `maxFactor` is `sub->maxToleranceFactor` or 0.7f when null. It returns `Lerp(0.0f, maxFactor, InverseLerpClamped(0.0f, fullTolerance, value))`. It changes no fields.

## 14045ddf0.cpp

`Unknown_14045ddf0(AAS_Alkaloid* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0 from `VTable_141fa1968`, sets `aThis->innerIndex = 9`, builds `aThis->substanceName` as `FName("Alkaloid")` via `FNameConstruct(findType = 1)`, clears the unknown flags byte at offset 0x34 with `&= 0xf9`, then calls `Unknown_141192150(aThis, 0)` and returns `aThis`. Nothing is conditional; every field write happens on every call.

## 14045de50.cpp

`Unknown_14045de50(AAS_Amfetamina* aThis)` performs the same base initialization as above (`sub_14045e5d0`, vtable pointer, `innerIndex = 3`, `substanceName = FName("Amfetamina")`, flags byte at 0x34 `&= 0xf9`, `Unknown_141192150(aThis, 0)`), then sets `PerceptionFastImpact->Amfetamina = 0.8f` and the `BaseFactors` fields `addictiveness = 0.7f`, `toleranceFactor = 0.5f`, `rateAbsorption = 0.05f`, `rateDecomposition = 3.0f`, `rateExcretion = 12.0f`. All writes are unconditional and it returns `aThis`.

## 14045df10.cpp

`Unknown_14045df10(AAS_Diamorfina* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 10`, builds `substanceName = FName("Diamorfina")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045df70.cpp

`Unknown_14045df70(AAS_Ergolina* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 6`, builds `substanceName = FName("Ergolina")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045dfd0.cpp

`Unknown_14045dfd0(AAS_MDMA* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 5`, builds `substanceName = FName("MDMA")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045e030.cpp

`Unknown_14045e030(AAS_Metaamfetamina* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 4`, builds `substanceName = FName("Metaamfetamina")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045e090.cpp

`Unknown_14045e090(AAS_Piperydyna* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 11`, builds `substanceName = FName("Piperydyna")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045e0f0.cpp

`Unknown_14045e0f0(AAS_Psylocybina* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0, sets `innerIndex = 8`, builds `substanceName = FName("Psylocybina")`, clears the flags byte at offset 0x34 with `&= 0xf9`, calls `Unknown_141192150(aThis, 0)`, and returns `aThis`. Every field write is unconditional.

## 14045e150.cpp

`Unknown_14045e150(AAS_THC* aThis)` performs the base initialization (`sub_14045e5d0`, vtable pointer, `innerIndex = 1`, `substanceName = FName("THC")`, flags byte at 0x34 `&= 0xf9`, `Unknown_141192150(aThis, 0)`), then sets `PerceptionFastImpact->THC = 0.8f`; `BaseFactors` fields `addictiveness = 0.3f`, `toleranceFactor = 0.5f`, `rateAbsorption = 0.15f`, `rateDecomposition = 2.0f`, `rateExcretion = 3.0f`; `BodyFastImpact` fields `heart = 0.1f`, `circulatory = 0.1f`, `nervousSystem = 0.2f`; `SpiritFastImpact` fields `Afraid = 0.0f`, `Agrresive = 0.3f`, `Sad = 0.0f`, `Happy = 0.2f`, `Calm = 0.15f`, `Enraged = 0.3f`; `PerceptionFastImpact` fields `FOVMultiplier = -0.2f`, `TimeMultiplier = -0.2f`, `SelfHearthHear = 1.0f`, `VoiceHal = 1.0f`, `soundHal = 1.0f`; and `PhysicalFastImpact` fields `MovementCoordination = -0.1f`, `staminaMultiplier = -0.1f`. All writes are unconditional and it returns `aThis`.

## 14045e320.cpp

`Unknown_14045e320(AAS_THCSativa* aThis)` performs the base initialization (`sub_14045e5d0`, vtable pointer, `innerIndex = 2`, `substanceName = FName("THCSativa")`, flags byte at 0x34 `&= 0xf9`, `Unknown_141192150(aThis, 0)`), then sets `PerceptionFastImpact->THCSativa = 0.8f`; `BaseFactors` fields `addictiveness = 0.3f`, `toleranceFactor = 0.5f`, `rateAbsorption = 0.2f`, `rateDecomposition = 1.0f`, `rateExcretion = 3.0f`; `BodyFastImpact` fields `heart = 0.1f`, `circulatory = 0.1f`, `nervousSystem = 0.2f`, and `BodyAddictionImpact->nervousSystem = -0.05f`; `SpiritFastImpact` fields `Afraid = -0.2f`, `Agrresive = -0.5f`, `Sad = -0.5f`, `Happy = 0.5f`, `Calm = 0.5f`, `Enraged = -0.5f`; `SpiritAddictionImpact` fields `Afraid = 0.1f`, `Agrresive = 0.05f`, `Sad = 0.2f`, `Happy = -0.3f`, `Calm = -0.3f`, `Enraged = 0.1f`; `PerceptionFastImpact` fields `FOVMultiplier = -0.1f`, `TimeMultiplier = -0.05f`; and `PhysicalFastImpact` fields `MovementCoordination = -0.1f`, `staminaMultiplier = 0.1f`. All writes are unconditional and it returns `aThis`.

## 14045e540.cpp

`Unknown_14045e540(AAS_Tryptamina* aThis)` runs `sub_14045e5d0(aThis)`, installs the vtable pointer at offset 0 from `VTable_141fa1968`, sets `aThis->innerIndex = 7`, builds `aThis->substanceName` as `FName("Tryptamina")` via `FNameConstruct(findType = 1)`, clears the unknown flags byte at offset 0x34 with `&= 0xf9`, then calls `Unknown_141192150(aThis, 0)` and returns `aThis`. Nothing is conditional; every field write happens on every call.

## 14045e5a0.cpp

`Unknown_14045e5a0(void* self)` runs `Unknown_141174200(self)`, installs the vtable pointer `&VTable_141fa1968` at offset 0, writes `int32` fields at offsets `0x328` and `0x32c` to 0, clears bit 1 of the flags byte at offset `0x34` (`&= 0xfd`), and returns `self`. All writes are unconditional.

## 14045eb70.cpp

`Unknown_14045eb70(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, installs the vtable pointer `VTable_141fa1968` at offset 0, writes four floats at offsets `0x328` (= 10.0f), `0x32c` (= 5.0f), `0x330` (= 15.0f), `0x334` (= 0.0f), sets bit 2 of the byte at offset `0x34` (`|= 2`), clears the `uint64` at offset `0x338` to 0, and returns `this_ptr`. All writes are unconditional.

## 14045ebc0.cpp

`Unknown_14045ebc0(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `&VTable_141fa1968` at offset 0, writes float at offset `0x328` (= 110000.0f), byte at `0x32c` (= 0), floats at `0x330` (= 2000.0f), `0x334` (= 0.05f), `0x338` (= 23.5f), `0x33c` (= 1.0f), and returns `this_ptr`. All writes are unconditional.

## 14045eea0.cpp

`Unknown_14045eea0(void* self)` runs `Unknown_141174200(self)`, installs the vtable pointer `&VTable_141fa3cd0` at offset 0, writes `int32` fields at offsets `0x328`, `0x32c`, `0x330`, `0x334` to 0, clears bit 1 of the byte at offset `0x34` (`&= 0xfd`), and returns `self`. All writes are unconditional.

## 14045ef90.cpp

`Unknown_14045ef90(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `VTable_0x141fa42c8` at offset 0, clears the `uint32` at offset `0x32c` to 0, and returns `this_ptr`. All writes are unconditional.

## 14045efc0.cpp

`Unknown_14045efc0(void* self)` runs `Unknown_141174200(self)`, installs the vtable pointer `&VTable_141fa5c90` at offset 0, writes `int32` at offset `0x328` (= 0x30), `uint64` at offset `0x330` (= 0), sets bit 2 of the byte at offset `0x34` (`|= 2`), then zeroes `uint64` fields at offsets `0x338`, `0x340`, `0x348`, `0x358`, `0x368`, `0x370`, `0x378`, `0x380`, `0x388`, `0x390`, `0x398`, `0x3a0`, `0x3a8`, `0x3b0`, `0x3b8`, `0x3c0`, `0x3d0`, `0x3d8`, `0x3e0`, `0x3e8`, `0x3f0`, `0x3f8`, `0x400`, `0x408`, `0x410`, `0x418`, `0x458`, `int32` fields at `0x360`, `0x3c8`, `0x420`, and `uint8` fields at `0x350`, `0x424` to 0. All writes are unconditional and it returns `self`.

## 14045f0e0.cpp

`Unknown_14045f0e0(void* self)` runs `Unknown_141174200(self)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `&VTable_141fa1968` at offset 0, builds an `FName` from `L"HumanHealthSystem"` via `FNameConstruct(findType = 1)`, gets `cls` from `HumanoidComponent_StaticClass()`, calls `ConstructSubobject(self, name, cls, cls, true, false, false)` and stores the result at offset `0x328`, then returns `self`. All writes are unconditional.

## 1404601c0.cpp

`Unknown_1404601c0(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `VTable_141fa1968` at offset 0, writes `uint16` at offset `0x328` (= 1) and `uint32` at offset `0x338` (= 0), and returns `this_ptr`. All writes are unconditional.

## 140460200.cpp

`Unknown_140460200(Unknown_140460200_This* aThis)` runs `Unknown_141174200(aThis)`, sets bit 2 of `flags_0x34` (`|= 2`), installs `aThis->vfptr = &VTable_141fa1968`, and writes the four float fields `f_0x330 = 66.5f`, `f_0x334 = 1.0f`, `f_0x338 = 12.0f`, `f_0x33c = 15.0f`, then returns `aThis`. All writes are unconditional.

## 140460250.cpp

`Unknown_140460250(void* self)` runs `Unknown_141174200(self)`, sets bit 2 of the flags byte at offset `0x34` (`|= 2`), installs the vtable pointer `&VTable_141fa1968` at offset 0, writes float `1.0f` at offset `0x328`, floats `0.5f`, `0.3f`, `0.0f` at offsets `0x340`, `0x344`, `0x348`, `int32` `0` at offset `0x34c`, byte `0` at offset `0x670`, `int32` `0` at offset `0x674`, then builds an `FName` from `L"AIR"` via `FNameConstruct(findType = 1)`, gets `cls` from `UAirComponent_StaticClass()`, calls `ConstructSubobject(self, name, cls, cls, true, false, false)` and stores the result at offset `0x330`, then builds `L"SUN"`, gets `cls` from `Unknown_1404a6910()`, calls `ConstructSubobject` again and stores the result at offset `0x338`, and returns `self`. All writes are unconditional.

## 140460340.cpp

`Unknown_140460340(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, installs the vtable pointer `VTable_0x141fa8320` at offset 0, writes `int32` `0` at offset `0x328`, sets bit 2 of the flags byte at offset `0x34` (`|= 2`), and writes `nullptr` to the pointers at offsets `0x330` and `0x338`, then returns `this_ptr`. All writes are unconditional.

## 140461270.cpp

`Unknown_140461270(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `9` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 1404612b0.cpp

`Unknown_1404612b0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `3` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 1404612f0.cpp

`Unknown_1404612f0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `10` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 140461330.cpp

`Unknown_140461330(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `6` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 140461370.cpp

`Unknown_140461370(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `5` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 1404613b0.cpp

`Unknown_1404613b0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `4` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 1404613f0.cpp

`Unknown_1404613f0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `11` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 140461430.cpp

`Unknown_140461430(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `8` at offset `0x32c`, and returns `obj`. All writes are unconditional.

## 140461470.cpp

`Unknown_140461470(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `1` at offset `0x32c`, and returns `obj`. Every write happens unconditionally.

## 1404614b0.cpp

`Unknown_1404614b0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `2` at offset `0x32c`, and returns `obj`. Every write happens unconditionally.

## 1404614f0.cpp

`Unknown_1404614f0(void* obj)` runs `Unknown_140462260(obj)`, clears the flags byte at offset `0x34` with `&= 0xf9`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, calls `Unknown_141192150(obj, 0)`, writes `unsigned int` `7` at offset `0x32c`, and returns `obj`. Every write happens unconditionally.

## 140461f10.cpp

`Unknown_140461f10(void* self)` runs `Unknown_141174200(self)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `&VTable_141fa1968` at offset 0, writes `int64` `-1` at offset `0x328`, `int64` `0` at offset `0x330`, and `uint16` `1` at offset `0x338`, then returns `self`. Every write happens unconditionally.

## 140461f60.cpp

`Unknown_140461f60(void* self)` runs `Unknown_141174200(self)`, installs the vtable pointer `&VTable_141fa52b0` at offset 0, writes `uint64` `9` at offset `0x330`, `float` `12.0f` at offset `0x33c`, `int32` `0` at offsets `0x328`, `0x32c`, `0x338`, `0x344`, `0x348`, `0x34c`, `0x350`, `0x354`, byte `0` at offset `0x340`, sets bit 2 of the byte at offset `0x34` (`|= 2`), and returns `self`. Every write happens unconditionally.

## 140461fd0.cpp

`Unknown_140461fd0(void* self)` runs `Unknown_141174200(self)`, installs the vtable pointer `&VTable_141fa8918` at offset 0, writes `float` `1200.0f` at offset `0x3a0`, `float` `15.0f` at `0x3a4`, null pointers at offsets `0x388`, `0x398`, `0x5240`, `0x5248`, `0x5258`, `0x5260`, `0x5270`, `0x5278`, `0x5288`, `0x5290`, `0x3dc`, `0x3f8`, `0x400`, `0x5350`, zero `uint8` at offsets `0x5250`, `0x5268`, `0x5280`, `0x5298`, `0x3c8`, `0x3f4`, `0x5348`, zero `int32` at offsets `0x5254`, `0x526c`, `0x5284`, `0x529c`, `0x390`, `0x3ec`, `0x5360`, `float` `1.0f` at `0x3a8`, `float` `0.0025f` at `0x3ac`, `float` `3000.0f` at `0x3b0`, `float` `1.0f` at `0x3b4`, `float` `9.0f` at `0x3b8`, `float` `15.0f` at `0x3bc`, `float` `0.5f` at `0x3c0`, `int32` `1` at `0x3c4`, `float` `0.15f` at `0x5358`, `uint16` `0` at `0x535c`, calls `SetIdentity` on the `FTransformRegisters` at offset `0x52d0` (sets `Rotation`, `Translation`, `Scale3D`), sets bit 2 of the byte at offset `0x34` (`|= 2`), and returns `self`. Every write happens unconditionally.

## 140462230.cpp

`Unknown_140462230(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `VTable_141fa1968` at offset 0, writes `byte` `1` at offset `0x328`, and returns `this_ptr`. Every write happens unconditionally.

## 140462260.cpp

`Unknown_140462260(void* obj)` casts `obj` to `ATriggeredDrugEffect*`, runs `Unknown_141174200(obj)`, installs the vtable pointer `&Unknown_141fa6ea0` at offset 0, then zeroes or false-sets a long list of trigger-effect fields: `hasTriggered`, `ListAssociated`, `substanceIndex`, `TakeTriggered`, `AddictionTriggered`, `ToleranceTriggered`, `substanceIndexTriggering`, `liveEffect`, `isNPCEffect`, `bp_InnerIndex`, `isWorking`, `continousEffect`, `ETA_*`, `ETT_*`, `HB_*` booleans/floats, `BodyHealthTriggerValues`, `Spirit_*`, `Per_*`, `BFuncs_*`, `Phys_*` trigger booleans and pointers, `tickTime`, `framesPassed`, `nonCalcFramesCount`, `framesOffset`, `Effect*` times, `DrugSessionRun`, `HealthObject`, and clears `unknown_3c0` slots via `ClearSlots`; it also initializes `cooldownTime = 0.1f`, `minCalcFramesSkip = 10`, `minTimeSkip = 0.3f`, the `StartBlockList_raw` sparse storage (`FirstFreeIndex = -1`, `NumFreeIndices = 0`, `allocator.heapData = nullptr`, `HashSize = 0`), `StartCount = 0`, `LastTriggeredEndTime = 0`, then creates five subobjects via `ConstructSubobject` (`BodyHealthTriggerValues`, `SpiritTriggerValues`, `PerceptionTriggerValues`, `BrainFuncsTriggerValues`, `PhysicalTriggerValues`) with names `DBH_TriggersValues`, `DS_TriggersValues`, `DPR_TriggersValues`, `DBF_TriggersValues`, `DPH_TriggersValues`, initializes their member values, calls `ResetSet(blockList)`, sets `LastTriggeredEndTime = -1.1f * cooldownTime`, and returns `obj`. Every write happens unconditionally.

## 1404627f0.cpp

`Unknown_1404627f0(Unknown_1404627f0_Object* p)` runs `Unknown_141174200(p)`, sets `p->vtable = &VTable_141fa8f10`, `p->value328 = 0x30`, `p->value32c = 9.0f`, `p->value330 = 21.0f`, zeroes `int64` fields `value338` through `value3f8`, `value400`, `value404`, `value428`, sets `p->flag1 = 1`, and returns `p`. Every write happens unconditionally.

## 1404628f0.cpp

`Unknown_1404628f0(void* self)` runs `Unknown_141174200(self)`, sets bit 2 of the byte at offset `0x34` (`|= 2`), installs the vtable pointer `&VTable_141fa1968` at offset 0, and returns `self`. Every write happens unconditionally.

## 140463530.cpp

`Unknown_140463530(void* this_ptr)` runs `Unknown_141174200(this_ptr)`, installs the vtable pointer `VTable_141fa1968` at offset 0, writes float `15.0f` at offset `0x32c`, `0.0f` at `0x330` and `0x328`, sets bit 2 of the byte at offset `0x34` (`|= 2`), writes `0.0f` at `0x340`, `0.1f` at `0x334`, `uint64` `0x41000000` (bit pattern of `8.0f`) at `0x338`, `-1.0f` at `0x344`, `23.5f` at `0x348`, `1.0f` at `0x34c`, and returns `this_ptr`. Every write happens unconditionally.

## 1404635b0.cpp

`Unknown_1404635b0_Type::Unknown_1404635b0(const Unknown_1404635b0_Type& other)` is a copy constructor: it copies `other.Id` into `Id`, copies `other.Items` through `CopyArray` (which copies each `FEntry` by copying its `Text` string via `CopyString` — allocating and `FMemoryMove`-ing the wide-character buffer — plus `A` and `B`), copies `other.Value` into `Value`, and returns `this`. All writes happen unconditionally once called; nothing limits when the copy happens.

## 140463850.cpp

`Unknown_140463850(FWorldContext* dest, const FWorldContext& source)` copies a `FWorldContext` by value: it copies the scalar fields `WorldType`, `field8` through `fieldC8`, `TravelType`, `PendingNetGame`, `GameViewport`, `OwningGameInstance`, `PIEInstance`, `field270`, `field274`, `field275`, `field278`, and `World` directly from `source`; deep-copies `TravelURL`, `PendingMapChangeFailureDescription`, and `PIEPrefix` via `FStringCopyConstruct`; copies `PendingTravelURL`, `LastURL`, and `LastRemoteURL` via `Unknown_1402b00a0` (they are `FURL` type, not `FString`); initializes `PackagesToFullyLoad` and `ObjectReferencers` to null then copies elements via `Unknown_14045a020` / `CopyElements`; copies `LevelsToLoadForPendingMapChange` via `Unknown_14027e290`, `LoadedLevelsForPendingMapChange` via `TArray8ResizeTo` + `FMemoryMove`, `PendingLevelStreamingStatusUpdates` via `TArray16ResizeTo`, and `ActiveNetDrivers` element-by-element; toggles the low bit of `dest->flags` only where it differs from `source.flags` (`changed = (flags ^ source.flags) & 1`, then `dest->flags = flags ^ changed`); sets `dest->World = source.World`; and returns `dest`. The only conditional is the flag-bit toggle, which happens only when `source.flags` differs from `dest->flags` in bit 0.

## 140463eb0.cpp

`Unknown_140463eb0(void* this_ptr)` runs `Unknown_14072dc20(this_ptr)`, installs the vtable pointer `VTable_141fa1730` at offset 0, zeroes `uint64` fields at offsets `0x28`, `0x30`, `0x38`, `0x40`, `0x48`, `0x88`, `uint32` at `0x50` and `0x90`, and `uint16` at `0x54`, then returns `this_ptr`. Every write happens unconditionally.

## 140463f00.cpp

`Unknown_140463f00(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= ~2`), installs vtable `VTable_141fa2d28` at offset 0 and `VTable_141fa2318` at offset `0x28`, zeroes many `uint64`/`int32`/`uint16` fields between offsets `0x0f0` and `0x168`, writes `float` `1.0f` at `0x11c`, `0.0f` at `0x120`, `int32` `1` at `0x124`, then calls `AddFactors` six times to construct subobjects named `TempCalcBaseFactors`, `TempCalcHealthFactors`, `TempCalcSpiritFactors`, `TempCalcPerceptionFactors`, `TempCalcBrainFuncsFactors`, `TempCalcPhysicalFactors` using static classes `EB_BaseFactors`, `EB_BodyHealth`, `EB_Spirit`, `EB_Perception`, `EB_BrainFuncs`, `EB_Physical`, storing each result pointer at slots `0x130` through `0x158` and writing `innerType` (1..6) and `propertiesCount` (`0x14`, `0x14`, `0xa`, `0x19`, `0x14`, `0xa`) at `+0xf0`/`+0xf4` of each factor block. Every write happens unconditionally.

## 1404641e0.cpp

`Unknown_1404641e0(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, sets bit 1 of the byte at offset `0x3c` (`|= 2`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, then returns `self`. Every write happens unconditionally.

## 140464220.cpp

`Unknown_140464220(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, writes `byte` `1` at offset `0xf0`, installs vtable `VTable_141fa2940` at offset 0 and `VTable_141fa2cf8` at offset `0x28`, writes `int32` `0` at offsets `0xf8`, `0xfc`, `0x100`, `0x104`, `int32` `2` at `0x108`, `int32` `6` at `0x10c`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), and returns `self`. Every write happens unconditionally.

## 140464290.cpp

`Unknown_140464290(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, writes `float` `10.0f` at offset `0xf0`, installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes `int32` `0` at offsets `0x100` and `0x104`, `float` `5.0f` at `0xf4`, `float` `15.0f` at `0xf8`, `int32` `0` at `0xfc`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), and returns `self`. Every write happens unconditionally.

## 140464300.cpp

`Unknown_140464300(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, installs vtable `VTable_141fa48c0` at offset 0 and `VTable_141fa4c78` at offset `0x28`, writes `int32` `0x30` at offset `0xf0`, `int32` `0x16` at `0x108`, `int32` `0x23` at `0x10c`, `float` `0.1f` at `0x128`, `float` `22.5f` at `0x12c`, sets bit 1 of the byte at offset `0x3c` (`|= 2`), zeroes `int32`/`uint64`/`uint8` fields at offsets `0x110` through `0x3c8` (a long run of `uint64` zero stores plus `0x300`, `0x358`, `0x3a8`, `0x3c8`), writes `int32` `0x30` at `0x3ac`, `uint64` `0xc` at `0x3b0`, then builds an `FName` from `L"BaseAstralSettings"` via `FNameConstruct(findType = 1)`, gets `cls` from `Unknown_1404a6910()`, calls `ConstructSubobject(self, name, cls, cls, true, false, false)` and stores the result at offset `0xf8`, and returns `self`. Every write happens unconditionally.

## 140464600.cpp

`Unknown_140464600(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, installs vtable `VTable_141fa58a8` at offset 0 and `VTable_141fa5c60` at offset `0x28`, writes `int32` `-1` at offset `0x100`, `uint64` `0` at offsets `0xf0` and `0xf8`, sets bit 1 of the byte at offset `0x3c` (`|= 2`), and returns `self`. Every write happens unconditionally.

## 140464660.cpp

`Unknown_140464660(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes `int32` `0` at offsets `0xf0` and `0xf4`, byte `0` at offset `0xf8`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), and returns `self`. Every write happens unconditionally.

## 1404646b0.cpp

`Unknown_1404646b0(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= ~2`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `float` `1.0f` at `0x100`, `0.5f` at `0x104` and `0x108`, `int32` `0` at `0x10c` and `0x110`, `float` `1.0f` at `0x114`, `0.5f` at `0x118`, `2.0f` at `0x11c`, `uint64` `0x41400000` (bit pattern of `12.0f`) at `0x120`, `int32` `1` at `0xf0`, `int32` `20` at `0xf4`, and returns `self`. Every write happens unconditionally.

## 140464760.cpp

`Unknown_140464760(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `int32` `2` at `0xf0`, `int32` `0x14` at `0xf4`, and `int32` `0` at offsets `0x100`, `0x104`, `0x108`, `0x10c`, `0x110`, `0x114`, `0x118`, `0x11c`, then returns `self`. Every write happens unconditionally.

## 1404647e0.cpp

`Unknown_1404647e0(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `int32` `5` at `0xf0`, `int32` `0x14` at `0xf4`, and `int32` `0` at offsets `0x100`, `0x104`, `0x108`, `0x10c`, then returns `self`. Every write happens unconditionally.

## 140464850.cpp

`Unknown_140464850(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `int32` `4` at `0xf0`, `int32` `0x19` at `0xf4`, and `int32` `0` at offsets `0x100` through `0x150` (every 4 bytes), then returns `self`. Every write happens unconditionally.

## 140464900.cpp

`Unknown_140464900(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `int32` `6` at `0xf0`, `int32` `0xa` at `0xf4`, and `int32` `0` at offsets `0x100`, `0x104`, `0x108`, `0x10c`, `0x110`, then returns `self`. Every write happens unconditionally.

## 140464970.cpp

`Unknown_140464970(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes byte `0` at offset `0xf8`, `int32` `3` at `0xf0`, `int32` `0xa` at `0xf4`, and `int32` `0` at offsets `0x100`, `0x104`, `0x108`, `0x10c`, `0x110`, `0x114`, then returns `self`. Every write happens unconditionally.

## 140465240.cpp

`Unknown_140465240(void* this_ptr)` runs `Unknown_14122cf60(this_ptr)`, installs the vtable pointer `VTable_0x141fa80e8` at offset 0, and returns `this_ptr`. Both writes happen unconditionally.

## 140465270.cpp

`Unknown_140465270(Unknown_140465270Object* self)` runs `Unknown_14072dc20(self)`, sets `self->vtable = &VTable_141fa1730`, then creates five default subobjects via `CreateDefaultSubobject` (which builds an `FName` from the label via `FNameConstruct(findType = 1)`, errors out through `NewObjectEmptyNameError` if the name is empty, gets the static class, and calls `StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false)`): `self->bodyHealth = L"BodyHealthData"` via `EB_BodyHealth_StaticClass`, `self->spirit = L"SpirithData"` via `EB_Spirit_StaticClass`, `self->perception = L"PerceptionData"` via `EB_Perception_StaticClass`, `self->brainFuncs = L"BrainFuncsData"` via `EB_BrainFuncs_StaticClass`, `self->physical = L"PhysicalData"` via `EB_Physical_StaticClass`, then returns `self`. Every write happens unconditionally.

## 140465490.cpp

`Unknown_140465490(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, then constructs five subobjects via `ConstructSubobject(self, name, cls, cls, true, false, false)` using `FNameConstruct(findType = 1)` names and static classes: `L"BodyHealthData"` / `EB_BodyHealth_StaticClass` stored at offset `0xf0`, `L"SpirithData"` / `EB_Spirit_StaticClass` at `0xf8`, `L"PerceptionData"` / `EB_Perception_StaticClass` at `0x100`, `L"BrainFuncsData"` / `EB_BrainFuncs_StaticClass` at `0x108`, `L"PhysicalData"` / `EB_Physical_StaticClass` at `0x110`, then returns `self`. Every write happens unconditionally.

## 140465640.cpp

`Unknown_140465640(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, writes `float` `66.5f` at offset `0xf8`, `1.0f` at `0xfc`, `12.0f` at `0x100`, `15.0f` at `0x104`, then returns `self`. Every write happens unconditionally.

## 1404656b0.cpp

`Unknown_1404656b0(UWTACFactorsComponent* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, sets `self->targetFloatsCount = 1000`, writes `int32` `0` at offset `0x10c`, sets bit 2 of the byte at offset `0x3c` (`|= 2`), installs vtable `VTable_141fa58a8` at offset 0, writes null pointer at offset `0xf0` and `VTable_141fa5c60` at offset `0x28`, zeroes `self->factorFloats.Num` and `Max`, sets `self->saveT1 = 0`, `self->serializedFloatsObjects = 0`, writes `float` `15.0f` at offset `0x110`, `0.0f` at `0x114`, `0.1f` at `0x118`, `8.0f` at `0x11c`, `0.0f` at `0x120`, `int32` `0` at `0x124`, `uint16` `0` at `0x16c`, sets `self->sunOrbit = -1.0f`, `sunOrbitAngle = 66.5f`, `sunOrbitDistance = 1.0f`, `sunLumens = 0.0f`, `brightnessLevel = 0.0f`, `moonOrbit = -1.0f`, `moonOrbitAngle = 45.0f`, `orbitPhase = 0.0f`, `atmosphereSunReflections = 0.0f`, `sunPower = 0.0f`, `starsIntensity = 0.0f`, `rainValue = 0.0f`, `cloudsLevel = 0.0f`, `sunRaysAngle = 0.0f`, `self->isRaining = false`, `self->fogState = false`, `self->fogLevel = 0.0f`, then loops 10000 times appending `0.0f` to `arr->Data` (growing via `TArrayFloatResizeGrow` when `Num > Max`), and returns `self`. Every write happens unconditionally.

## 140465800.cpp

`Unknown_140465800(void* self)` runs `Unknown_14073aa70(self)` then `Unknown_14126f590(self, first)`, clears bit 1 of the byte at offset `0x3c` (`&= 0xfd`), installs vtable `VTable_141fa1f60` at offset 0 and `VTable_141fa2318` at offset `0x28`, then returns `self`. Every write happens unconditionally.

## 1404658f0.cpp

`Unknown_1404658f0(TArray<FElem38>* arr)` iterates over `arr->Num` elements from `arr->Data`; for each element it calls `FMemoryFree` on `e->c.Data`, `e->b.Data`, and `e->a.Data` only when each pointer is non-null. After the loop it calls `FMemoryFree(arr->Data)` only when `arr->Data` is non-null. It changes no fields of the elements themselves beyond freeing their heap allocations; it frees the array's `Data` pointer.

## 140465a60.cpp

`Unknown_140465a60(void* self)` reads `count` from offset `8` and `data` from offset `0`; while `count` is non-zero it iterates each entry `e = *data`, calling `FMemoryFree` on the pointers at offsets `0x280`, `0x260`, `0x248`, `0x228`, `0x218`, `0x200`, `0x1f0`, `0x1e0` of each entry only when non-null, then calls `Unknown_1404658f0(e + 0x1d0)`, `Unknown_140251650(e + 0x158)`, `Unknown_140251650(e + 0xe8)`, frees the pointer at offset `0xd0` of `e` when non-null, calls `Unknown_140251650(e + 0x10)`, frees `*data`, and advances. After the loop it writes `int32` `0` at offset `8`, and if the `int32` at offset `0xc` is non-zero calls `Unknown_14027ef60(self, 0)`, then frees `*(void**)p` when non-null. Field writes: offset `8` set to 0; offset `0xc` is only read as a condition.

## 140465bc0.cpp

`Unknown_140465bc0::Unknown_140465bc0_Release()` only acts when `self->active` is true: it sets `active = false` (through a pointer to the field), calls `Remove(this)` which invokes `Unknown_141766e40(self->object, self->value)`, then calls `FMemoryFree(second)` when `second` is non-null and `FMemoryFree(first)` when `first` is non-null. If `active` is false nothing happens.

## 140465cf0.cpp

`Unknown_140465cf0(FSparseElements* set)` sets `set->Num = 0`; if `set->Max != 0` calls `ResizeSetElements24(set, 0)`; sets `set->FirstFreeIndex = -1` and `set->NumFreeIndices = 0`; calls `EmptyBits(&set->Flags)` which sets `Flags.NumBits = 0` and, when `MaxBits != 0`, sets `MaxBits = 0` and calls `ResizeBitArray(bits, 0)`; then calls `FMemoryFree(set->Flags.Secondary)` when non-null and `FMemoryFree(set->Data)` when non-null. Only conditional: the resize calls and frees depend on `Max`, `MaxBits`, `Secondary`, and `Data` being non-zero/non-null.

## 140465ef0.cpp

`Unknown_140465ef0(void* self)` treats `self` as a byte pointer and calls `ClearEffectSet` on `EffectSet` structs at offsets `0x7b8`, `0x758`, `0x6f8`, `0x698`, `0x638`, `0x5d8`, `0x578`, `0x518`, `0x4b8`, `0x458`, `0x3f8`, `0x390`, `0x338`. `ClearEffectSet` sets `HashSize = 0`, frees `Hash` when non-null, and calls `DestroyEffectSetElements(set->Elements)`. After clearing all 13 sets it calls `Unknown_1402b1ce0(self)`. All writes happen unconditionally once called; frees depend on `Hash` being non-null.

## 1404660f0.cpp

`Unknown_1404660f0(void* self)` treats `self` as a byte pointer and frees the pointers at offsets `0x620`, `0x610`, `0x5d0`, `0x5b8`, `0x5a8` when each is non-null; writes `int32` `0` at offset `0x548`; frees the pointer at offset `0x540` when non-null; calls `FreeUpgradeIndex(raw + 0x500)`, `FreeUpgradeList(raw + 0x4f0)`, `FreeConnectionList(raw + 0x4e0)`, `ClearSet(raw + 0x490)`; frees pointers at offsets `0x480`, `0x470`, `0x460`, `0x450`, `0x438` when non-null; reads `count` from offset `0x428` and the element base from `0x420`, then loops `count` times advancing by `0x28`, freeing the pointer at each element's offset `0` when non-null, then frees the element base at `0x420` when non-null; writes `int32` `0` at offset `0x418`; frees the pointer at offset `0x410` when non-null; calls `FreeIntStringMap(raw + 0x3d0, 0)`; frees pointers at offsets `0x3f0` and `0x3d0` when non-null; writes `int32` `0` at offset `0x3c0`; frees the pointer at offset `0x3b8` when non-null; calls `FreeStringIntMap(raw + 0x378, 0)`; frees pointers at offsets `0x398` and `0x378` when non-null; writes `int32` `0` at offset `0x370`; frees the pointer at offset `0x368` when non-null; calls `FreeStringIntMap(raw + 0x328, 0)`; frees pointers at offsets `0x348` and `0x328` when non-null; finally calls `Unknown_1402b1ce0(self)`. Field writes: offsets `0x548`, `0x418`, `0x3c0`, `0x370` set to 0. Frees are guarded by null checks.

## 140466340.cpp

`Unknown_140466340(void* ptr)` casts `ptr` to `UCepWeatherComponent*` and frees the `Data` buffer of many `TArray` members: the array at `self->unknown_390 + 0x8`, then `instabilityFactors`, `impactB`, `impactA`, `seasonB`, `seasonA`, `seasonStormOffset`, `seasonStormLength`, `seasonRainDensityB`, `seasonRainDensityA`, `seasonFogDensity`, `seasonFogLevels`, `seasonHeatProfile`, `seasonRainDetails`, `seasonClouds`, `seasonRainEndHour`, `seasonRainStartHour`, `seasonFogSet`, `seasonRainSet`, `seasonStormChance`, `seasonCloudsDayLogs`, `seasonRainDensity`, `seasonCalcRainChance`, `seasonRainChance`, `seasonMaxTemperature`, `seasonMinTemperature`, `seasonBasicTemperature`, `seasonScheme`, `sunOrbitDistanceData`, `sunOrbitData`, `sunDataNoons`, `sunDataSunsets`, `sunDataSunrises`, `Seasons`. Each free happens only when `list.Data` is non-null. After freeing all arrays it calls `Unknown_1402b2930(ptr)`. It changes no fields other than releasing heap allocations.

## 1404665a0.cpp

`AllocateMemory_1404665a0(uint64 count)` calls `FMemory_Malloc(count, 0)` and returns the result. It changes no fields; it only forwards an allocation request.

## 1404665b0.cpp

`FreeMemory_1404665b0(void* ptr)` calls `FMemoryFree(ptr)` and returns nothing. It changes no fields; it only forwards a free request.

## 1404665c0.cpp

`Unknown_1404665c0(TArray<Unknown_1404635b0_Type>* target, const TArray<Unknown_1404635b0_Type>* from)` only acts when `target != from`: it destroys all elements currently in `target` (freeing each element's `Items` strings via `DestroyStrings` — freeing `Text.Text.Data` when non-null — then freeing `Items.Data` when non-null), reads `num = from->Num` and `max = target->Max`, sets `target->Num = num`; when `num == 0 && max == 0` it sets `target->Max = 0`, otherwise it resizes via `TArray32ResizeForCopy(target, num, max)` and copies each source element into `target->Data` by copying `Id`, deep-copying `Items` (each entry's `Text` string via `CopyString` — allocating and `FMemoryMove`-ing the wide buffer — plus `A` and `B`), and `Value`. It returns `target`. Everything is conditional on `target != from`.

## 140466780.cpp

`Unknown_140466780(TArray<FElem136>* dst, const TArray<FElem136>* src)` only acts when `dst != src`: it reads `prevMax = dst->Max`, `data = src->Data`, `num = src->Num`, sets `dst->Num = num`; when `num || prevMax` it resizes via `TArray136ResizeForCopy(dst, num, prevMax)` and `FMemoryMove`s `num * sizeof(FElem136)` bytes from `data` into `dst->Data`; otherwise it sets `dst->Max = num`. It returns `dst`.

## 140466800.cpp

`Unknown_140466800(FSet* to, const FSet* from)` only acts when `to != from`: it snapshots `from->Elements.Elements`, calls `Reset(to, elements.Num - from->Elements.NumFreeIndices)` which empties `to` (sets `Elements.Elements.Num = 0`, possibly resizes elements via `FSparseElementsResize`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, zeroes `AllocationFlags.NumBits`, possibly resizes the bit array via `ResizeBitArray`), then either recomputes the hash bucket count and rehashes via `Rehash` or writes -1 into every existing bucket depending on whether the size changed, then iterates `from`'s allocated bits and inserts each element into `to` via `Unknown_14033d2e0`, clearing each visited bit. It returns `to`. All mutations of `to` are conditional on `to != from`.

## 140466a60.cpp

`sub_140466a60(FSet* to, const FSet* from)` only acts when `to != from`: it snapshots `from->Elements.Elements`, calls `Reset(to, elements.Num - from->Elements.NumFreeIndices)` which empties `to` (sets `Elements.Elements.Num = 0`, possibly resizes elements via `ResizeSetElements`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, zeroes `AllocationFlags.NumBits`, possibly resizes the bit array via `ResizeBitArray`), then either writes -1 into every existing bucket or recomputes the bucket count, sets `HashSize`, and calls `Unknown_140488e30(set)` depending on whether the size changed, then iterates `from`'s allocated bits and inserts each element's `Key` into `to` via `Unknown_14045a650`, clearing each visited bit. It returns `to`. All mutations of `to` are conditional on `to != from`.

## 140466cc0.cpp

`sub_140466cc0(FSet* to, const FSet* from)` only acts when `to != from`: it snapshots `from->Elements.Elements`, calls `Reset(to, elements.Num - from->Elements.NumFreeIndices)` which empties `to` (sets `Elements.Elements.Num = 0`, possibly resizes elements via `ResizeSetElements`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, zeroes `AllocationFlags.NumBits`, possibly resizes the bit array via `ResizeBitArray`), then either writes -1 into every existing bucket or recomputes the bucket count, sets `HashSize`, and calls `Unknown_140488e30(set)` depending on whether the size changed, then iterates `from`'s allocated bits and inserts each whole element into `to` via `Unknown_14045abd0`, clearing each visited bit. It returns `to`. All mutations of `to` are conditional on `to != from`.

## 140466f20.cpp

`Unknown_140466f20(Unknown_140466f20_Struct* to, Unknown_140466f20_Struct* from)` only acts when `to != from`: it calls `sub_140467110(to, from)` to move the leading 0x38 bytes, then moves the inline allocator: if `from->allocator.heapData` is null it copies `from->allocator.inlineValue` into `to->allocator.inlineValue`; if `to->allocator.heapData` is non-null it frees it via `FMemoryFree`; then it steals `from->allocator.heapData` into `to->allocator.heapData` and nulls `from->allocator.heapData`; finally it sets `to->num = from->num` and `from->num = 0`. It returns `to`.

## 140466f80.cpp

`sub_140466f80(FSet* to, const FSet* from)` only acts when `to != from`: it calls `sub_1404745f0(to, from->Elements.Elements.Num - from->Elements.NumFreeIndices)` to prepare `to`, then iterates `from`'s allocated bits and inserts each element pair into `to` via `Emplace(to, &id, pair, nullptr)`, clearing each visited bit. It returns `to`. All mutations of `to` are conditional on `to != from`.

## 1404679e0.cpp

`Unknown_0x1404679e0(char* obj, uint32 freeIt)` subtracts `0x28` from `obj` (a this-adjustment) and tail-calls `Unknown_140468180((void*)ref, freeIt)`, returning whatever that returns. It changes no fields itself; it only adjusts the pointer and delegates.

## 140467a20.cpp

`Unknown_140467a20(void* ptr, uint32 freeIt)` calls `Unknown_1402b1ce0(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140467a50.cpp

`Unknown_140467a50(Unknown_140467a50_This* self, int32 flags)` sets `self->field_400.Num = 0` and releases `self->field_400.Data` via `FMemoryFree`; calls `sub_1404748d0(&self->field_3c0, 0)`; releases `self->field_3e0`, `self->field_3c0`, `self->field_3a8`, `self->field_390` via `FMemoryFree` when non-null; empties `self->field_380` (sets `Num = 0`, frees `Data` when non-null); calls `FreeStringIntMap(&self->field_340, 0)`; releases `self->field_360`, `self->field_340`, `self->field_330`; calls `Unknown_1402b1ce0(self)`; then frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`.

## 140467b60.cpp

`Unknown_140467b60(Unknown_140467b60_This* aThis, int32 aFlag)` reads `aThis->field_328` and frees it via `FMemoryFree` when non-null; calls `Unknown_1402b1ce0(aThis)`; frees `aThis` via `FMemoryFree` only when `aFlag & 1`; returns `aThis`.

## 140467bb0.cpp

`Unknown_140467bb0(Unknown_140467bb0_This* aThis, int32 aFlag)` calls `sub_140465840(&aThis->field_358[0])`, reads `aThis->field_330` and frees it via `FMemoryFree` when non-null; calls `Unknown_1402b1ce0(aThis)`; frees `aThis` via `FMemoryFree` only when `aFlag & 1`; returns `aThis`.

## 140467c00.cpp

`Unknown_140467c00(Unknown_140467c00_This* self, int32 flags)` frees each of the 12 pointer fields `field_410`, `field_400`, `field_3f0`, `field_3e0`, `field_3d0`, `field_3b8`, `field_3a8`, `field_398`, `field_388`, `field_378`, `field_368`, `field_338` via `FMemoryFree` only when each is non-null; calls `Unknown_1402b1ce0(self)`; frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`.

## 140467d00.cpp

`Unknown_140467d00(void* ptr, uint32 freeIt)` calls `Unknown_140465d60(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140467d30.cpp

`Unknown_140467d30(Unknown_140467d30_This* self, int32 flags)` frees each of the 12 pointer fields `field_420`, `field_410`, `field_400`, `field_3f0`, `field_3e0`, `field_3d0`, `field_3c0`, `field_3b0`, `field_3a0`, `field_390`, `field_380`, `field_370` via `FMemoryFree` only when each is non-null; calls `Unknown_1402b1ce0(self)`; frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`.

## 140467e30.cpp

`Unknown_140467e30(Unknown_140467e30_This* aThis, int32 aFlag)` reads `aThis->field_330` and frees it via `FMemoryFree` when non-null; calls `Unknown_1402b1ce0(aThis)`; frees `aThis` via `FMemoryFree` only when `aFlag & 1`; returns `aThis`.

## 140467e80.cpp

`Unknown_140467e80(void* ptr, uint32 freeIt)` calls `Unknown_140465ef0(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140467eb0.cpp

`Unknown_140467eb0(void* self, int32 flags)` treats `self + 0x358` as an `EffectSet`, sets `set->HashSize = 0`, frees `set->Hash` via `FMemoryFree` when non-null, calls `DestroyEffectSetElements(set->Elements)`, calls `Unknown_1402b1ce0(self)`, frees `self` via `FMemoryFree` only when `flags & 1`, and returns `self`.

## 140467f20.cpp

`Unknown_140467f20(void* ptr, uint32 freeIt)` calls `Unknown_1404660f0(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140467f50.cpp

`Unknown_140467f50(Unknown_140467f50_This* self, int32 flags)` frees each of the 4 pointer fields `field_5288`, `field_5270`, `field_5258`, `field_5240` via `FMemoryFree` only when each is non-null; calls `Unknown_1402b1ce0(self)`; frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`.

## 140467fd0.cpp

`Unknown_140467fd0(Unknown_140467fd0_This* self, int32 flags)` frees each of the 10 pointer fields `field_3f0`, `field_3e0`, `field_3d0`, `field_3c0`, `field_3a8`, `field_398`, `field_388`, `field_378`, `field_368`, `field_338` via `FMemoryFree` only when each is non-null; calls `Unknown_1402b1ce0(self)`; frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`.

## 1404680b0.cpp

`Unknown_1404680b0(uint8* self, uint32 flags)` frees the pointers at offsets `0x4d8`, `0x4c8`, `0x438`, `0x428`, `0x418`, `0x408` via `FMemoryFree` only when each is non-null; calls `Unknown_1402b1ce0(self)`; frees `self` via `FMemoryFree` only when `flags & 1`; returns `self`. All writes are just the `self` free; field writes are none (only reads + frees).

## 140468150.cpp

`Unknown_140468150(void* ptr, uint32 freeIt)` calls `Unknown_14072e540(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140468180.cpp

`Unknown_140468180(void* ptr, uint32 freeIt)` calls `Unknown_1402b2930(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 1404681b0.cpp

`Unknown_1404681b0(Unknown_1404681b0_This* aThis, int32 aFlag)` reads `aThis->field_f8` and frees it via `FMemoryFree` when non-null; calls `Unknown_1402b2930(aThis)`; frees `aThis` via `FMemoryFree` only when `aFlag & 1`; returns `aThis`.

## 140468200.cpp

`Unknown_140468200(void* ptr, uint32 freeIt)` calls `Unknown_140466340(ptr)`, then frees `ptr` via `FMemoryFree` only when `freeIt & 1u` is set, and returns `ptr`. It changes no fields other than releasing the heap allocation when the flag is set.

## 140468230.cpp

`Unknown_140468230(Unknown_140468230_This* aThis, int32 aFlag)` reads `aThis->field_f0` and frees it via `FMemoryFree` when non-null; calls `Unknown_1402b2930(aThis)`; frees `aThis` via `FMemoryFree` only when `aFlag & 1`; returns `aThis`.

## 140468280.cpp

`Unknown_140468280(void* self, int32 flags)` treats `self` as a byte pointer `p`: writes `int32` `0` at offset `0x218`, frees the pointer at offset `0x210` via `FreeData` (frees `*(void**)array` when non-null), calls `Unknown_140465cf0(p + 0x1d0)`, writes `int32` `0` at offset `0x1c8`, frees the pointer at offset `0x1c0`, calls `Unknown_140465cf0(p + 0x180)`, frees the pointer at offset `0x170`, writes `int32` `0` at offset `0x168`, frees the pointer at offset `0x160`, calls `DestroyEffectSetElements(p + 0x120)`, calls `Unknown_1402b2930(self)`, frees `self` via `FMemoryFree` only when `flags & 1`, and returns `self`.

## 140468350.cpp

`Unknown_140468350(void* self, int32 aFlag)` reads the pointers at offsets `0x108`, `0xf8`, `0xe8` and frees each via `FMemoryFree` only when non-null; calls `Unknown_14072e540(self)`; frees `self` via `FMemoryFree` only when `aFlag & 1`; returns `self`. Field writes: none (only reads + frees + the `self` free).

## 1404686e0.cpp

`ABU_UpgradeLineActor::AdaptMaxLevel()` sets `MaxLevel = 0`; returns early when `UpgradesSettings.Num < 1`; otherwise iterates each `setting` in `UpgradesSettings`, reads `setting.TargetStaticMeshes_raw` as `TSetView<void*>` meshes and `setting.UpgradeDetails_raw` as `TSetView<ABU_UpgradeDetails*>` details, and `continue`s (skips the setting) when `meshes.Elements.Num - meshes.NumFreeIndices < 1` or `details.Elements.Num - details.NumFreeIndices < 1`; otherwise iterates each allocated `detail` in `details` via the bit iterator, computes `highest = 0` then takes the max of `entry.UpgradeLevel` over `detail->ChangesSet` when `detail->ChangesSet.Num >= 1`, and when `highest > MaxLevel` sets `MaxLevel = highest`. Field changes: `MaxLevel` only; reads `UpgradesSettings.Num`, `setting.TargetStaticMeshes_raw`, `setting.UpgradeDetails_raw`, `meshes.Elements.Num`, `meshes.NumFreeIndices`, `details.Elements.Num`, `details.NumFreeIndices`, `details.AllocationFlags.NumBits`, `detail->ChangesSet.Num`, `entry.UpgradeLevel`.

## 140468960.cpp

`Unknown_140468960Class::Unknown_140468960(void* item)` appends `item` to `items` via `AddPointer` (which does `int32 index = arr->Num++`, grows via `Unknown_1402ff420(arr, index)` when `arr->Num > arr->Max`, then `arr->Data[index] = item`), then increments `count`. Field changes: `items.Num`, `items.Data[index]`, `items.Max` (maybe, via grow), `count`. No condition limits the append.

## 1404689c0.cpp

`UAddictionComp::AddData(int32 index, float startTime, float unused, float decayTime, float sustainTime)` builds an `FAddictionMark mark` with `substanceIndex = index`, `startTime = startTime`, `value = 0.0f`, `endTime = startTime + sustainTime + decayTime`, `sustainTime = sustainTime`, `decayTime = decayTime`, `unknown_18 = 0`, then appends it to `AddictionData` via `AddMark` (which does `int32 index = arr->Num++`, grows via `TArrayAddictionMarkResizeGrow(arr, index)` when `arr->Num > arr->Max`, then `arr->Data[index] = entry`). Field changes: `AddictionData.Num`, `AddictionData.Data[index]`, `AddictionData.Max` (maybe, via grow). The `unused` parameter is read into nothing (not assigned). No condition limits the append.

## 140468a80.cpp

`Unknown_140468a80(TArray<FString>* arr, FString* value)` iterates each `s` in `*arr`; if `FCString_Stricmp(Chars(s), Chars(*value)) == 0` it jumps to `done` (skips insertion); otherwise it appends a copy of `*value` to `arr` via `int32 index = arr->Num++`, grows via `TArrayFStringResizeGrow(arr, index)` when `arr->Num > arr->Max`, then `FStringCopyConstruct(&arr->Data[index], *value)`. At `done:` it frees `value->Text.Data` via `FMemoryFree` when non-null. Field changes: `arr->Num`, `arr->Data[index]`, `arr->Max` (maybe, via grow), `value->Text.Data` is freed (the pointer is released; the struct field itself is not written). Insertion is conditional on no equal string already present.

## 140469290.cpp

`AWorldTimeAndConditions::AddTime(float hours, float minutes)` when `hours > 0.0f` reads `timeProfileInstance` into `tp`, adds `(int32)(hours * 60.0f)` to `tp->iMinute`, calls `tp->NormalizeTime()`; when `minutes > 0.0f` reads `timeProfileInstance` again into `tp`, adds `(int32)minutes` to `tp->iMinute`, calls `tp->NormalizeTime()`. Field changes: `tp->iMinute` (twice at most, guarded by the two `> 0.0f` conditions); `NormalizeTime` may change other `tp` fields, but this function only writes `iMinute` directly.

## 140469300.cpp

`Unknown_140469300(FSparseElements* self, FAllocationInfo* result)` calls `AddIndex(self)` which either reuses a free index (sets `self->FirstFreeIndex = self->Data.Data[self->FirstFreeIndex].NextFreeIndex`, and when `--self->NumFreeIndices` is non-zero sets `self->Data.Data[self->FirstFreeIndex].PrevFreeIndex = -1`) or appends (`int32 index = self->Data.Num++`, grows via `TArrayFStringResizeGrow(&self->Data, index)` when `self->Data.Num > self->Data.Max`, calls `BitArrayAdd(&self->Flags, false)`); then sets `words[index / 32] |= 1 << (index & 31)` where `words` comes from `GetWords(*reinterpret_cast<FBitAllocator*>(&self->Flags))`; sets `result->Index = index` and `result->Pointer = &self->Data.Data[index]`; returns `result`. Field changes: `self->Data.Num` (maybe), `self->Data.Max` (maybe via grow), `self->Data.Data[index]`, `self->FirstFreeIndex`, `self->NumFreeIndices`, `self->Flags` (via `BitArrayAdd`), `result->Index`, `result->Pointer`.

## 140469650.cpp

`Unknown_140469650(void* context)` calls `Unknown_141178e40(context)`, writes `int32` `0` at offset `0x328` and `int32` `0` at offset `0x32c`. Every write happens unconditionally.

## 140469670.cpp

`ACepWeatherProfile::BeginPlay()` calls `Unknown_141178e40(this)`; when `inited == 0 && rootHandler != 0` it returns `init()` (tail-call). Field changes: none directly in this function; `init()` may change fields. The condition limiting `init()` is `inited == 0 && rootHandler != 0`.

## 1404696b0.cpp

`Unknown_1404696b0(AHumanoidActor* actor)` calls `Unknown_141178e40(actor)`; when `!actor->tempCalcFactors` it sets `actor->tempCalcFactors = NewTempCalcFactors(actor, L"tempCalcFactors")` (which builds an `FName` via `FNameConstruct(findType = 1)`, errors via `NewObjectEmptyNameError` if the name is empty, gets `cls` from `AbsorbedSubstanceComp_StaticClass()`, and calls `StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false)`); reads `actor->bodyHealth` into `health`; sets `actor->checkValue = 2`; sets `health->nervousSystem` through `health->heart` all to `100.0f` (8 fields); calls `EmptySet((FSet*)actor->inBodySubstances_raw)` which sets `Num = 0`, resizes elements to 0 via `ResizeSetElements` when `Max != 0`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, empties the bit array via `EmptyBits` (`NumBits = 0`, and when `MaxBits != 0` sets `MaxBits = 0` and `ResizeBitArray(bits, 0)`), and writes -1 into every hash bucket; calls `EmptyMarks(actor->AddictionData->AddictionData)` and `EmptyMarks(actor->ToleranceData->AddictionData)` which each set `Num = 0` and resize to 0 via `TArrayAddictionMarkResizeTo` when `Max != 0`. Field changes: `actor->tempCalcFactors` (conditionally), `actor->checkValue`, `health->nervousSystem`, `digestiveSystem`, `urinaryTract`, `liver`, `kidneys`, `circulatory`, `respiratory`, `heart`, plus the `inBodySubstances_raw` set fields and the two `AddictionData` arrays.

## 1404699b0.cpp

`Unknown_1404699b0(void* context)` calls `Unknown_141178e40(context)` and writes `uint32` `1` at offset `0x328`. Every write happens unconditionally.

## 1404699d0.cpp

`Unknown_1404699d0(ASubstancesAndEffects* a1)` calls `Unknown_141178e40(a1)` and then calls `a1->ClassInit()`. It changes no fields itself; `ClassInit` may change fields.

## 14046a290.cpp

`Unknown_14046a290(Unknown_14046a290_Object* self)` calls `Unknown_141178e40(self)`, sets `state_328 = 0`, `value_3ac = 0`, `flag_3b4 = 0`, `value_3b0 = value_348 * -1.1f`, `flag_334 = 0`, `flag_335 = 0`, `flag_336 = 0`, `value_338 = 0`, `flag_4a4 = 0`, `value_478 = 0`, `value_47c = 0`, `value_480 = 0`, `value_484 = 0`, `value_490 = 0`, `value_494 = 0`, `value_49c = 0`, `value_4a0 = 0`. Every write happens unconditionally; `value_3b0` reads `value_348`.

## 14046a310.cpp

`AWorldTimeAndConditions::BeginPlay()` calls `Unknown_141178e40(this)`, calls `Init()`, then tail-calls `Calc()`. It changes no fields itself; `Init` and `Calc` may change fields.

## 14046a340.cpp

`Unknown_14046a340(Unknown_14046a340_Struct* obj)` calls `Unknown_141273a20(obj)`, then calls `Set(obj->items[0], 1, 20)`, `Set(obj->items[1], 2, 20)`, `Set(obj->items[2], 3, 10)`, `Set(obj->items[3], 4, 25)`, `Set(obj->items[4], 5, 20)`, `Set(obj->items[5], 6, 10)`, where `Set` writes `item->unknown_f0 = first` and `item->unknown_f4 = second`. Every write happens unconditionally; it assumes all 6 `items` pointers are valid.

## 14046a400.cpp

`Unknown_14046a400(void* obj)` calls `Unknown_141273a20(obj)` and returns nothing. It changes no fields itself; `Unknown_141273a20` may change fields.

## 14046a410.cpp

`UCepWeatherComponent::InitIfReady()` calls `Unknown_141273a20(this)`; when `!inited && rootHandler` it tail-calls `init()`. Field changes: none directly in this function; `init()` may change fields. The condition limiting `init()` is `!inited && rootHandler`.

## 14046d8a0.cpp

`AWorldTimeAndConditions::CalcSunRaysAngle()` returns without doing anything when `currentFactors->sunVisibility` is false. Otherwise it computes `angle = InlineLerp(0.0f, 360.0f, InlineInverseLerp(-1.0f, 1.0f, currentFactors->sunOrbit)) - 90.0f`, reads `orbitAngle = currentFactors->sunOrbitAngle`, calls `timeProfileInstance->dayFloatResult()` when `timeProfileInstance` is non-null, reads `margin = weatherProfileInstance->sunCeremonyDegMargin`, then: when `angle < 90.0f` and `angle >= 0.0f` sets `currentFactors->sunRaysAngle = Lerp(0.0f, orbitAngle, InlineInverseLerp(0.0f, 90.0f, angle))` and `blend = 1.0f`; when `angle < 90.0f` and `angle < 0.0f` sets `blend = InlineInverseLerp(-margin, 0.0f, angle)`, `amount = margin * (1.0f / 90.0f) * blend`, `currentFactors->sunRaysAngle = -Lerp(0.0f, orbitAngle, amount)`, and `unknown_48c += (int32)amount`; when `angle <= 270.0f` (and `>= 90.0f`) sets `blend = 1.0f`, `amount = InlineInverseLerp(90.0f, 180.0f, angle)`, `currentFactors->sunRaysAngle = Lerp(orbitAngle, 0.0f, amount)`, `unknown_48c += (int32)amount`; when `angle < margin + 270.0f` sets `blend = InlineInverseLerp(180.0f, margin + 180.0f, angle)`, `amount = margin * (1.0f / 90.0f) * blend`, `currentFactors->sunRaysAngle = -Lerp(0.0f, orbitAngle, amount)`, `unknown_48c += (int32)amount`; otherwise sets `blend = 0.0f`, `currentFactors->sunRaysAngle = -90.0f`. Finally `unknown_48c++` and `unknown_490 = blend`. Field changes: `currentFactors->sunRaysAngle`, `unknown_48c`, `unknown_490` (on `this` presumably); reads `currentFactors->sunVisibility`, `sunOrbit`, `sunOrbitAngle`, `timeProfileInstance`, `weatherProfileInstance->sunCeremonyDegMargin`.

## 14046dba0.cpp

`UWTACFactorsComponent::CanRecover()` returns `factorFloats.Num != 0`. It changes no fields.

## 14046dbb0.cpp

`UNextSingleton::CanSaveDependedInstancesInit()` returns `canSaveDependedInstancesInit`. It changes no fields.

## 14046dbc0.cpp

`UShiroBlueprint::CanSaveDependedInstancesInit()` calls `GetSingleton()` and returns `GetSingleton()->canSaveDependedInstancesInit`. It changes no fields.

## 14046dbe0.cpp

`ASubstancesAndEffects::CheckForSubstanceEffects(int32 index)` sets `allActive = true`, initializes a local `FTriggeredEffectSet effects` via `Init` (zeroes `Elements.Data/Num/Max`, `Bits.Secondary/NumBits/MaxBits`, `FirstFreeIndex = -1`, `NumFreeIndices = 0`, `Hash.Secondary = 0`, `HashSize = 0`), calls `GetTriggeredEffectsByIndex(index, effects)`, and when `EffectCount(effects) > 0` iterates each allocated effect via the bit iterator, setting `allActive = false` when `(Unknown_PointerMap*)ActiveEffects_raw)->Unknown_140475070(effect).Index == -1`, otherwise keeping `allActive`; then calls `Destroy(effects)` which sets `HashSize = 0`, frees `Hash.Secondary` when non-null, sets `Elements.Num = 0`, resizes elements to 0 via `ResizeSetElements` when `Max != 0`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, sets `Bits.NumBits = 0`, resizes bits to 0 via `ResizeBitArray` when `MaxBits != 0`, frees `Bits.Secondary` when non-null, frees `Elements.Data` when non-null; returns `allActive`. Field changes: none on `this`; only the local `effects` is mutated and destroyed.

## 14046fa60.cpp

`Unknown_14046fa60(Unknown_Values*& out, const Unknown_Source* source)` widens `out`'s eight float ranges `a`..`h` against `source->high->data` and `source->low->data`: for each field `X` in `a`..`h`, when `source->high->data->X > out->X` it sets `out->X = source->high->data->X`, and when `source->low->data->X < out->X` it sets `out->X = source->low->data->X`. Every field write is conditional on its own comparison; no condition limits the whole call.

## 140470470.cpp

`Unknown_140470470(UEB_Spirit** spirit, ASubstancesAndEffects* sae)` clamps `(*spirit)`'s spirit fields between `sae->MinValues->Spirit` and `sae->MaxValues->Spirit`: for `Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, `Enraged`, when `sae->MinValues->Spirit->X > (*spirit)->X` it sets `(*spirit)->X = sae->MinValues->Spirit->X`, and when `sae->MaxValues->Spirit->X < (*spirit)->X` it sets `(*spirit)->X = sae->MaxValues->Spirit->X`. Field changes: `(*spirit)->Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, `Enraged`; each write is conditional on its own min/max comparison.

## 140470690.cpp

`ASubstancesAndEffects::ClassInit()` calls `Unknown_14047bc60(FactorDefaults)`, calls `((Unknown_14047c040Class*)MinValues)->Unknown_14047c040()`, calls `MaxValues->InitBucketAsMinClamp()`, then loops `i` from 1 to `MaxSubstances` inclusive: for each `i` it initializes a local `FTriggeredEffectSet effects` via `Init`, calls `GetTriggeredEffectsByIndex(i, effects)`, and when `EffectCount(effects) > 0` it iterates all allocated effects via the bit iterator calling only `Advance(it.Bits)` (which clears the visited bit and seeks the next), then calls `Destroy(effects)` which sets `HashSize = 0`, frees `Hash.Secondary` when non-null, sets `Elements.Num = 0`, resizes elements to 0 via `ResizeSetElements` when `Max != 0`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, sets `Bits.NumBits = 0`, resizes bits to 0 via `ResizeBitArray` when `MaxBits != 0`, frees `Bits.Secondary` when non-null, frees `Elements.Data` when non-null. Field changes: `FactorDefaults` via `Unknown_14047bc60`, `MinValues` via `Unknown_14047c040`, `MaxValues` via `InitBucketAsMinClamp`; nothing else on `this`.

## 140470910.cpp

`Unknown_140470910(FUnknown_140470910* object)` clears `object->First` and `object->Second` via `Clear` (frees `list.Data` when non-null, then sets `Data = nullptr`, `Num = 0`, `Max = 0`), sets `Count = 0`, `Low = 1000000.0f`, `High = -1000000.0f`, `Bound = 1000000.0f`, `Zero = 0.0f`, `IndexX = 0`, `IndexY = 0`, `Position = 0.0f`, `Other = 0.0f`, `Flags[0..3] = true`, then creates five sub-objects: `Third = Create(Unknown_14045d3a0)`, `Fifth = Create(Unknown_14045d3a0)`, `Fourth = Create(Unknown_14045d3a0)`, `Sixth = Create(Unknown_14045d8f0)`, `Seventh = Create(Unknown_14045d640)`, where `Create` does `FMemory_Malloc(0xc8, 0)` and runs the constructor on the result when non-null, otherwise `nullptr`. Field changes: `First`, `Second`, `Count`, `Low`, `High`, `Bound`, `Zero`, `IndexX`, `IndexY`, `Position`, `Other`, `Flags[0..3]`, `Third`, `Fifth`, `Fourth`, `Sixth`, `Seventh`. Every write happens unconditionally.

## 140470a70.cpp

`Unknown_140470a70(void* self)` reads `row = *(int32*)self` and `col = *(int32*)(self + 4)`, computes `index = row * 9 + col`, reads `owner = *(uint8**)(self + 8)`, `table = *(uint8**)(owner + 8)`, `item = *(uint8**)(table + index * 8 + 0x78)`, then writes `item` at offset `0x10`, `*(void**)(item + 0x40)` at `0x18`, `*(void**)(item + 0x30)` at `0x20`, `*(void**)(item + 0x38)` at `0x28`, `*(void**)(item + 0x48)` at `0x30`, `*(void**)(item + 0x50)` at `0x38`. Field changes: `self + 0x10`, `0x18`, `0x20`, `0x28`, `0x30`, `0x38`. Every write happens unconditionally once called.

## 140470be0.cpp

`ATS_Manager::ConnectionRaided(int32 connectionIndex, float startTime, float gameTime, int32 depth)` reads `a = EntConnections.Data[connectionIndex].EntIndexA` and `b = EntConnections.Data[connectionIndex].EntIndexB`, builds `nameA`/`nameB` via `InitUndefinedName` (sets `Text.Data = 0`, `Num = 11`, `Max = 0`, grows via `TArrayWCharResizeGrow`, copies `L"Undefinded"` via `FMemoryCopy`), copies `EntrencesData.Data[TranslateActorToDataIndex(a)].EntrenceName` into `nameA` via `CopyFString` when `ValidateActorIndex(a)` is true, likewise for `nameB` when `ValidateActorIndex(b)` is true, calls `PrintRaidMessage(1, 0, nameA, nameB)`, calls `LogRaidAction(gameTime, 4, a, b, (float)connectionIndex)`, increments `LastRaidConnectionLoss`; when `AvailableConnectionUpgrades.Num >= 1` it computes `working` (only when `RespectWorkingHours == true` and `Unknown_141e3e440(startTime, 1.0f)` is within `[workStartDayFraction, workEndDayFraction]`), iterates each `upgrade` in `AvailableConnectionUpgrades`, `continue`s when `!Enabled`, computes `inUse` (via `Contains` on `upgrade.WorkingInConnections_raw` when `CanUpgradeBeUsedParallel`, or `upgrade.UsingConnectionIndex == connectionIndex` otherwise), `continue`s when `!inUse`; when `!CanUpgradeBeUsedParallel` it calls `LoseUpgrade(this, upgrade, gameTime, 5, connectionIndex)` when `working && AdditionalWorkersCount > 0`, or `LoseUpgrade(this, upgrade, gameTime, 6, connectionIndex)` when `!working && AdditionalWorkersCount == 0`, where `LoseUpgrade` sets `upgrade.DEARaided = true`, appends a `FTS_RaidLog` (`Timestamp = gameTime`, `TypeIndex = type`, `IndexA = connectionIndex`, `IndexB = upgrade.UpgradeIndex`, `adtValue = 0`) to `manager->RaidLog` (growing via `TArrayRaidLogResizeGrow` when `Num > Max`), and increments `manager->LastRaidUpgradeLoss`; then calls `Disconnect(upgrade, connectionIndex)` which sets `upgrade.UsingConnectionIndex = -1` when `!CanUpgradeBeUsedParallel`, or calls `Unknown_140489e50((FIntSet*)upgrade.WorkingInConnections_raw, index)` when the connection index is found in the set; after the loop calls `sub_1404ac320(this, connectionIndex)`, reads `chain = EntConnections.Data[connectionIndex].RaidChainIndex`, and when `EntConnections.Data[connectionIndex].Done == true && chain >= 1` calls `StartDEARaid(a, chain, gameTime)` when `!AlreadyRaided(RaidedEntrances, a)` and `StartDEARaid(b, chain, gameTime)` when `!AlreadyRaided(RaidedEntrances, b)`; finally frees `nameB.Text.Data` when non-null and `nameA.Text.Data` when non-null. Field changes: `LastRaidConnectionLoss`, `upgrade.DEARaided`, `upgrade.UsingConnectionIndex`, `manager->RaidLog` (Num/Data/Max), `manager->LastRaidUpgradeLoss`, `nameA.Text`, `nameB.Text` (allocated then freed); conditions gate nearly every step.

## 140471130.cpp

`ATS_Manager::CountParallelExecutionTest()` increments `ParallelMethodExecutionTest` by 1. Every write happens unconditionally.

## 1404718e0.cpp

`ATS_Manager::CreateUpgradesIndex()` casts `UpgradesIndex_raw` to `FIndexMap* map`, calls `Reset(map)` which sets `Num = 0`, resizes elements to 0 via `ResizeSetElements` when `Max != 0`, sets `FirstFreeIndex = -1`, `NumFreeIndices = 0`, sets `Flags.NumBits = 0`, resizes bits to 0 via `ResizeBitArray` when `MaxBits != 0`, writes -1 into every hash bucket; returns early when `AvailableConnectionUpgrades.Num < 1`; otherwise iterates each `upgrade` in `AvailableConnectionUpgrades` with a running `index` starting at 0, and when `!Contains(map, upgrade.UpgradeIndex)` it builds `FIndexPair pair = { &upgrade.UpgradeIndex, &index }` and calls `EmplaceUpgradeIndex(map, &id, &pair, nullptr)`; increments `index` each iteration. Field changes: `map->Num`, `map->FirstFreeIndex`, `map->NumFreeIndices`, `map->Flags`, `map->Hash` buckets (all via `Reset`), plus whatever `EmplaceUpgradeIndex` adds to `map`. The early return is conditional on `AvailableConnectionUpgrades.Num < 1`; the emplace is conditional on `!Contains(map, upgrade.UpgradeIndex)`.

## 140471a50.cpp

`Unknown_140471a50(FGridCell* self)` sets `self->left = (float)(self->startX * self->grid->cellWidth + self->grid->minX)`, `self->right = (float)((float)(self->cellX + 1) * self->grid->cellWidth + self->grid->minX)`, `self->top = (float)(self->startY * self->grid->cellHeight + self->grid->minY)`, `self->bottom = (float)((float)(self->cellY + 1) * self->grid->cellHeight + self->grid->minY)`, `self->firstX = self->cellX == 0`, `self->lastX = self->cellX >= 8`, `self->firstY = self->cellY == 0`, `self->lastY = self->cellY >= 8`. Every write happens unconditionally.

## 140473e40.cpp

`CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source)` copies all 20 perception fields from `source` to `*dest`: `innerType`, `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear`, `TimeMultiplier`, `FOVMultiplier`, `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna`. Every write happens unconditionally.

## 140474540.cpp

`ASubstancesAndEffects::DoBasicEffectTick(ATriggeredDrugEffect*& effect, float deltaTime)` adds `deltaTime` to `effect->InnerEffectTimer` and `effect->tickTime`, increments `effect->framesPassed` and `effect->nonCalcFramesCount`, then returns early when `!(effect->minTimeSkip > 0.0f && effect->minCalcFramesSkip > 1) && effect->framesPassed > 1 && effect->minTimeSkip > effect->tickTime && effect->nonCalcFramesCount < effect->minCalcFramesSkip`; otherwise it calls `effect->EffectTick(effect->tickTime)`, sets `effect->tickTime = 0.0f` and `effect->nonCalcFramesCount = 0`. Field changes: `InnerEffectTimer`, `tickTime`, `framesPassed`, `nonCalcFramesCount` always; `tickTime` and `nonCalcFramesCount` reset to 0 only when the early-return condition is false.

## 1404745f0.cpp

`sub_1404745f0(void* map, int32 expected)` casts `map` to `FSet*`, calls `FreeStringIntMap(map, expected)`, computes `desired = GetNumberOfHashBuckets(expected)`, and when `ShouldRehash(expected, hashSize, desired)` (i.e. `expected > 0 && (!hashSize || hashSize < desired || hashSize > desired)`) sets `hashSize = desired` and calls `Unknown_1402a3f20(map)`; otherwise it writes -1 into every bucket `GetAllocation(&set->Hash)[i & (hashSize - 1)]` for `i` in `0..hashSize`. Field changes: `set->HashSize` (maybe), and every hash bucket (either via rehash or via -1 writes).

## 140474a70.cpp

`AWorldTimeAndConditions::EnableWeatherSystem()` returns early when `earlyWSCeremonyEnd == true`; otherwise sets `earlyNiceWeatherEnabled = false`, `earlyWSCeremonyEnd = false`, reads `day = timeProfileInstance ? timeProfileInstance->iDay : 0` and `hour = GetCurrentFloatHour()`, sets `earlyWSEnabledDay = day` when `earlyWSEnabledDay == 0`, and sets `earlyWSEnabledHour = hour` when `earlyWSEnabledHour == 0.0f`. Field changes: `earlyNiceWeatherEnabled`, `earlyWSCeremonyEnd`, `earlyWSEnabledDay` (conditionally), `earlyWSEnabledHour` (conditionally).

## 140474c80.cpp

`AWorldTimeAndConditions::EndFog()` sets `currentFactors->fogState = false`. Every write happens unconditionally.

## 140474c90.cpp

`AWorldTimeAndConditions::EndRain()` reads `currentFactors` into `factors`, sets `factors->isRaining = false` and `factors->rainValue = 0.0f`. Every write happens unconditionally.

## 140474cb0.cpp

`Unknown_140474cb0Class::Unknown_140474cb0(Unknown_140474cb0Item* item, const float* point, int32 value)` computes `first = InLimits(point[0], firstMin, firstMax, firstNoMin, firstMax...)` — actually `InLimits(point[0], firstMin, firstMax, firstNoMin, firstNoMax)` and `second = InLimits(point[1], secondMin, secondMax, secondNoMin, secondNoMax)`, where `InLimits` returns true when `noLow && value <= high`, or `noHigh && value > low`, or `value > low && value <= high`; returns false when `first != true || second != true`. Otherwise it appends `item` to `items` via `ArrayAdd` (`list.Num++`, grow via `Unknown_1402ff420` when `Num > Max`, `Data[index] = element`), appends `value` to `values` via `ArrayAdd` with `TArrayFloatResizeGrow`, appends `false` to `flagged` when `!(item->flags & 1)` else `true` via `ArrayAdd` with `Unknown_14027e480`, calls `Unknown_14073e8e0(item, true)` into `result`, appends `result` to `results` via `ArrayAdd` with `Unknown_14027e480`, increments `count`, and returns true. Field changes: `items.Num/Data/Max`, `values.Num/Data/Max`, `flagged.Num/Data/Max`, `results.Num/Data/Max`, `count`; all only when the limits check passes. `item->flags` is read only.

## 140474e80.cpp

`UShiroBlueprint::FastProportions(float minTargetRange, float maxTargetRange, float workValue, bool unboundBounds, float minBaseRange, float maxBaseRange)` returns `Lerp(minTargetRange, maxTargetRange, InverseLerp(minBaseRange, maxBaseRange, workValue, unboundBounds))`. It changes no fields.

## 140475010.cpp

`ATS_Manager::FindConnectionIndex(int32 indexA, int32 indexB)` returns -1 when `EntConnections.Num < 1`; otherwise iterates `EntConnections.Data` from `conn` to `end = conn + arr.Num`, and returns `conn->ConnectionIndex` on the first entry where `(conn->EntIndexA == indexA && conn->EntIndexB == indexB) || (conn->EntIndexB == indexA && conn->EntIndexA == indexB)`; returns -1 if no match. It changes no fields.

## 140475070.cpp

`Unknown_PointerMap::Unknown_140475070(const void* key)` returns `FSetElementId{-1}` immediately when `Num - NumFreeIndices == 0`; otherwise it hashes the key with `HashCombine((uint32)((uint64)key >> 4), 0)`, walks the bucket chain starting at `GetBucket(Hash, hash, HashSize)` through `Data[i].HashNextId` while `i != -1`, and returns `FSetElementId{i}` on the first `Data[i].Key == key` match, or `FSetElementId{-1}` if none matches. It changes no fields.

## 140475180.cpp

`SubstanceFloatMapFindId(const void* mapPtr, FSetElementId* outId, class AActiveSubstance* key)` sets `outId->Index = -1` and returns `outId` when `map->Num - map->NumFreeIndices == 0`; otherwise it walks the hash chain from `GetTypedHash(map, PointerHash(key))` through `map->Data[i].HashNextId` while `i != -1`, sets `outId->Index = i` and returns `outId` on the first `map->Data[i].Key == key` match, or sets `outId->Index = -1` and returns `outId` if none matches. It writes `outId->Index` in all cases and reads the map's `Num`, `NumFreeIndices`, `HashSize`, `Data`, and `Hash_`.

## 1404754c0.cpp

`AHumanoidActor::GetTestInt()` returns `testInt`. It changes no fields.

## 140475630.cpp

`AHumanoidActor::GetAddictionDataLevel(int32 index, float level)` returns `AddictionData->GetDataLevel(index, level)`. It changes no fields itself; `GetDataLevel` may change fields.

## 140475790.cpp

`UEB_BaseFactors::GetAddictivnessFactor()` returns `addictiveness * Strength`. It changes no fields.

## 140475830.cpp

`AWorldTimeAndConditions::GetAnyTimeCloudsLevel(int32 index, float hour)` reads `weatherProfileInstance->rootHandler->seasonClouds.Data[index]` into `logger` and returns `logger->GetValueByHour(hour, true)`. It changes no fields.

## 140475b60.cpp

`ATS_TunnelEntrence::GetAvailableDestinations()` constructs a `TArray<ATS_TunnelEntrence*>` named `result`, sets `result.Data = 0`, `result.Num = 0`, `result.Max = 0`, and returns it. Field changes: `result.Data`, `result.Num`, `result.Max`.

## 140476250.cpp

`ALockpickPuzzle::GetBobbyPinAngle()` returns `bobbyPinAngle`. It changes no fields.

## 140476260.cpp

`ALockpickPuzzle::GetBobbyPinHealth()` returns `bobbyPinHealth`. It changes no fields.

## 140476270.cpp

`Unknown_140476270()` reads `GEngine->GameSingleton` into `obj`, and when `obj && IsChildOf(obj, UNextSingletonStaticClass()) && IsValidLowLevelFast(obj)` it returns `DayResult((UNextSingleton*)obj)`; otherwise it returns `0.0`. `DayResult` returns `0.0` unless `singleton->worldAssigned == true && singleton->WTAC` and `time = singleton->WTAC->timeProfileInstance` is non-null, in which case it calls `time->NormalizeTime()` and returns `iHour * DaysPerHour + iDay + iMinute * DaysPerMinute + iSec * DaysPerSecond`. Field changes: none by this function itself; `NormalizeTime` may change fields of the time profile.

## 140476370.cpp

`AWorldTimeAndConditions::GetCalcSunDistFactor(float value)` returns `value * value * value`. It changes no fields.

## 140476380.cpp

`AWorldTimeAndConditions::GetCalcSunDistanceFactor()` reads `currentFactors->sunOrbitDistance` into `distance` and returns `distance * distance * distance`. It changes no fields.

## 1404763a0.cpp

`AWorldTimeAndConditions::GetCloudLogger(int32 index)` returns `seasonClouds.Data[index]`. It changes no fields.

## 140476430.cpp

`ATS_Manager::GetConnectionMeterRate(int32 connectionIndex)` returns `0.0f` when `connectionIndex >= EntConnections.Num`; otherwise it copies `EntConnections.Data[connectionIndex]` into a local `conn` via `CopyConnectionData(&conn, ...)`, computes `rate = conn.CurrentHourCost / conn.CurrentDigSpeedPerHour + conn.CurrentMeterCost`, frees `conn.UpgradesLog.Data` when non-null and `conn.PayLog.Data` when non-null via `FMemoryFree`, and returns `rate`. Field changes: none on `this`; `conn.UpgradesLog.Data` and `conn.PayLog.Data` are freed (released) when non-null.

## 1404764b0.cpp

`Unknown_1404764b0(ATS_Manager* a1, void* a2)` calls `Unknown_1404764d0(a1, a2)` and returns `a2`. It reads nothing of `a1` and changes no fields itself; `Unknown_1404764d0` may change fields.

## 140476cf0.cpp

`AWorldTimeAndConditions::GetCurrentBrightness()` returns `currentFactors->brightnessLevel`. It changes no fields.

## 140476df0.cpp

`AWorldTimeAndConditions::GetCurrentCloudsSpeed()` computes `speed = InverseLerpUnclamped(0.0f, standardGametimeMultiplier, timeProfileInstance->iTimeMultiplier)` where `InverseLerpUnclamped(from, to, value)` returns `1.0f - (value - to) / (from - to)` when `from > to`, else `(value - from) / (to - from)`, and returns `speed * standardCloudSpeed`. It changes no fields.

## 140476f40.cpp

`UAbsorbedSubstance::GetCurrentConcentration(float currentTime)` returns `0.0f` when `stillEffective` is not true; otherwise computes `absorbDecompTime = (calcRateAbsorption + calcRateDecomposition) * (1.0f / 24.0f)` and `totalEndTime = calcRateExcretion * (1.0f / 24.0f) + absorbDecompTime + takenTime`, and when `totalEndTime > currentTime` it sets `stillEffective = false` and returns `0.0f`; otherwise it gets `absorbed = GetAbsorbedAmunt(currentTime)`, sets `decomposed = 0.0f` when `!(currentTime >= absorbDecompTime + takenTime)` else `decomposed = calcPower`, and returns `absorbed - decomposed`. Field changes: `stillEffective` (set to false only in the early-exit branch).

## 140477170.cpp

`ATriggeredDrugEffect::GetCurrentDayTime()` returns `gNextSingleton->WTAC->timeProfileInstance->dayFloatResult()` when `gNextSingleton->worldAssigned == 1 && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance`, else returns `0.0f`. It changes no fields itself; `dayFloatResult` may change fields.

## 1404771a0.cpp

`AWorldTimeAndConditions::GetCurrentFloatDay()` returns `timeProfileInstance->dayFloatResult()` when `timeProfileInstance` is non-null, else returns `0.0f`. It changes no fields itself; `dayFloatResult` may change fields.

## 1404771c0.cpp

`AWorldTimeAndConditions::GetCurrentFloatHour()` reads `hour = timeProfileInstance->iHour` and `seconds = (float)(int32)timeProfileInstance->iSec * (1.0f / 60.0f) + (float)timeProfileInstance->iMinute` when `timeProfileInstance != nullptr`, otherwise `hour = 0` and `seconds = 0.0f`, then returns `seconds * (1.0f / 60.0f) + (float)hour`. It changes no fields.

## 140477230.cpp

`AWorldTimeAndConditions::GetCurrentFloatMinute()` returns `(float)(int32)timeProfileInstance->iSec * (1.0f / 60.0f) + (float)timeProfileInstance->iMinute` when `timeProfileInstance` is non-null, else returns `0.0f`. It changes no fields.

## 140477270.cpp

`AWorldTimeAndConditions::GetCurrentFogLevel()` returns `0.0f` when `currentFactors->fogState != 1`; otherwise it returns `ApplyEarlyNiceWeather(currentFactors->fogLevel, earlyWSFogLevel)`. It changes no fields itself; `ApplyEarlyNiceWeather` may change `earlyWSCeremonyEnd`.

## 140477330.cpp

`AWorldTimeAndConditions::GetCurrentIntDay()` returns `timeProfileInstance->iDay` when `timeProfileInstance` is non-null, else returns `0`. It changes no fields.

## 140477350.cpp

`AWorldTimeAndConditions::GetCurrentIntHour()` returns `timeProfileInstance->iHour` when `timeProfileInstance` is non-null, else returns `0`. It changes no fields.

## 140477370.cpp

`AWorldTimeAndConditions::GetCurrentIntMinute()` returns `timeProfileInstance->iMinute` when `timeProfileInstance` is non-null, else returns `0`. It changes no fields.

## 140477390.cpp

`AWorldTimeAndConditions::GetCurrentIntSeconds()` returns `(int32)timeProfileInstance->iSec` when `timeProfileInstance` is non-null, else returns `0`. It changes no fields.

## 1404774a0.cpp

`AWorldTimeAndConditions::GetCurrentMoonPhase()` returns `Unknown_141e3e440(timeProfileInstance->dayFloatResult(), moonPhaseLength)` when `timeProfileInstance != 0`, else returns `Unknown_141e3e440(0.0f, moonPhaseLength)`. It changes no fields itself; `Unknown_141e3e440` may change fields.

## 1404774f0.cpp

`AWorldTimeAndConditions::GetCurrentMoonShadows()` computes `moonTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5)`, returns `moonTime >= 2000.0f` when `moonTime > 400.0f`, otherwise returns `true`. It changes no fields itself; `GetCurrentFloatHour` and `EvalTimeCurve` may change fields.

## 140477630.cpp

`ALockpickPuzzle::GetCurrentResistance()` reads `margin = difficultyAngleMargins.Data[difficultyLevel]` and returns `0.0f` when `bobbyPinAngle >= targetedBobbyPinAngle - margin && !(bobbyPinAngle > targetedBobbyPinAngle + margin)`; otherwise it computes `minAngle = targetedBobbyPinAngle - difficultyRotationMarginBefore.Data[difficultyLevel]`, and when `bobbyPinAngle >= minAngle` it computes `maxAngle = targetedBobbyPinAngle + difficultyRotationMarginAfter.Data[difficultyLevel]` and returns `1.0f - LockpickRangeFactor(minAngle, targetedBobbyPinAngle, maxAngle, bobbyPinAngle, 0.0f)` when `!(bobbyPinAngle > maxAngle)`; otherwise it returns `1.0f`. It changes no fields itself; `LockpickRangeFactor` may change fields.

## 1404776d0.cpp

`AWorldTimeAndConditions::GetCurrentShadowSettings(bool& sunShadows, bool& moonShadows)` computes `sunTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5)`, sets `sunShadows = sunTime >= sunrise_UltraSkyTime && !(sunTime > sunset_UltraSkyTime)`, recomputes `moonTime` with the same `EvalTimeCurve` call, sets `moonShadows = !(moonTime > 400.0f) || moonTime >= 2000.0f`, then sets `moonReportedShadows = moonShadows` and `sunReportedShadows = sunShadows`. Every output is written unconditionally once called.

## 1404777a0.cpp

`AWorldTimeAndConditions::GetCurrentStarsIntensity()` returns `currentFactors->starsIntensity`. It changes no fields.

## 1404777b0.cpp

`AWorldTimeAndConditions::GetCurrentSunAngle()` returns `currentFactors->sunOrbitAngle`. It changes no fields.

## 1404777c0.cpp

`AWorldTimeAndConditions::GetCurrentSunDistance()` returns `currentFactors->sunOrbitDistance`. It changes no fields.

## 1404777d0.cpp

`AWorldTimeAndConditions::GetCurrentSunOrbit()` returns `currentFactors->sunOrbit`. It changes no fields.

## 1404777e0.cpp

`AWorldTimeAndConditions::GetCurrentSunPower()` returns `currentFactors->sunPower`. It changes no fields.

## 1404777f0.cpp

`AWorldTimeAndConditions::GetCurrentSunShadows()` computes `sunTime = EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5)`, returns `!(sunTime > sunset_UltraSkyTime)` when `sunTime >= sunrise_UltraSkyTime`, otherwise returns `false`. It changes no fields itself; `GetCurrentFloatHour` and `EvalTimeCurve` may change fields.

## 140477850.cpp

`AWorldTimeAndConditions::GetCurrentTimeForUltraSky()` returns `EvalTimeCurve(GetCurrentFloatHour(), 0.0f, 24.0f, shadowCurveTimes, shadowCurveValues, 5)`. It changes no fields itself; `GetCurrentFloatHour` and `EvalTimeCurve` may change fields.

## 140477890.cpp

`ATimeProfile::GetCurrentTimeMultiplier()` returns `iTimeMultiplier`. It changes no fields.

## 1404778a0.cpp

`Unknown_14047b1a0Class::Unknown_1404778a0(int32 first, int32 second, FTriggeredEffectSet fallback)` returns `fallback` when `!Unknown_14047b1a0(first, second)`; otherwise it reads `row = FindPair(rows, first)->Value` and returns `values.Data[FindPair(columns.Data[row], second)->Value]`. `FindPair` returns `0` when `map.Elements.Num - map.NumFreeIndices == 0` or when no chain entry matches `key`, otherwise it returns `&map.Elements.Data[id.Index]` walking the hash chain from `GetTypedHash(map, key)` through `HashNextId` while `id.Index != -1`. `GetTypedHash` indexes `GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)]`, where `GetAllocation` picks `SecondaryData` when non-null else `&InlineData`. Field changes: none by this function itself; `Unknown_14047b1a0` may change fields.

## 140477a40.cpp

`Unknown_14047b1a0Class::Unknown_140477a40(int32 first, int32 second, bool fallback)` returns `fallback` when `!Unknown_14047b1a0(first, second)`; otherwise it reads `row = FindPair(rows, first)->Value` and returns `values.Data[FindPair(columns.Data[row], second)->Value]`. `FindPair` returns `0` when `map.Elements.Num - map.NumFreeIndices == 0` or when no chain entry matches `key`, otherwise it returns `&map.Elements.Data[id.Index]` walking the hash chain from `GetTypedHash(map, key)` through `HashNextId` while `id.Index != -1`. `GetTypedHash` indexes `GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)]`, where `GetAllocation` picks `SecondaryData` when non-null else `&InlineData`. Field changes: none by this function itself; `Unknown_14047b1a0` may change fields.

## 140477b50.cpp

`ATS_TunnelEntrence::GetDataIndex()` returns `ManagerDataIndex`. It changes no fields.

## 1404782e0.cpp

`Unknown_1404782e0(ATS_Manager* aThis, Out* out)` sets `out->f00 = nullptr`, `out->f08 = nullptr`, `out->f20 = nullptr`, `out->f28 = nullptr`, `out->i30 = -1`, `out->i34 = 0`, `out->f40 = nullptr`, `out->i48 = 0`, calls `sub_140466f80(out, aThis->EntrancesIndex_raw)`, and returns `out`. Field changes: `out->f00`, `f08`, `f20`, `f28`, `i30`, `i34`, `f40`, `i48`, plus whatever `sub_140466f80` writes.

## 140478530.cpp

`UWTACFactorsComponent::GetFactorFloatData(int32 index)` returns `factorFloats.Data[index]`. It changes no fields.

## 140478540.cpp

`UAbsorbedSubstance::GetFirstPowerMomentTime()` returns `0.0f`. It changes no fields.

## 140478550.cpp

`AWorldTimeAndConditions::GetFogLogger(int32 index)` returns `seasonHeatProfile.Data[index]` (the comment notes the game reads the list the header calls `seasonHeatProfile`, and the two getters were mixed up). It changes no fields.

## 140478560.cpp

`AWorldTimeAndConditions::GetFromSaveSpace(int32 index)` returns `currentFactors->factorFloats.Data[index]`. It changes no fields.

## 140478580.cpp

`UCepWeatherComponent::Unknown_140478580(int32 day, int32 type, float progress)` switches on `type`: case 0 returns `seasonBasicTemperature.Data[day]`; case 1 returns `seasonMinTemperature.Data[day]`; case 2 returns `seasonMaxTemperature.Data[day]`; case 3 returns `sunDataSunrises.Data[day]`; case 4 returns `sunDataSunsets.Data[day]`; case 5 returns `sunDataNoons.Data[day]`; case 6 returns `sunOrbitData.Data[day]`; case 7 returns `sunOrbitDistanceData.Data[day]`; case 8 returns `seasonRainChance.Data[day]`; case 9 returns `seasonRainDensity.Data[day]`; case 10 returns `seasonStormChance.Data[day]`; default handles `type >= 11 && type <= 14` by computing `a = Unknown_140478580(day, 3, 0.0f)`, `b = Unknown_140478580(day, 4, 0.0f)`, `c = Unknown_140478580(day, 5, 0.0f)`, `diff = b - c`, then: type 11 returns `a - (c - a) * progress`; type 12 returns `progress * 0.5f * diff + a`; type 13 returns `diff * progress + b`; type 14 returns `b - progress * 0.5f * diff`; any other `type` returns `0.0f`. It changes no fields; it recurses on itself for types 11-14.

## 140478790.cpp

`Unknown_140478790(void* obj)` returns `*(uint64*)((uint8*)obj + 0x330)`. It changes no fields.

## 1404787a0.cpp

`AWorldTimeAndConditions::GetHeatLogger(int32 index)` returns `seasonFogLevels.Data[index]` (the comment notes the game has the heat getter read the fog list and vice versa). It changes no fields.

## 1404787b0.cpp

`ASeasonAstralProfile::GetHeatPower()` reads `star = manipulationAstralObject` and returns `0.0f` when `!star`; otherwise it returns `1.0f / (star->isEmmitingEnergy == true ? star->heatEmmitingPerc * star->emmitPower : 0.0f)` — the comment notes the game divides by zero when the star emits no energy. It changes no fields.

## 140478800.cpp

`USeasonAstralComponent::GetHeatPower()` reads `star = manipulationAstralObject` and returns `0.0f` when `!star`; otherwise it returns `1.0f / (star->isEmmitingEnergy == true ? star->heatEmmitingPerc * star->emmitPower : 0.0f)` — the comment notes the game divides by zero when the star emits no energy. It changes no fields.

## 140478850.cpp

`AWorldTimeAndConditions::GetInitiationState()` returns `initiationState`. It changes no fields.

## 140478860.cpp

`ABU_UpgradeLineActor::GetLevelPrice(int32 level)` sets `price = 0.0f`; when `UpgradesSettings.Num >= 1` it iterates each `bridge` in `UpgradesSettings`, and skips the bridge (continues) when `*(const int32*)(bridge.TargetStaticMeshes_raw + 0x8) - *(const int32*)(bridge.TargetStaticMeshes_raw + 0x34) < 1` or `*(const int32*)(bridge.UpgradeDetails_raw + 0x8) - *(const int32*)(bridge.UpgradeDetails_raw + 0x34) < 1`; otherwise it reads `details` from `bridge.UpgradeDetails_raw` as `FDetailsSet` and iterates each allocated `actor` via the bit iterator, skipping (`continue`) when `actor->ChangesSet.Num < 1`; otherwise it iterates each `change` in `actor->ChangesSet` and when `change.UpgradeLevel == level` adds `change.Price` to `price`. It returns `price`. Field changes: none by this function itself; reads `UpgradesSettings.Num`, `bridge.TargetStaticMeshes_raw`, `bridge.UpgradeDetails_raw`, `details.AllocationFlags.NumBits`, `actor->ChangesSet.Num`, `change.UpgradeLevel`, `change.Price`.

## 140478b70.cpp

`USeasonAstralComponent::GetMaxHeigthTime()` returns `sunHourCenter`. It changes no fields.

## 140478b80.cpp

`ABU_UpgradeDetails::GetMaxUpgradeLevel()` sets `maxLevel = 0`; returns `0` when `ChangesSet.Num < 1`; otherwise iterates each `change` in `ChangesSet` and when `change.UpgradeLevel > maxLevel` sets `maxLevel = change.UpgradeLevel`; returns `maxLevel`. Field changes: none.

## 140478eb0.cpp

`AWorldTimeAndConditions::GetMoonOrbitAngle()` returns `currentFactors->moonOrbitAngle`. It changes no fields.

## 140478ec0.cpp

`AWorldTimeAndConditions::GetMoonOrbitProgress()` returns `currentFactors->moonOrbit`. It changes no fields.

## 140478ed0.cpp

`UDayConditionsLogger_UE::GetNextIndex(int32 index, int32 step)` sets `step = 1` when `step == 0`; computes `length = markupsPerHour * hoursCount` and `next = index + step`; when `step > 0` it subtracts `length` from `next` while `next >= length`; otherwise it adds `length` to `next` while `next < 0`; returns `next`. Field changes: none; reads `markupsPerHour`, `hoursCount`.

## 140478f10.cpp

`Unknown_140478f10(bool& isValid)` sets `isValid = false`; reads `obj = GEngine->GameSingleton`; when `obj && IsChildOf(obj, UNextSingletonStaticClass()) && IsValidLowLevelFast(obj)` it sets `isValid = true` and returns `(UNextSingleton*)obj`; otherwise it returns `0`. Field changes: `isValid` is written; `IsChildOf` reads `obj->ClassPrivate + 0x88` and `targetChain->NumClassBasesInChainMinusOne` / `ClassBaseChainArray`.

## 140478f90.cpp

`ATS_Manager::GetNotPayedDistance(int32 connectionIndex)` returns `-1.0f` when `connectionIndex >= EntConnections.Num`; otherwise it copies `EntConnections.Data[connectionIndex]` into a local `conn` via `CopyConnectionData(&conn, ...)`, computes `distance = conn.TotalDistance - conn.DugDistance`, frees `conn.UpgradesLog.Data` when non-null and `conn.PayLog.Data` when non-null via `FMemoryFree`, and returns `distance`. Field changes: none on `this`; `conn.UpgradesLog.Data` and `conn.PayLog.Data` are freed (released) when non-null.

## 140479010.cpp

`USeasonAstralComponent::GetOrbitDistanceTarget()` returns `baseDistance`. It changes no fields.

## 140479020.cpp

`USeasonAstralComponent::GetOrbitTarget()` returns `orbitToSurfaceAngle`. It changes no fields.

## 1404790d0.cpp

`AActiveSubstance::GetPurityFactor()` computes `alpha = InverseLerpUnclamped(neutralPurityPoint, goodPurityPoint, BaseFactors->purity)` where `InverseLerpUnclamped(from, to, value)` returns `1.0f - (value - to) / (from - to)` when `from > to`, else `(value - from) / (to - from)`, and returns `Lerp(1.0f, 2.0f, alpha)`. It changes no fields.

## 140479130.cpp

`UAbsorbedSubstance::GetPurityFactor()` returns `drugPointer->GetPurityFactorIn(takenBase->purity)`. It changes no fields itself; `GetPurityFactorIn` may change `pruityDebug`.

## 140479150.cpp

`UAbsorbedSubstanceComp::GetPurityFactor()` returns `drugPointer->GetPurityFactorIn(takenBase->purity)`. It changes no fields itself; `GetPurityFactorIn` may change `pruityDebug`.

## 140479170.cpp

`AActiveSubstance::GetPurityFactorIn(float purity)` computes `alpha = InverseLerpUnclamped(neutralPurityPoint, goodPurityPoint, purity)`, sets `pruityDebug = Lerp(1.0f, 2.0f, alpha)`, and returns `pruityDebug`. Field changes: `pruityDebug`.

## 1404791e0.cpp

`AActiveSubstance::GetQualityFactor()` reads `quality = BaseFactors->Quality`, computes `alpha = InverseLerpUnclamped(neutralQualityPoint, goodQualityPoint, quality)`, sets `qualityDebug = Lerp(1.0f, 2.0f, alpha)`, and returns `qualityDebug`. Field changes: `qualityDebug`.

## 140479260.cpp

`UAbsorbedSubstance::GetQualityFactor()` reads `quality = takenBase->Quality`, `good = drugPointer->goodQualityPoint`, `neutral = drugPointer->neutralQualityPoint`, computes `alpha = 1.0f - (quality - good) / (neutral - good)` when `neutral > good`, else `alpha = (quality - neutral) / (good - neutral)`, and returns `Lerp(1.0f, 2.0f, alpha)`. It changes no fields.

## 1404792d0.cpp

`UAbsorbedSubstanceComp::GetQualityFactor()` reads `quality = takenBase->Quality`, `good = drugPointer->goodQualityPoint`, `neutral = drugPointer->neutralQualityPoint`, computes `alpha = 1.0f - (quality - good) / (neutral - good)` when `neutral > good`, else `alpha = (quality - neutral) / (good - neutral)`, and returns `Lerp(1.0f, 2.0f, alpha)`. It changes no fields.

## 140479340.cpp

`AActiveSubstance::GetQualityFactorIn(float quality)` computes `alpha = InverseLerpUnclamped(neutralQualityPoint, goodQualityPoint, quality)` where `InverseLerpUnclamped(from, to, value)` returns `1.0f - (value - to) / (from - to)` when `from > to`, else `(value - from) / (to - from)`, and returns `Lerp(1.0f, 2.0f, alpha)`. It changes no fields.

## 1404793a0.cpp

`ATS_Manager::GetRaidDeepSeek(int32 index)` reads `count = DEARaidSeekDeep.Num`; when `count >= 1`, it clamps `index = count - 1` when `index >= count` and returns `DEARaidSeekDeep.Data[index]`; otherwise it returns `DEARaidSeekBaseDeep`. It changes no fields.

## 1404793d0.cpp

`ATS_Manager::GetRaidSpeedSeek(int32 depth)` returns `DEARaidSeekSpeedMetersPerGameHour` when `DEARaidSeekSpeed.Num < 1`; otherwise it clamps `depth = DEARaidSeekSpeed.Num - 1` when `depth >= DEARaidSeekSpeed.Num` and returns `DEARaidSeekSpeed.Data[depth]`. It changes no fields.

## 140479400.cpp

`AWorldTimeAndConditions::GetRainLogger(int32 index)` returns `seasonRainDetails.Data[index]`. It changes no fields.

## 1404794b0.cpp

`UShiroBlueprint::GetSAE()` returns `GetSingleton()->SAE`. It changes no fields itself; `GetSingleton` may change fields.

## 1404794d0.cpp

`ALockpickPuzzle::GetScrewDriverAngle()` returns `screwDriverAngle`. It changes no fields.

## 1404796c0.cpp

`ASubstancesAndEffects::GetSubstanceEffects(AActiveSubstance* substance, FTriggeredEffectSet& effects)` calls `GetTriggeredEffectsByIndex(substance->innerIndex, effects)`. It changes no fields itself; `GetTriggeredEffectsByIndex` writes `effects`.

## 1404796d0.cpp

`ASubstancesAndEffects::GetTriggeredEffectsByIndex(int32 index, FTriggeredEffectSet& out)` switches on `index`: cases 1-11 copy the corresponding `TDES_*_raw` into `out` via `sub_140466a60(&out, TDES_*_raw)`; the default case initializes a local `empty` via `Init` (zeroes `Elements.Data/Num/Max`, `Bits.Secondary/NumBits/MaxBits`, `FirstFreeIndex = -1`, `NumFreeIndices = 0`, `Hash.Secondary = 0`, `HashSize = 0`), calls `MoveSet(out, empty)` (which calls `sub_140467110(&out, &empty)`, moves the hash via `MoveHash` — setting `to.Inline = from.Inline` when `!from.Secondary`, freeing `to.Secondary` when non-null, stealing `from.Secondary` into `to.Secondary` and nulling `from.Secondary`, setting `to.HashSize = from.HashSize` and `from.HashSize = 0` when `&to != &from`), then calls `Destroy(empty)` which sets `HashSize = 0`, frees `empty.Hash.Secondary` when non-null, sets `empty.Elements.Num = 0`, resizes elements to 0 via `ResizeSetElements` when `Max != 0`, sets `empty.FirstFreeIndex = -1`, `empty.NumFreeIndices = 0`, sets `empty.Bits.NumBits = 0`, resizes bits to 0 via `ResizeBitArray` when `MaxBits != 0`, frees `empty.Bits.Secondary` when non-null, frees `empty.Elements.Data` when non-null). For cases 1-11, `out` is overwritten by `sub_140466a60` (copy assignment of the set). Field changes: `out` is fully replaced in every branch; `empty` is temporary and destroyed.

## 140479910.cpp

`ASubstancesAndEffects::GetSubstanceGenericData(int32 substanceIndex, int32 dataType, float defaultValue)` reads `sub = GetSubstanceByIndex(substanceIndex)` and returns `defaultValue` when `!sub`; otherwise it switches on `dataType`: case 1 returns `sub->fullAddictionAchiveIn`; case 2 returns `sub->fullToleranceAchiveIn`; case 3 returns `sub->maxToleranceFactor`; default returns `defaultValue`. It changes no fields itself; `GetSubstanceByIndex` may change fields.

## 140479990.cpp

`UDayConditionsLogger_UE::GetSum(int32 index)` sets `sum = 0.0f`; when `index >= 0` it adds `vals.Data[i]` to `sum` for `i` from 0 to `index` inclusive; otherwise it computes `count = hoursCount * markupsPerHour` and adds `vals.Data[i]` to `sum` for `i` from 0 to `count - 1`; returns `sum`. Field changes: none; reads `vals.Data`, `hoursCount`, `markupsPerHour`.

## 140479b30.cpp

`AWorldTimeAndConditions::GetSunLigthPower()` returns `200000.0f` when `!sunBaseInstance`; otherwise it computes `sun = 1.0f - GetCurrentCloudsLevel()`, clamps `sun = 0.01f` when `sun < 0.01f`, and returns `sun * sunBaseInstance->ligthPower`. It changes no fields itself; `GetCurrentCloudsLevel` may change fields.

## 140479b90.cpp

`UWTACFactorsComponent::GetSunOrbitAbsoluteDeg()` returns `0.0f` when `sunOrbit <= -1.0f`; returns `360.0f` when `sunOrbit >= 1.0f`; otherwise it computes `progress = (sunOrbit - (-1.0f)) * 0.5f`, returns `0.0f` when `progress <= 0.0f`, returns `360.0f` when `progress >= 1.0f`, otherwise returns `progress * 360.0f`. It changes no fields.

## 140479bf0.cpp

`AWorldTimeAndConditions::GetSunPower()` returns `2000.0f` when `!sunBaseInstance`; returns `0.0f` when `sunBaseInstance->isEmmitingEnergy != true`; otherwise returns `(1.0f - GetCurrentCloudsLevel()) * sunBaseInstance->emmitPower`. It changes no fields itself; `GetCurrentCloudsLevel` may change fields.

## 140479c50.cpp

`AWorldTimeAndConditions::GetSunPowerAfterBounced(float angle)` sets `direct = 0.0f` and `reflected = 0.0f`; when `angle <= 0.0f` both stay `0.0f`; otherwise it sets `direct = 1.0f` when `angle >= 1.0f / 0.016f` else `direct = angle * 0.016f`, and sets `reflected = 0.5f` when `angle >= 90.0f` else `reflected = angle * (1.0f / 180.0f)`; returns `direct + reflected`. It changes no fields.

## 140479cb0.cpp

`ASeasonAstralProfile::GetSunriseTime()` returns `sunHourCenter - sunHours * 0.5f`. It changes no fields.

## 140479cd0.cpp

`USeasonAstralComponent::GetSunriseTime()` returns `sunHourCenter - sunHours * 0.5f`. It changes no fields.

## 140479cf0.cpp

`ASeasonAstralProfile::GetSunsetTime()` returns `sunHourCenter + sunHours * 0.5f`. It changes no fields.

## 140479d10.cpp

`USeasonAstralComponent::GetSunsetTime()` returns `sunHours * 0.5f + sunHourCenter`. It changes no fields.

## 140479d30.cpp

`UNextSingleton::GetTSManager()` returns `TSManager`. It changes no fields.

## 140479f30.cpp

`AHumanoidActor::GetToleranceDataLevel(int32 index, float level)` returns `ToleranceData->GetDataLevel(index, level)`. It changes no fields itself; `GetDataLevel` may change fields.

## 140479f40.cpp

`UHumanoidComponent::GetToleranceFactor(class AActiveSubstance* substance)` reads `value = 0.0f` when `!SubstanceFloatMapContains(toleranceList_raw, substance)` else `value = FindPairInSubstanceFloatMap(toleranceList_raw, substance)->Value`; then computes `alpha` from `value` and `substance->fullToleranceAchiveIn`: `alpha = 1.0f - InverseLerp(substance->fullToleranceAchiveIn, 0.0f, value, false)` when `fullToleranceAchiveIn < 0.0f`; `alpha = 0.0f` when `value <= 0.0f`; `alpha = 1.0f` when `value >= fullToleranceAchiveIn`; otherwise `alpha = value / fullToleranceAchiveIn`; returns `Lerp(0.0f, substance->maxToleranceFactor, alpha)`. `SubstanceFloatMapContains` calls `SubstanceFloatMapFindId` and checks `Index != -1`; `FindPairInSubstanceFloatMap` calls `SubstanceFloatMapFindId` and returns `&(*(FSubstanceFloatElement* const*)map)[id.Index]` when `id.Index != -1` else `0`. It changes no fields itself; `SubstanceFloatMapFindId` writes `outId->Index`.

## 14047a010.cpp

`UHumanoidComponent::GetToleranceFactorIn(AActiveSubstance* substance, float value)` computes `alpha` from `value` and `substance->fullToleranceAchiveIn`: `alpha = 1.0f - InverseLerp(substance->fullToleranceAchiveIn, 0.0f, value, false)` when `fullToleranceAchiveIn < 0.0f`; `alpha = 0.0f` when `value <= 0.0f`; `alpha = 1.0f` when `value >= fullToleranceAchiveIn`; otherwise `alpha = value / fullToleranceAchiveIn`; returns `Lerp(0.0f, substance->maxToleranceFactor, alpha)`. It changes no fields.

## 14047a080.cpp

`UHumanoidComponent::GetToleranceLevel(class AActiveSubstance* substance)` returns `0.0f` when `!SubstanceFloatMapContains(toleranceList_raw, substance)`, otherwise returns `FindPairInSubstanceFloatMap(toleranceList_raw, substance)->Value`. `SubstanceFloatMapContains` calls `SubstanceFloatMapFindId` and checks `Index != -1`; `FindPairInSubstanceFloatMap` calls `SubstanceFloatMapFindId` and returns `&(*(FSubstanceFloatElement* const*)map)[id.Index]` when `id.Index != -1` else `0`. It changes no fields itself; `SubstanceFloatMapFindId` writes `outId->Index`.

## 14047ad70.cpp

`ABU_UpgradeLineActor::GetUpgradeCost(int32 level)` returns `GetLevelPrice(level)`. It changes no fields itself; `GetLevelPrice` may change fields (it only reads, per part 26).

## 14047ad80.cpp

`ATS_Manager::GetUpgradeByIndex(int32 upgradeIndex)` reads `indices` from `UpgradesIndex_raw` as `FIndexMap`, finds `FindPair(indices, upgradeIndex)` which returns `0` when `map.Elements.Num - map.NumFreeIndices == 0` or when no chain entry matches `key` (walking from `GetTypedHash(map, key)` through `HashNextId` while `id.Index != -1`), otherwise returns `&map.Elements.Data[id.Index]`; then calls `CopyUpgrade(result, AvailableConnectionUpgrades.Data[pair->Value])` which copies every scalar field of `FTS_ConnectionWorkUpgrade` (`calcDigSpeed`, `UpgradeIndex`, `forceBuild`, `UpgradePrice`, `UpgradePriceForAlreadyDugMeter`, `UnlockProgress`, `CheckForDistance`, `MinUnlockDistance`, `AdditionalWorkersCount`, `AdditionalWorkersEfficiency`, `AdditionalCostPerHour`, `AdditionalCostPerMeter`, `DEARaidSeekSpeedFactor`, `WorkersWalkSpeedFactor`, `WorkProlongFactor`, `CanUpgradeBeUsedParallel`, `CanUpgradeBeCancelled`, `DEARaided`, `DEARecoveryPossible`, `DEARecoveryCost`, `Enabled`, `UsingConnectionIndex`), copy-constructs `result.UpgradeName` from `in.UpgradeName` via `FStringCopyConstruct`, zeroes the `WorkingInConnections_raw` set (`Data = 0`, `Num = 0`, `Max = 0`, `SecondaryFlags = 0`, `NumBits = 0`, `MaxBits = 0`, `FirstFreeIndex = -1`, `NumFreeIndices = 0`, `SecondaryHash = 0`, `HashSize = 0`), then calls `Unknown_140466800(&set, &in_set)` to copy the set; returns `result` by value. `FindPair` returning `0` would be a null dereference — no guard. Field changes: `result` (local, fully written); `Unknown_140466800` mutates its `to` argument.

## 14047aef0.cpp

`ATS_Manager::GetUpgradeDataReferenced(int32 upgradeIndex)` reads `map` from `UpgradesIndex_raw` as `FUpgradeIndexMap`, calls `FindUpgradePair(map, upgradeIndex)` which returns `nullptr` when `map.Num - map.NumFreeIndices == 0` or when no chain entry matches `key` (walking from `GetAllocation(map.Hash)[(map.HashSize - 1) & key]` through `map.Data[id.Index].HashNextId` while `id.Index != -1`), otherwise returns `&map.Data[id.Index]`; returns `AvailableConnectionUpgrades.Data[pair->Value]` by reference. `FindUpgradePair` returning `nullptr` would be a null dereference — no guard. It changes no fields itself; `GetAllocation` picks `Secondary` when non-null else `&Inline`.

## 14047af70.cpp

`UDayConditionsLogger_UE::GetValueByHour(float hour, bool interpolate)` sets `tempDebProgress = hour`; computes `rem = hour` and `hourIndex = 0`, decrementing `rem` by 1.0f and incrementing `hourIndex` while `rem > 1.0f`; computes `subIndex = 0`, subtracting `markupHourStep` from `rem` and incrementing `subIndex` while `rem > markupHourStep`; sets `ttIndex1 = (float)(hourIndex * markupsPerHour + subIndex)` and `idx1 = (int32)ttIndex1`; when `interpolate == true` it computes `totalCount = hoursCount * markupsPerHour`, `next = idx1 + 1`, subtracts `totalCount` from `next` while `next >= totalCount`, sets `ttIndex2 = (float)next`, `idx2 = (int32)ttIndex2`, computes `alpha = InverseLerpClamped(0.0f, markupHourStep, hour - (float)idx1 * markupHourStep)` where `InverseLerpClamped` returns `1.0f - InverseLerp(to, from, value, false)` when `!(to >= from)`, `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`, and returns `Lerp(vals.Data[idx1], vals.Data[idx2], alpha)`; otherwise returns `vals.Data[idx1]`. Field changes: `tempDebProgress` is set; `ttIndex1`/`ttIndex2` are presumably member fields set but not otherwise used here (they appear as locals per the decomp but named like members — treated as writes to whatever they are). It reads `markupsPerHour`, `hoursCount`, `markupHourStep`, `vals.Data`.

## 14047b0c0.cpp

`UDayConditionsLogger_UE::GetValueByIndex(int32 index)` returns `vals.Data[index]`. It changes no fields.

## 14047b0d0.cpp

`UDayConditionsLogger_UE::GetValuesLength()` returns `markupsPerHour * hoursCount`. It changes no fields.

## 14047b0e0.cpp

`UShiroBlueprint::GetWTAC()` returns `GetSingleton()->WTAC`. It changes no fields itself; `GetSingleton` may change fields.

## 14047b100.cpp

`ATS_Manager::GlobalRaidStart(int32 entranceIndex, int32 raidLevel, float raidTime)` computes `seekDeep` from `DEARaidSeekDeep.Data[raidLevel]` (clamped to `DEARaidSeekDeep.Num - 1` when `raidLevel >= DEARaidSeekDeep.Num`) when `DEARaidSeekDeep.Num >= 1`, otherwise `seekDeep = DEARaidSeekBaseDeep`; sets `raidDifficultyLevel = raidLevel`; when `!HasCooldownLock` sets `LastRaidConnectionLoss = 0`, `LastRaidEntrancesLoss = 0`, `LastRaidUpgradeLoss = 0`; then calls `StartDEARaid(entranceIndex, seekDeep, raidTime)`. Field changes: `raidDifficultyLevel`, `LastRaidConnectionLoss`, `LastRaidEntrancesLoss`, `LastRaidUpgradeLoss` (conditionally).

## 14047b160.cpp

`ABU_UpgradeLineActor::HasAllUpgrades()` returns `false` when `IsAvailable() != true`; otherwise returns `CurrentLevel == MaxLevel`. It changes no fields itself; `IsAvailable` may change fields.

## 14047b190.cpp

`ALockpickPuzzle::HasBoobyPinBroke()` returns `boobyPinBroke`. It changes no fields.

## 14047b1a0.cpp

`Unknown_14047b1a0Class::Unknown_14047b1a0(int32 first, int32 second)` returns `false` when `!rows.Contains(first)`; otherwise it reads `rows[first]` into a row index and returns `columns.Data[row].Contains(second)`. `Contains` returns `false` when `Elements.Num - NumFreeIndices == 0`; otherwise it walks the hash chain from `*(Hash.GetAllocation() + (key & (HashSize - 1)))` through `HashNextId` while `id.Index != -1`, returning true on the first `Key == key` match. `GetAllocation` picks `SecondaryData` when non-null else `&InlineData`. Field changes: none.

## 14047b2d0.cpp

`ATS_Manager::HasEntrenceRegistered(FString name)` calls `StringIntMapFindId(EntrancesIndex_raw, &id, &name)` and returns `id.Index != -1`; then frees `name.Text.Data` via `FMemoryFree` when non-null. Field changes: `name.Text.Data` is freed (released). No condition limits the lookup itself; only the free is guarded by null.

## 14047b320.cpp

`ATS_Manager::HasEntrenceRegisteredByActor(class ATS_TunnelEntrence* const& entranceActor)` reads `name = entranceActor->namePrivate`, converts it via `FNameToString(&name, &nameStr)`, calls `StringIntMapFindId(EntrancesIndex_raw, &id, &nameStr)` and returns `id.Index != -1`; then frees `nameStr.Text.Data` via `FMemoryFree` when non-null. Field changes: `nameStr.Text.Data` is freed (released). No condition limits the lookup itself; only the free is guarded by null.

## 14047b380.cpp

`AWorldTimeAndConditions::HasFog()` returns `currentFactors->fogState`. It changes no fields.

## 14047b390.cpp

`ATS_Manager::HasUpgradeByIndex(int32 upgradeIndex)` reads `map` from `UpgradesIndex_raw` as `FUpgradeMap`; returns `false` when `map.Elements.Num - map.NumFreeIndices == 0`; otherwise walks the hash chain from `GetTypedHash(map, upgradeIndex)` through `map.Elements.Data[id.Index].HashNextId` while `IsValidId(id)` (i.e. `id.Index != -1`), returning `true` on the first `map.Elements.Data[id.Index].Key == upgradeIndex` match, else `false`. `GetTypedHash` indexes `GetAllocation(map.Hash)[hashIndex & (map.HashSize - 1)]`, where `GetAllocation` picks `SecondaryData` when non-null else `&InlineData`. Field changes: none.

## 14047b400.cpp

`AWorldTimeAndConditions::Init()` casts `GEngine->GameSingleton` to `UNextSingleton*` via `CastNextSingleton` (which checks `obj && IsChildOf(obj, UNextSingletonStaticClass()) && IsValidLowLevelFast(obj)`); when `!singleton || singleton->canSaveDependedInstancesInit == true` it calls `PureInit()`. Field changes: none by this function itself; `PureInit` and `IsChildOf` may change fields (IsChildOf only reads).

## 14047b480.cpp

`UDayConditionsLoggerComponent::Init()` loops `i` from 0 to 23 inclusive, and each iteration calls `AddFloat(&Values, 0.0f)` three times, where `AddFloat` does `int32 index = arr->Num++`, grows via `TArrayFloatResizeGrow(arr, index)` when `arr->Num > arr->Max`, then `arr->Data[index] = 0.0f`. Field changes: `Values.Num`, `Values.Data[index]` (72 entries), `Values.Max` (maybe, via grow).

## 14047b530.cpp

`Unknown_14047b530(void* context)` writes `uint64` `0` at offsets `0x100`, `0x108`, `0x110`, `0x118` of the context. Every write happens unconditionally.

## 14047b550.cpp

`UEB_BrainFunctions::InitAsFactor()` sets `Mathematics = 0.0f`, `Navigation = 0.0f`, `Observation = 0.0f`, `Communication = 0.0f`. Every write happens unconditionally.

## 14047b570.cpp

`Unknown_14047b570(void* self)` writes `float` `1.0f` at offsets `0x120` and `0x124`, and `int32` `0` at offsets `0x100`, `0x104`, `0x108`, `0x10c`, `0x110`, `0x114`, `0x118`, `0x11c`, `0x128`, `0x12c`, `0x130`, `0x134`, `0x138`, `0x13c`, `0x140`, `0x144`, `0x148`, `0x14c`, `0x150`. Every write happens unconditionally.

## 14047b5d0.cpp

`Unknown_14047b5d0(void* context)` writes `float` `1.0f` at offsets `0x100` and `0x104`, and `int32` `0` at offsets `0x108`, `0x10c`, `0x110`. Every write happens unconditionally.

## 14047b5f0.cpp

`Unknown_14047b5f0(void* obj)` writes `uint64` `0` at offsets `0x100`, `0x108`, `0x110`. Every write happens unconditionally.

## 14047b610.cpp

`UEB_BodyHealth::InitAsMaxClamp()` sets `nervousSystem = 1.0f`, `digestiveSystem = 1.0f`, `urinaryTract = 1.0f`, `liver = 1.0f`, `kidneys = 1.0f`, `circulatory = 1.0f`, `respiratory = 1.0f`, `heart = 1.0f`. Every write happens unconditionally.

## 14047b670.cpp

`UEB_BrainFunctions::InitAsMaxClamp()` sets `Mathematics = 1.0f`, `Navigation = 1.0f`, `Observation = 1.0f`, `Communication = 1.0f`. Every write happens unconditionally.

## 14047b6a0.cpp

`UEB_Perception::InitAsMaxClamp()` sets `soundHal = 1.0f`, `VoiceHal = 1.0f`, `Scotomas = 1.0f`, `ColorTrans = 1.0f`, `SizeTrans = 1.0f`, `Contours = 1.0f`, `ImgCreation = 1.0f`, `SelfHearthHear = 1.0f`, `TimeMultiplier = 1.28f`, `FOVMultiplier = 1.35f`, `THC = 1.0f`, `THCSativa = 1.0f`, `Amfetamina = 1.0f`, `Metaamfetamina = 1.0f`, `MDMA = 1.0f`, `Ergolina = 1.0f`, `Tryptamina = 1.0f`, `Psylocybina = 1.0f`, `Alkaloid = 1.0f`, `Diamorfina = 1.0f`, `Piperydyna = 1.0f`. Every write happens unconditionally.

## 14047b780.cpp

`UEB_Physical::InitAsMaxClamp()` sets `MovementSpeed = 1.3f`, `staminaMultiplier = 1.7f`, `MovementCoordination = 1.5f`, `IrisDisfunction = 1.0f`, `Seizures = 2.0f`. Every write happens unconditionally.

## 14047b7c0.cpp

`UEB_Spirit::InitAsMaxClamp()` sets `Afraid = 1.2f`, `Agrresive = 1.4f`, `Sad = 1.5f`, `Happy = 1.5f`, `Calm = 1.2f`, `Enraged = 1.0f`. Every write happens unconditionally.

## 14047b800.cpp

`UEB_BrainFunctions::InitAsMinClamp()` sets `Mathematics = 0.2f`, `Navigation = 0.0f`, `Observation = 0.0f`, `Communication = 0.0f`. Every write happens unconditionally.

## 14047b820.cpp

`UEB_Perception::InitAsMinClamp()` sets `soundHal = 0.0f`, `VoiceHal = 0.0f`, `Scotomas = 0.0f`, `ColorTrans = 0.0f`, `SizeTrans = 0.0f`, `Contours = 0.0f`, `ImgCreation = 0.0f`, `SelfHearthHear = 0.0f`, `TimeMultiplier = 0.5f`, `FOVMultiplier = 0.65f`, `THC = 0.0f`, `THCSativa = 0.0f`, `Amfetamina = 0.0f`, `Metaamfetamina = 0.0f`, `MDMA = 0.0f`, `Ergolina = 0.0f`, `Tryptamina = 0.0f`, `Psylocybina = 0.0f`, `Alkaloid = 0.0f`, `Diamorfina = 0.0f`, `Piperydyna = 0.0f`. Every write happens unconditionally.

## 14047b880.cpp

`UEB_Physical::InitAsMinClamp()` sets `MovementSpeed = 0.7f`, `staminaMultiplier = 0.45f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Every write happens unconditionally.

## 14047b8a0.cpp

`UEB_BodyHealth::InitAsValuesStorage()` sets `nervousSystem = 100.0f`, `digestiveSystem = 100.0f`, `urinaryTract = 100.0f`, `liver = 100.0f`, `kidneys = 100.0f`, `circulatory = 100.0f`, `respiratory = 100.0f`, `heart = 100.0f`. Every write happens unconditionally.

## 14047b900.cpp

`UEB_Spirit::InitAsValuesStorage()` sets `Afraid = 0.0f`, `Agrresive = 0.0f`, `Sad = 0.0f`, `Happy = 0.1f`, `Calm = 0.1f`, `Enraged = 0.0f`. Every write happens unconditionally.

## 14047b930.cpp

`USDB_BodyHealth::InitBucketAsFactors()` reads `health = MainBodyHealth` and sets its 8 fields (`nervousSystem` through `heart`) all to `100.0f`; reads `spirit = Spirit` and sets `Afraid = 0.0f`, `Agrresive = 0.0f`, `Sad = 0.0f`, `Happy = 0.1f`, `Calm = 0.1f`, `Enraged = 0.0f`; reads `perception = Perception` and sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear` all to `0.0f`, `TimeMultiplier = 1.0f`, `FOVMultiplier = 1.0f`, and `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` all to `0.0f`; reads `brain = brainFuncs` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `1.0f`; reads `physical = Physical` and sets `MovementSpeed = 1.0f`, `staminaMultiplier = 1.0f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Every write happens unconditionally.

## 14047ba60.cpp

`USDB_BodyHealthComp::InitBucketAsFactors()` reads `health = MainBodyHealth` and sets its 8 fields (`nervousSystem` through `heart`) all to `100.0f`; reads `spirit = Spirit` and sets `Afraid = 0.0f`, `Agrresive = 0.0f`, `Sad = 0.0f`, `Happy = 0.1f`, `Calm = 0.1f`, `Enraged = 0.0f`; reads `perception = Perception` and sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear` all to `0.0f`, `TimeMultiplier = 1.0f`, `FOVMultiplier = 1.0f`, and `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` all to `0.0f`; reads `brain = brainFuncs` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `1.0f`; reads `physical = Physical` and sets `MovementSpeed = 1.0f`, `staminaMultiplier = 1.0f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Every write happens unconditionally.

## 14047bb90.cpp

`Unknown_14047bb90(Unknown_14047bb90_Owner* self)` calls `Zero(self->first->values, 0, 8)` (sets `values[0..7] = 0.0f`), `Zero(self->second->values, 0, 6)` (sets `values[0..5] = 0.0f`), reads `third = self->third`, calls `Zero(third->values, 0, 8)` (sets `values[0..7] = 0.0f`), sets `third->values[8] = 1.0f` and `third->values[9] = 1.0f`, calls `Zero(third->values, 10, 0x15)` (sets `values[10..20] = 0.0f`), calls `Zero(self->fourth->values, 0, 4)` (sets `values[0..3] = 0.0f`), reads `fifth = self->fifth->values`, sets `fifth[0] = 1.0f` and `fifth[1] = 1.0f`, calls `Zero(fifth, 2, 5)` (sets `values[2..4] = 0.0f`). Field changes: `self->first->values[0..7]`, `self->second->values[0..5]`, `self->third->values[0..20]`, `self->fourth->values[0..3]`, `self->fifth->values[0..4]`.

## 14047bc60.cpp

`Unknown_14047bc60(USDB_BodyHealthComp* self)` reads `health = self->MainBodyHealth` and sets its 8 fields (`nervousSystem` through `heart`) all to `0.0f`; reads `spirit = self->Spirit` and sets `Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, `Enraged` all to `0.0f`; reads `perception = self->Perception` and sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear` all to `0.0f`, `TimeMultiplier = 1.0f`, `FOVMultiplier = 1.0f`, and `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` all to `0.0f`; reads `brain = self->brainFuncs` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `0.0f`; reads `physical = self->Physical` and sets `MovementSpeed = 1.0f`, `staminaMultiplier = 1.0f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Every write happens unconditionally.

## 14047bd40.cpp

`USDB_BodyHealth::InitBucketAsMinClamp()` reads `health = MainBodyHealth` and sets its 8 fields (`nervousSystem` through `heart`) all to `1.0f`; reads `spirit = Spirit` and sets `Afraid = 1.2f`, `Agrresive = 1.4f`, `Sad = 1.5f`, `Happy = 1.5f`, `Calm = 1.2f`, `Enraged = 1.0f`; calls `Perception->InitAsMaxClamp()` (which sets all perception fields per part 32); reads `brain = brainFuncs` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `1.0f`; reads `physical = Physical` and sets `MovementSpeed = 1.3f`, `staminaMultiplier = 1.7f`, `MovementCoordination = 1.5f`, `IrisDisfunction = 1.0f`, `Seizures = 2.0f`. Every write happens unconditionally; `Perception->InitAsMaxClamp()` may change fields beyond those listed here.

## 14047be50.cpp

`USDB_BodyHealthComp::InitBucketAsMinClamp()` reads `health = MainBodyHealth` and sets its 8 fields (`nervousSystem` through `heart`) all to `1.0f`; reads `spirit = Spirit` and sets `Afraid = 1.2f`, `Agrresive = 1.4f`, `Sad = 1.5f`, `Happy = 1.5f`, `Calm = 1.2f`, `Enraged = 1.0f`; calls `Perception->InitAsMaxClamp()` (which sets all perception fields per part 32); reads `brain = brainFuncs` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `1.0f`; reads `physical = Physical` and sets `MovementSpeed = 1.3f`, `staminaMultiplier = 1.7f`, `MovementCoordination = 1.5f`, `IrisDisfunction = 1.0f`, `Seizures = 2.0f`. Every write happens unconditionally; `Perception->InitAsMaxClamp()` may change fields beyond those listed here.

## 14047bf70.cpp

`Unknown_14047bf70(void* self)` reads `parts` from `self + 0x28`; for `parts[0]` it zeros `int32` pairs at offsets `0x100`, `0x108`, `0x110`, `0x118`; for `parts[1]` zeros pairs at `0x100`, `0x108`, `0x110`; for `parts[2]` zeros pairs at `0x100`, `0x108`, `0x110`, `0x118`, then writes `float` `0.5f` at `0x120`, `0.65f` at `0x124`, `0.0f` at `0x128`, and zeroes pairs at `0x12c`, `0x134`, `0x13c`, `0x144`, `0x14c`; for `parts[3]` writes `float` `0.2f` at `0x100`, `0.0f` at `0x104`, zeros pair at `0x108`; for `parts[4]` writes `float` `0.7f` at `0x100`, `0.45f` at `0x104`, `0.0f` at `0x108`, zeros pair at `0x10c`. `Zero` writes two `int32` zeros at `offset` and `offset + 4`. Every write happens unconditionally.

## 14047c040.cpp

`Unknown_14047c040Class::Unknown_14047c040()` calls `Zero(first->values, 0, 8)` (sets `values[0..7] = 0.0f`), `Zero(second->values, 0, 6)` (sets `values[0..5] = 0.0f`), `Zero(third->values, 0, 8)` (sets `values[0..7] = 0.0f`), sets `third->values[8] = 0.5f` and `third->values[9] = 0.65f`, calls `Zero(third->values, 10, 21)` (sets `values[10..20] = 0.0f`), sets `fourth->values[0] = 0.2f`, calls `Zero(fourth->values, 1, 4)` (sets `values[1..3] = 0.0f`), sets `fifth->values[0] = 0.7f` and `fifth->values[1] = 0.45f`, calls `Zero(fifth->values, 2, 5)` (sets `values[2..4] = 0.0f`). Field changes: `first->values[0..7]`, `second->values[0..5]`, `third->values[0..20]`, `fourth->values[0..3]`, `fifth->values[0..4]`.

## 14047c120.cpp

`UAbsorbedSubstance::InitFactorHandler()` calls `EnsureFactors(takenHealth, this, L"TempCalcHealthFactors", EB_BodyHealth_StaticClass)` which creates the subobject via `NewObject`/`StaticConstructObject_Internal` when `takenHealth` is null, then sets `health->nervousSystem` through `health->heart` all to `0.0f`; calls `EnsureFactors(takenSpirit, this, L"TempCalcSpiritFactors", EB_Spirit_StaticClass)` and sets `spirit->Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, `Enraged` all to `0.0f`; calls `EnsureFactors(takenPerception, this, L"TempCalcPerceptionFactors", EB_Perception_StaticClass)` and sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear` all to `0.0f`, `TimeMultiplier = 1.0f`, `FOVMultiplier = 1.0f`, and `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` all to `0.0f`; calls `EnsureFactors(takenBrainFuncs, this, L"TempCalcBrainFuncsFactors", EB_BrainFuncs_StaticClass)` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `0.0f`; calls `EnsureFactors(takenPhysical, this, L"TempCalcPhysicalFactors", EB_Physical_StaticClass)` and sets `MovementSpeed = 1.0f`, `staminaMultiplier = 1.0f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Field changes: `takenHealth`, `takenSpirit`, `takenPerception`, `takenBrainFuncs`, `takenPhysical` pointers (maybe set via EnsureFactors), plus all the subobject fields listed. Every write happens unconditionally once called; `EnsureFactors` only creates when `dest` is null.

## 14047c400.cpp

`UAbsorbedSubstanceComp::InitFactorHandler()` calls `EnsureFactors(takenHealth, outerPrivate, L"TempCalcHealthFactors", EB_BodyHealth_StaticClass)` which creates the subobject via `NewObject`/`StaticConstructObject_Internal` when `takenHealth` is null (reading `outer` into a local `owner`), then sets `health->nervousSystem` through `health->heart` all to `0.0f`; calls `EnsureFactors(takenSpirit, outerPrivate, L"TempCalcSpiritFactors", EB_Spirit_StaticClass)` and sets `spirit->Afraid`, `Agrresive`, `Sad`, `Happy`, `Calm`, `Enraged` all to `0.0f`; calls `EnsureFactors(takenPerception, outerPrivate, L"TempCalcPerceptionFactors", EB_Perception_StaticClass)` and sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear` all to `0.0f`, `TimeMultiplier = 1.0f`, `FOVMultiplier = 1.0f`, and `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` all to `0.0f`; calls `EnsureFactors(takenBrainFuncs, outerPrivate, L"TempCalcBrainFuncsFactors", EB_BrainFuncs_StaticClass)` and sets `Mathematics`, `Navigation`, `Observation`, `Communication` all to `0.0f`; calls `EnsureFactors(takenPhysical, outerPrivate, L"TempCalcPhysicalFactors", EB_Physical_StaticClass)` and sets `MovementSpeed = 1.0f`, `staminaMultiplier = 1.0f`, `MovementCoordination = 0.0f`, `IrisDisfunction = 0.0f`, `Seizures = 0.0f`. Field changes: `takenHealth`, `takenSpirit`, `takenPerception`, `takenBrainFuncs`, `takenPhysical` pointers (maybe set via EnsureFactors), plus all the subobject fields listed. Every write happens unconditionally once called; `EnsureFactors` only creates when `dest` is null.

## 14047c730.cpp

`ATriggeredDrugEffect::InitInnerClass()` sets `LastTriggeredEndTime = cooldownTime * -1.1f`, `hasTriggered = false`, `LastTriggeredTime = 0.0f`, `isWorking = false`, `TakeTriggered = false`, `AddictionTriggered = false`, `ToleranceTriggered = false`, `substanceIndexTriggering = 0`, `DrugSessionRun = false`, `tickTime = 0.0f`, `framesPassed = 0`, `nonCalcFramesCount = 0`, `framesOffset = 0`, `EffectStartInnerTime = 0.0f`, `EffectEndInnerTime = 0.0f`, `EffectStartRootTime = 0.0f`, `EffectEndRootTime = 0.0f`. Every write happens unconditionally; `LastTriggeredEndTime` reads `cooldownTime`.

## 14047d270.cpp

`AWorldTimeAndConditions::InnerDisableWeatherSystem()` sets `earlyNiceWeatherEnabled = true`, `earlyWSCeremonyEnd = false`, `earlyWSEnabledDay = 0`, `earlyWSEnabledHour = 0.0f`. Every write happens unconditionally.

## 14047d290.cpp

`UNextSingleton::InnerLoadPerformed()` returns `loadPerformed` when `!(isLoading == true && loadDoneCalled == true && !loadPerformed)`; otherwise it calls `PerformLoad(this)` and returns `loadPerformed`. `PerformLoad` calls `ReassignWorld()`, sets `loadDoneCalled = true` when `!loadDoneCalled`; when `!worldAssigned` it calls `ReassignWorld()` again and, if still `!worldAssigned`, increments `worldRetryCount` and returns when `worldRetryCount < maxWorldRetries`; calls `ResearchWorld()`; when `hasWTAC == true` it sets `canSaveDependedInstancesInit = true` and calls `WTAC->Init()`; otherwise when `requireWTAC == true` it increments `wtacRetryCount` and returns when `retries < maxWTACRetries`, else sets `canSaveDependedInstancesInit = true`; when `hasWTAC == true` it calls `WTAC->RecoverDataSnapshot(nativeTimeRecover)`; when `SAEOperational == true` it calls `SAE->HealthObject->RestoreDataSnapshot()`; calls `ReasearchForStaticMeshes()`, sets `isLoading = false`, sets `loadPerformed = true`. Field changes: `loadDoneCalled`, `worldRetryCount`, `canSaveDependedInstancesInit`, `wtacRetryCount`, `isLoading`, `loadPerformed`, plus whatever `ReassignWorld`, `ResearchWorld`, `WTAC->Init`, `RecoverDataSnapshot`, `RestoreDataSnapshot`, `ReasearchForStaticMeshes` change. Conditions gate `loadDoneCalled`, the world-retry branch, `hasWTAC`/`requireWTAC` branches, `SAEOperational`, and the initial call guard.

## 14047d3c0.cpp

`AWorldTimeAndConditions::IsAfterNoon()` calls `timeProfileInstance->dayFloatResult()` when `timeProfileInstance` is non-null; reads `weather = weatherProfileInstance`, computes `dayIndex` from `weather->currentTimeInstance->iDay` wrapped modulo `weather->yearDaysLen` (or `0` when `currentTimeInstance` is null), reads `hour = GetCurrentFloatHour()`, `noon = weather->sunDataNoons.Data[dayIndex]`, and returns `!(hour < noon) || hour == noon` (i.e. `hour >= noon`). Field changes: none by this function itself; `dayFloatResult` and `GetCurrentFloatHour` may change fields. Condition: `timeProfileInstance` null-check; `currentTimeInstance` null-check.

## 14047d450.cpp

`ABU_UpgradeLineActor::IsAvailable()` reads `manager = BuildingUpgradeManagerPtr`; returns `false` when `manager == nullptr || manager->ReadyToUse != true`; otherwise computes `GetMainLineLevel(manager)` which returns `FindLineEntry(manager->LineNameIndex_raw, &manager->MainLineName)->Value->CurrentLevel` when `manager->ReadyToUse == true` else `-1` (where `FindLineEntry` calls `TMapFindId(map, &id, key)` and returns `&data[id]` when `id != -1` else `0`), and returns `true` when `GetMainLineLevel(manager) >= MainLineLevelRequirement`, else `false`. Field changes: none by this function itself; `TMapFindId` writes `outId`. Conditions gate everything: `manager` null and `ReadyToUse`, `GetMainLineLevel` result vs `MainLineLevelRequirement`.

## 14047d4d0.cpp

`CanUseUpgradeInConnection(const FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex)` returns `false` when `!upgrade.Enabled`; when `upgrade.CanUpgradeBeUsedParallel == true` it returns `FindId(WorkingInConnections_set, connectionIndex).Index == -1` (i.e. true when the connection is NOT in the set); otherwise (`!CanUpgradeBeUsedParallel`) it returns `!upgrade.DEARaided && upgrade.UsingConnectionIndex == -1`. `FindId` returns `{-1}` when `set.Num - set.NumFreeIndices == 0`; otherwise it walks the hash bucket from `GetData(set.Hash)[(set.HashSize - 1) & key]` through `set.Elements[id].NextId` while `id != -1`, returning `{id}` on the first `set.Elements[id].Value == key` match. `GetData` picks `Secondary` when non-null else `&Inline`. Field changes: none.

## 14047d560.cpp

`ABU_UpgradeLineActor::IsAvailableForUpgrade()` returns `false` when `IsAvailable() != true`; otherwise returns `true` when `CurrentLevel < MaxLevel`, else `false`. It changes no fields itself; `IsAvailable` may change fields.

## 14047d590.cpp

`ALockpickPuzzle::IsBobbyPinInUnlockZone()` reads `angle = bobbyPinAngle` and `margin = difficultyAngleMargins.Data[difficultyLevel]`; returns `false` when `angle < targetedBobbyPinAngle - margin`; otherwise returns `targetedBobbyPinAngle + margin >= angle`. It changes no fields.

## 14047d5d0.cpp

`AWorldTimeAndConditions::IsCurrentlyRaining()` returns `currentFactors->isRaining`. It changes no fields.

## 14047d5e0.cpp

`UNextSingleton::IsGridOperational()` returns `false` when `!gridReady`; reads `state` from `&loadState_090` as `uint8*`; returns `false` when `state[0] == 0`, `false` when `state[1] == 0`, `false` when `state[2] == 0`; otherwise returns `state[3] != 0`. It changes no fields.

## 14047d610.cpp

`UDayConditionsLogger_UE::IsInCommitMode()` returns `committingMode`. It changes no fields.

## 14047d620.cpp

`ALockpickPuzzle::IsScrewDriverInUnlockZone()` returns `false` when `screwDriverAngle < 89.5f`; otherwise sets `screwDriverAngle = 90.0f` and returns `true`. Field changes: `screwDriverAngle` (set to 90.0f only when `>= 89.5f`).

## 14047d650.cpp

`AHumanoidActor::IsSubstanceBeingAbsorbed(int32 index, float time)` returns `false` when `reinterpret_cast<FSet*>(inBodySubstances_raw)->Elements.Elements.Num - ...NumFreeIndices <= 0`; otherwise iterates each allocated element in the set via the bit iterator, reading `substance = Elements.Data[currentBitIndex].Value`, and returns `true` when `substance->substanceIndex == index && time >= substance->takenTime && time < substance->takenTime + substance->calcRateAbsorption * (1.0f / 24.0f)`; returns `false` after the loop. Field changes: none; reads `inBodySubstances_raw`, `substance->substanceIndex`, `takenTime`, `calcRateAbsorption`.

## 14047d8d0.cpp

`AHumanoidActor::IsSubstanceEffective(int32 index)` returns `false` when `*(int32*)(inBodySubstances_raw + 0x8) - *(int32*)(inBodySubstances_raw + 0x34) <= 0`; otherwise iterates each allocated substance in the set via `TSetIterator`, reading `substance = Elements.Data[currentBitIndex].Value`, and returns `true` when `substance->substanceIndex == index && substance->stillEffective == true`; returns `false` after the loop. Field changes: none; reads `inBodySubstances_raw`, `substance->substanceIndex`, `stillEffective`.

## 14047db10.cpp

`ATS_Manager::IsTunnelSystemBeeingRaided()` returns `TunnelsBeeingRaided`. It changes no fields.

## 14047db20.cpp

`AWorldTimeAndConditions::IsUltraSkyInited()` returns `ultraSkyInited`. It changes no fields.

## 14047db30.cpp

`ALockpickPuzzle::IsUnlocked()` returns `isUnlocked`. It changes no fields.

## 14047db40.cpp

`ATS_Manager::IsUpgradeAvailableForConn(int32 connectionIndex, int32 upgradeIndex)` returns `false` when `HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num`; otherwise it gets `upgrade = GetUpgradeByIndex(upgradeIndex)`, sets `available = false` when `EntConnections.Data[connectionIndex].BeeingRaided || ...RaidedEntranceA || ...RaidedEntranceB || upgrade.UnlockProgress > DugDistance / TotalDistance || (upgrade.CheckForDistance && DugDistance < upgrade.MinUnlockDistance)`, otherwise `available = CanUseUpgradeInConnection(upgrade, connectionIndex)`; then it destroys the upgrade's working-connections set: sets `connections.HashSize = 0`, frees `connections.Hash` via `FMemoryFree` when non-null, calls `DestroySetElements(&connections.Elements)`, frees `upgrade.UpgradeName.Text.Data` via `FMemoryFree` when non-null; returns `available`. Field changes: `connections.HashSize`, `connections.Hash` (freed), `connections.Elements` (destroyed), `upgrade.UpgradeName.Text.Data` (freed); all on the local `upgrade` copy. Conditions gate `available`.

## 14047dc60.cpp

`ATS_Manager::IsUpgradeBoughtInConn(int32 connectionIndex, int32 upgradeIndex)` returns `false` when `HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num`; otherwise gets `upgrade = GetUpgradeByIndex(upgradeIndex)`, sets `bought = UsesConnection(upgrade, connectionIndex)` where `UsesConnection` returns `false` when `!upgrade.Enabled`, returns `FindConnection(WorkingInConnections_set, connectionIndex).Index != -1` when `CanUpgradeBeUsedParallel == true`, else returns `upgrade.UsingConnectionIndex == connectionIndex` (`FindConnection` walks the hash chain from `hash[index & (HashSize - 1)]` through `HashNextId`, returning the id on `Value == index` match or `{-1}`); then destroys the set: sets `connections.HashSize = 0`, frees `connections.Hash` when non-null, calls `DestroySetElements(&connections.Elements)`, frees `upgrade.UpgradeName.Text.Data` when non-null; returns `bought`. Field changes: `connections.HashSize`, `connections.Hash` (freed), `connections.Elements` (destroyed), `upgrade.UpgradeName.Text.Data` (freed); all on the local `upgrade` copy. Conditions gate `bought`.

## 14047dd90.cpp

`ATS_Manager::IsUpgradeVisibleInConn(int32 connectionIndex, int32 upgradeIndex)` returns `false` when `HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num`; otherwise gets `upgrade = GetUpgradeByIndex(upgradeIndex)`, sets `visible = false` when `!upgrade.Enabled`, `false` when `!upgrade.CanUpgradeBeUsedParallel && upgrade.UsingConnectionIndex != -1 && upgrade.UsingConnectionIndex != connectionIndex`, else `true`; then destroys the set: sets `connections.HashSize = 0`, frees `connections.Hash` when non-null, calls `DestroySetElements(&connections.Elements)`, frees `upgrade.UpgradeName.Text.Data` when non-null; returns `visible`. Field changes: `connections.HashSize`, `connections.Hash` (freed), `connections.Elements` (destroyed), `upgrade.UpgradeName.Text.Data` (freed); all on the local `upgrade` copy. Conditions gate `visible`.

## 14047de70.cpp

`UNextSingleton::LoadDone()` calls `ReassignWorld()`; sets `loadDoneCalled = true` when `!loadDoneCalled`; when `!worldAssigned` calls `ReassignWorld()` again and, if still `!worldAssigned`, increments `worldRetryCount` and returns when `worldRetryCount < maxWorldRetries`; calls `ResearchWorld()`; when `hasWTAC == true` sets `canSaveDependedInstancesInit = true` and calls `WTAC->Init()`; otherwise when `requireWTAC == true` increments `wtacRetryCount` and returns when `retries < maxWTACRetries`, else sets `canSaveDependedInstancesInit = true`; when `hasWTAC == true` calls `WTAC->RecoverDataSnapshot(nativeTimeRecover)`; when `SAEOperational == true` calls `SAE->HealthObject->RestoreDataSnapshot()`; calls `ReasearchForStaticMeshes()`; sets `isLoading = false`; sets `loadPerformed = true`. Field changes: `loadDoneCalled`, `worldRetryCount`, `canSaveDependedInstancesInit`, `wtacRetryCount`, `isLoading`, `loadPerformed`, plus whatever the called functions change. Conditions gate `loadDoneCalled`, the world-retry branch, `hasWTAC`/`requireWTAC` branches, `SAEOperational`.

## 14047df60.cpp

`UAddictionComp::LoadSaveData(TArray<float>& saveData)` returns without doing anything when `!(saveData.Num >= 2 && saveData.Data[0] == 1.0f)`; otherwise reads `count = (int32)saveData.Data[1]`, returns when `count <= 0`, returns when `saveData.Num < count * saveDataStride + saveDataStart`; otherwise loops `i` from 0 to `count - 1`, computes `pos = i * saveDataStride + saveDataStart`, builds `mark` with `substanceIndex = (int32)saveData.Data[pos]`, `startTime = saveData.Data[pos + 1]`, `value = saveData.Data[pos + 2]`, `endTime = saveData.Data[pos + 3]`, `sustainTime = saveData.Data[pos + 4]`, `decayTime = saveData.Data[pos + 5]`, `unknown_18 = 0`, and appends `mark` to `AddictionData` via `AddMark` (`index = arr->Num++`, grow via `TArrayAddictionMarkResizeGrow(arr, index)` when `arr->Num > arr->Max`, `arr->Data[index] = entry`); after the loop (or early return), frees `saveData.Data` via `FMemoryFree` when non-null. Field changes: `AddictionData.Num`, `AddictionData.Data[index]`, `AddictionData.Max` (maybe via grow); `saveData.Data` freed.

## 14047e2d0.cpp

`ATS_Manager::LogRaidAction(float timestamp, int32 typeIndex, int32 indexA, int32 indexB, float adtValue)` builds `entry` with `Timestamp = timestamp`, `TypeIndex = typeIndex`, `IndexA = indexA`, `IndexB = indexB`, `adtValue = adtValue`, then appends `entry` to `RaidLog` via `AddRaidLog` (`index = arr->Num++`, grow via `TArrayRaidLogResizeGrow(arr, index)` when `arr->Num > arr->Max`, `arr->Data[index] = entry`). Field changes: `RaidLog.Num`, `RaidLog.Data[index]`, `RaidLog.Max` (maybe via grow). Every write happens unconditionally.

## 14047e360.cpp

`Unknown_14047e360(ABU_ManagerActor* aThis, Unknown_14047e360_Obj* aObj)` reads `count = aObj->Num` and `elem = aObj->Data`; while `count != 0` it reads `p = elem->field_0` and frees `p` via `FMemoryFree` when non-null, advances `elem`, decrements `count`; after the loop frees `aObj->Data` via `FMemoryFree` when non-null. `aThis` is unused. Field changes: none on the objects themselves; the pointed-to memory at each `elem->field_0` and `aObj->Data` is released.

## 14047e8c0.cpp

`AWorldTimeAndConditions::MarkNewLoad()` sets `loadStarted = true`. Every write happens unconditionally.

## 14047ec10.cpp

`UAbsorbedSubstanceComp::MergeBrainFuncsImpact(UEB_BrainFunctions* source, ASubstancesAndEffects* sae, float factor)` calls `Unknown_14047ec30(&takenBrainFuncs, source, sae, factor, false)`. It changes no fields itself; `Unknown_14047ec30` may change `takenBrainFuncs` and its fields.

## 14047f380.cpp

`UAbsorbedSubstanceComp::MergeHealthImpact(UEB_BodyHealth* source, ASubstancesAndEffects* sae, float factor)` calls `Unknown_14047eec0(&takenHealth, source, sae, factor, false)`. It changes no fields itself; `Unknown_14047eec0` may change `takenHealth` and its fields.

## 14047ffd0.cpp

`UAbsorbedSubstanceComp::MergePerceptionImpact(UEB_Perception* source, ASubstancesAndEffects* sae, float factor)` calls `Unknown_14047f3a0(&takenPerception, source, sae, factor, false)`. It changes no fields itself; `Unknown_14047f3a0` may change `takenPerception` and its fields.

## 140480310.cpp

`UAbsorbedSubstanceComp::MergePhysicalImpact(UEB_Physical* source, ASubstancesAndEffects* sae, float factor)` calls `Unknown_14047fff0(&takenPhysical, source, sae, factor, false)`. It changes no fields itself; `Unknown_14047fff0` may change `takenPhysical` and its fields.

## 1404806e0.cpp

`UAbsorbedSubstanceComp::MergeSpiritImpact(UEB_Spirit* source, ASubstancesAndEffects* sae, float factor)` calls `Unknown_140480330(&takenSpirit, source, sae, factor, false)`. It changes no fields itself; `Unknown_140480330` may change `takenSpirit` and its fields.

## 140480700.cpp

`UAbsorbedSubstanceComp::MergeTakenEffects(UAbsorbedSubstanceComp* source, ASubstancesAndEffects* sae, float factor, float reduction)` computes `weight = (1.0f - reduction) * factor` and returns without doing anything when `weight <= 0.0f`; otherwise it calls `Unknown_14047eec0(&takenHealth, source->takenHealth, sae, weight, false)`, `Unknown_140480330(&takenSpirit, source->takenSpirit, sae, weight, false)`, `Unknown_14047f3a0(&takenPerception, source->takenPerception, sae, weight, false)`, `Unknown_14047ec30(&takenBrainFuncs, source->takenBrainFuncs, sae, weight, false)`, and `Unknown_14047fff0(&takenPhysical, source->takenPhysical, sae, weight, false)`. Field changes: none by this function itself; the five `Unknown_*` calls may change `takenHealth`, `takenSpirit`, `takenPerception`, `takenBrainFuncs`, `takenPhysical` and their fields. The whole block is conditional on `weight > 0.0f`.

## 140482750.cpp

`UNextSingleton::NPCSystemOperational()` returns `false` when `!loadFlag_0aa`; otherwise returns `loadFlag_0a9 != false`. It changes no fields.

## 140482770.cpp

`ATS_TunnelEntrence::NeedStartManage()` returns `false` when `!UserTunnel`; otherwise returns `!StartGameManaged`. It changes no fields.

## 140482790.cpp

`UWTACFactorsComponent::NeedsReinitialization()` returns `factorFloats.Num < targetFloatsCount`. It changes no fields.

## 1404827a0.cpp

`ABU_UpgradeLineActor::NextUpgradeLevel()` returns `CurrentLevel < MaxLevel ? CurrentLevel + 1 : CurrentLevel`. It changes no fields.

## 1404827c0.cpp

`ABU_UpgradeLineActor::NextUpgradePrice()` computes `level = CurrentLevel + 1`, sets `level = CurrentLevel` when `CurrentLevel >= MaxLevel`, and returns `GetLevelPrice(level)`. Field changes: none; `GetLevelPrice` may change fields (it only reads per part 26).

## 1404827e0.cpp

`UCepWeatherComponent::NextYearDay(int32 day, int32 step)` sets `step = 1` when `step == 0`; computes `next = day + step`; when `step > 0` subtracts `yearDaysLen` from `next` while `next >= yearDaysLen`; otherwise adds `yearDaysLen` to `next` while `next < 0`; returns `next`. Field changes: none; reads `yearDaysLen`.

## 140482820.cpp

`AWorldTimeAndConditions::NoticeCalcPhaseDone()` increments `calcPhase`, sets `unknown_474 = 0`, sets `unknown_478 = 0`. Every write happens unconditionally.

## 140482830.cpp

`ALockpickPuzzle::Unknown_140482830(float damage, bool shake)` when `damage > 0.0f && !isTakingDamage` sets `isTakingDamage = true` and calls `Unknown_1404a3080()`, then calls `RandomizeShake()` when `shake == true`; when `isTakingDamage == true && damage == 0.0f` sets `isTakingDamage = false` and calls `EndTakingDamage()`; then sets `bobbyPinHealth -= damage`; when `bobbyPinHealth <= 0.0f` sets `boobyPinBroke = true`, calls `Unknown_1404a3000()`, sets `bobbyPinAngle = 0.0f`, `flag43e = false`, `flag43f = false`. Field changes: `isTakingDamage`, `bobbyPinHealth`, `boobyPinBroke`, `bobbyPinAngle`, `flag43e`, `flag43f`.

## 140483110.cpp

`ASubstancesAndEffects::NoticeDrugTook(ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass)` calls `HealthObject->NoticeDrugTook(effect, substance, mass)`. It changes no fields itself; `NoticeDrugTook` may change fields.

## 140483730.cpp

`ATriggeredDrugEffect::NoticeEffectEnd(float time)` sets `LastTriggeredEndTime = time` and `isWorking = false`. Every write happens unconditionally.

## 140483740.cpp

`UNextSingleton::NoticeLoadRequest()` increments `loadRequestCount`, sets `loadData_0e0 = 0`, `worldRetryCount = 0`, `wtacRetryCount = 0`, `isLoading = true`, `canSaveDependedInstancesInit = false`, `loadPerformed = false`, `loadDoneCalled = false`, `loadCachePtr = CreateLoadCache()` (which mallocs `0x300` bytes, zeroes `Field08.Data/Num/Max`, sets `Bounds` to `MinX/MinY/MinZ = 1000000.0`, `MaxX/MaxY/MaxZ = -1000000.0`, `Field04 = 0`, `Flag = 0`, or returns `0` when malloc fails), `loadState_090 = 0`, `loadFlag_0a8 = false`, `loadFlag_0aa = false`, `loadFlag_0ac = false`, `SAE = 0`, `SAEOperational = false`, then calls `ResetNextSingletonGlobal()`. Field changes: `loadRequestCount`, `loadData_0e0`, `worldRetryCount`, `wtacRetryCount`, `isLoading`, `canSaveDependedInstancesInit`, `loadPerformed`, `loadDoneCalled`, `loadCachePtr`, `loadState_090`, `loadFlag_0a8`, `loadFlag_0aa`, `loadFlag_0ac`, `SAE`, `SAEOperational`.

## 140483800.cpp

`UNextSingleton::OptSystemOperational()` returns `false` when `!loadFlag_0a8`; otherwise returns `loadFlag_0a9 != false`. It changes no fields.

## 140483820.cpp

`LockpickRangeFactor(float low, float middle, float high, float value, float bonus)` returns `1.0f` when `value == middle`; otherwise computes `factor = ClampedInverseLerp(low, middle, value)` when `value <= middle` else `factor = 1.0f - ClampedInverseLerp(middle, high, value)` where `ClampedInverseLerp` returns `1.0f - InverseLerp(to, from, value, false)` when `from > to`, `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`; returns `factor` when `bonus == 0.0f`; otherwise clamps `bonus` to `[-0.75f, 0.75f]` and returns `(clamped + 1.0f) * factor`. It changes no fields.

## 140483920.cpp

`AWorldTimeAndConditions::PoliceArrestTimeShift()` reads `currentHour = GetCurrentFloatHour()`, `day = timeProfileInstance != nullptr ? timeProfileInstance->iDay : 0`, `timeProfile = timeProfileInstance`; when `currentHour >= 18.0f` it increments `day`, sets `timeProfile->iDay = day`, `iHour = 9`, `iMinute = 20`, `iSec = 0.0f`, calls `timeProfile->NormalizeTime()`, and returns; when `currentHour <= 7.35f` it sets `timeProfile->iDay = day`, `iHour = 9`, `iMinute = 20`, `iSec = 0.0f`, calls `timeProfile->NormalizeTime()`, and returns; otherwise it reads `randomValue = (float)rand()`, and when `randomValue * 2.44148068e-05f > -2.0f` (always true per the comment) it re-reads `timeProfile = timeProfileInstance`, sets `timeProfile->iMinute += (int32)(randomValue * (48.0f / 32767.0f) + 120.0f)`, calls `timeProfile->NormalizeTime()`. Field changes: `timeProfile->iDay`, `iHour`, `iMinute`, `iSec` (conditionally).

## 140484170.cpp

`ABU_ManagerActor::PrepareDataForUse()` sets `HasMainLine = false`; when `UpgradeLines.Num >= 1` it iterates each `line` in `UpgradeLines`: sets `line->BuildingUpgradeManagerPtr = this`, calls `line->AdaptMaxLevel()`; when `FindLine(LineNameIndex_raw, line, findName, findKey) == -1` (which looks up the line's name via `GetName`/`TMapFindId`, frees `findName`, and returns the id or -1) it builds `pair` with `pair.Key = GetName(line, &addName, addKey)` and `pair.Value = &line`, calls `Unknown_14045b460(LineNameIndex_raw, &id, &pair, 0)`, frees `addName`; otherwise it calls `FindEntry(LineNameIndex_raw, GetName(line, &setName, setKey))->Value = line` (null-deref if `FindEntry` returns 0) and frees `setName`; then reads `current = line`, calls `current->AdaptMaxLevel()` when `current->MaxLevelAutoAdaptAfterLoad`, and when `current->CurrentLevel >= 0` calls `current->ProcessForLevel(level)` for `level` from 0 to `CurrentLevel` inclusive; when `line->IsMainUpgradeLine == true && !HasMainLine` it sets `HasMainLine = true` and calls `SetMainLineName(this, line, mainKey, mainName)` (which moves the line's name into `manager->MainLineName` via `Move` — freeing the old `MainLineName` data, stealing the pointer, zeroing the source — then frees `name`). After the loop: when `HasMainLine == true` sets `ReadyToUse = true`; else when `UpgradeLines.Num == 1` iterates each line, sets `line->IsMainUpgradeLine = true`, `HasMainLine = true`, `ReadyToUse = true`, calls `SetMainLineName(this, line, onlyKey, onlyName)`; else sets `ReadyToUse = false`. Field changes: `HasMainLine`, `ReadyToUse`, each `line->BuildingUpgradeManagerPtr`, `line->CurrentLevel` (maybe via ProcessForLevel/AdaptMaxLevel), `manager->MainLineName` (Data/Num/Max), plus whatever `AdaptMaxLevel`, `ProcessForLevel`, `Unknown_14045b460`, `TMapFindId` change. Conditions gate nearly every step.

## 140484460.cpp

`UNextSingleton::PrepareInstancesForSaveEvent()` calls `SAE->HealthObject->SaveDataSnapshot()` when `SAEOperational == true`; calls `WTAC->SaveDataSnapshot()` when `hasWTAC == true`. It changes no fields itself; `SaveDataSnapshot` may change fields. Conditions gate both calls.

## 140484820.cpp

`ATS_Manager::PrintEntData()` returns without doing anything when `EntrencesData.Num < 1`; otherwise iterates each `entrance` in `EntrencesData`, calls `StringIntMapFindId(EntrancesIndex_raw, &id, &entrance.EntrenceName)` and ignores the result when `id.Index != -1` (then repeats the same lookup into `otherId` and ignores it too). Field changes: none; `StringIntMapFindId` writes `id.Index`/`otherId.Index`.

## 1404853d0.cpp

`ALockpickPuzzle::RandomizeShake()` sets `shakeTimer = 0.0f`; computes `durationMin = durationMax = shakeDurationBase`, then `durationMin -= 5.0f`, `durationMax += 5.0f`; when `!(durationMin >= 20.0f)` it shifts `durationMin = 20.0f` and `durationMax = 20.0f - (20.0f - durationMin_original) + durationMax_original` (i.e. `shifted = 20.0f; shifted -= durationMin; durationMin = 20.0f; shifted += durationMax; durationMax = shifted`) and caps `durationMax = 120.0f` when `durationMax > 120.0f`; when `!(durationMax <= 120.0f)` it computes `overflow = durationMax - 120.0f`, `durationMin -= overflow`, caps `durationMin = 20.0f` when `durationMin < 20.0f`; sets `shakeDuration = RandRange(durationMin, durationMax)` where `RandRange(min, max) = min + (max - min) * ((float)rand() * (1.0f / 32767.0f))`; then computes `amplitudeMin = amplitudeMax = shakeAmplitudeBase`, `amplitudeMin -= 1.0f`, `amplitudeMax += 1.0f`; when `!(amplitudeMin >= 1.5f)` shifts similarly with floor `1.5f` and cap `3.0f`; when `!(amplitudeMax <= 3.0f)` applies overflow with floor `1.5f`; sets `shakeAmplitude = RandRange(amplitudeMin, amplitudeMax)`. Field changes: `shakeTimer`, `shakeDuration`, `shakeAmplitude`. Conditions gate the shift/clamp branches.

## 140485510.cpp

`ATriggeredDrugEffect::PureEffectEnd()` calls `ValidatePTRS()` when `!rootHandler`; sets `EffectEndRootTime = rootHandler->selfTimer` and `EffectEndInnerTime = InnerEffectTimer`; calls `OnPureEffectEnd()`; sets `isWorking = false`, `DrugSessionRun = false`. Field changes: `EffectEndRootTime`, `EffectEndInnerTime`, `isWorking`, `DrugSessionRun`. Condition: `!rootHandler` gates `ValidatePTRS`.

## 140485570.cpp

`ATriggeredDrugEffect::PureEffectInit()` calls `ValidatePTRS()` when `!rootHandler`; sets `EffectStartRootTime = rootHandler->selfTimer`, `InnerEffectTimer = 0.0f`, `tickTime = 0.0f`, `framesPassed = 0`, `nonCalcFramesCount = 0`, `isWorking = true`, `DrugSessionRun = true`; calls `OnPureEffectInit()`. Field changes: `EffectStartRootTime`, `InnerEffectTimer`, `tickTime`, `framesPassed`, `nonCalcFramesCount`, `isWorking`, `DrugSessionRun`. Condition: `!rootHandler` gates `ValidatePTRS`.

## 140485c20.cpp

`ALockpickPuzzle::PushMouseInput(float delta)` returns without doing anything when `boobyPinBroke`, `flag43d`, or `isUnlocked`; otherwise computes `newAngle = delta + bobbyPinAngle`, sets `bobbyPinAngle = newAngle`; when `newAngle > 180.0f` sets `bobbyPinAngle = 180.0f` and returns; when `newAngle < 0.0f` sets `bobbyPinAngle = 0.0f`. Field changes: `bobbyPinAngle`. Conditions gate everything.

## 140485c80.cpp

`AWorldTimeAndConditions::ReInitLoggers()` gets references `rainLoggers = seasonRainDetails` and `fogLoggers = seasonHeatProfile`; loops `i` from 0 to `yearDaysLen - 1`, calling `InitCloudLogger(seasonClouds.Data[i])` (which empties `calcProgresses` and `vals` via `EmptyFloatArray` — freeing `Data` when non-null and setting `Data = 0`, `Num = 0`, `Max = 0` — then sets `commitingMode = false`, `lastWriteIndex = -1`, `firstCommitIndex = -1`, `startCommitVal = -1.0f`, `endCommitVal = -1.0f`, `curWriteIndex = 0`, `tempDebProgress = 0.0f`, and adds `0.0f` to `vals` and `-1.0f` to `calcProgresses` for each `h` in `0..hoursCount` and `m` in `0..markupsPerHour`), calls `seasonFogLevels.Data[i]->ClassInit()`, `rainLoggers.Data[i]->ClassInit()`, `fogLoggers.Data[i]->ClassInit()`. Field changes: `seasonClouds.Data[i]->calcProgresses`, `vals`, `commitingMode`, `lastWriteIndex`, `firstCommitIndex`, `startCommitVal`, `endCommitVal`, `curWriteIndex`, `tempDebProgress` for each day; whatever `ClassInit` changes on the three logger arrays. Conditions gate none within the loop body (all unconditional per iteration).

## 140485e30.cpp

`UNextSingleton::ReInitWTAC()` calls `WTAC->Init()` when `hasWTAC == true`; otherwise does nothing. Field changes: none by this function itself; `Init` may change fields. Condition: `hasWTAC`.

## 140487a60.cpp

`ATS_Manager::RecalcProgressReports()` computes `dugCount = RoundDownToInt((DugReportStepProgress + 1.0f) / DugReportStepProgress)` where `RoundDownToInt(value) = _mm_cvtss_si32(_mm_set_ss(value + value - 0.5f)) >> 1`, and `raidCount` similarly; calls `EmptyFloatArray(&dugReportSteps)` and `EmptyFloatArray(&raidReportSteps)` (sets `Num = 0`, calls `TArrayIntResizeTo(arr, 0)` when `Max != 0`); loops `i` from 0 to `dugCount` adding `dugAccum` to `dugReportSteps` and incrementing `dugAccum += DugReportStepProgress`; loops `i` from 0 to `raidCount` adding `raidAccum` to `raidReportSteps` and incrementing `raidAccum += DEARaidReportStepProgress`; when `EntConnections.Num >= 1` iterates each `conn` in `EntConnections`, and for each finds the first `step` in `dugReportSteps` where `!(conn.LastReportedProgress >= step)` and sets `conn.NextProgressReport = step` then breaks (or sets nothing if all steps fail), then finds the first `step` in `raidReportSteps` where `!(conn.LastReportedRaidProgress >= step)` and sets `conn.NextRaidProgressReport = step` then breaks. Field changes: `dugReportSteps.Num/Data/Max`, `raidReportSteps.Num/Data/Max`, each `conn.NextProgressReport` (conditionally), each `conn.NextRaidProgressReport` (conditionally). Conditions gate `EntConnections.Num >= 1` and the `>= step` comparisons.

## 140487c70.cpp

`ATS_Manager::RecalcProgressReportsForConn(int32 connectionIndex)` returns without doing anything when `connectionIndex >= EntConnections.Num`; otherwise it reads `dug = dugReportSteps`, `raid = raidReportSteps`, `dugCount = dugReportSteps.Num`, `raidCount = raidReportSteps.Num`; loops `i` from 0 to `dugCount - 1` and when `!(EntConnections.Data[connectionIndex].LastReportedProgress >= dug.Data[i])` it sets `EntConnections.Data[connectionIndex].NextProgressReport = dug.Data[i]` and breaks; loops `i` from 0 to `raidCount - 1` and when `!(EntConnections.Data[connectionIndex].LastReportedRaidProgress >= raid.Data[i])` it sets `EntConnections.Data[connectionIndex].NextRaidProgressReport = raid.Data[i]` and breaks. Field changes: `EntConnections.Data[connectionIndex].NextProgressReport` (conditionally, first failing step only), `NextRaidProgressReport` (conditionally, first failing step only).

## 140488030.cpp

`AWorldTimeAndConditions::RecoverDataSnapshot(bool nativeRecover)` returns without doing anything when `!currentFactors`; otherwise reads `factors = currentFactors`, calls `oldNum = PadFloats(factors)` which pads `f->factorFloats` with `0.0f` entries via `AddFloat` (`Num++`, grow via `TArrayFloatResizeGrow` when `Num > Max`, `Data[index] = value`) from `oldNum` to `targetFloatsCount` and returns `oldNum`; returns when `oldNum == 0`; otherwise reads `day = factorFloats.Data[50]`, `hour = factorFloats.Data[51]`, `minute = factorFloats.Data[52]`, sets `earlyNiceWeatherEnabled = IsOne(Data[53])` (returns true when `value == 1.0f`), `earlyWSCeremonyEnd = IsOne(Data[54])`, `earlyWSEnabledDay = (int32)Data[55]`, `earlyWSEnabledHour = Data[56]`; computes `iDay = (int32)day`, `iHour = (int32)hour`, `iMinute = (int32)minute`; when `nativeRecover == true && iDay + iHour + iMinute > 0` it reads `time = timeProfileInstance` and sets `time->iDay = iDay`, `iHour = iHour`, `iMinute = iMinute`, `iSec = 0.0f`, calls `time->NormalizeTime()`; calls `RecoverFactors(currentFactors)` which sets `f->rainValue = Data[100]`, `cloudsLevel = Data[101]`, `sunRaysAngle = Data[102]`, `isRaining = IsOne(Data[103])`, `fogState = IsOne(Data[104])`, `fogLevel = Data[105]`, `sunVisibility = IsOne(Data[106])`, `*(bool*)&f->unknown_16d[0] = IsOne(Data[107])`, `sunOrbit = Data[110]`, `sunOrbitAngle = Data[111]`, `sunOrbitDistance = Data[112]`, `sunLumens = Data[113]`, `brightnessLevel = Data[114]`, `moonOrbit = Data[115]`, `moonOrbitAngle = Data[116]`, `orbitPhase = Data[117]`, `atmosphereSunReflections = Data[118]`, `sunPower = Data[119]`, `starsIntensity = Data[120]`; when `!weatherProfileInstance->rootHandler` sets `weatherProfileInstance->rootHandler = this`; calls `weatherProfileInstance->RecoverDataSnapshot()`. Field changes: `factorFloats.Num/Data/Max` (via PadFloats), `earlyNiceWeatherEnabled`, `earlyWSCeremonyEnd`, `earlyWSEnabledDay`, `earlyWSEnabledHour`, `time->iDay/iHour/iMinute/iSec` (conditionally), `f->rainValue/cloudsLevel/sunRaysAngle/isRaining/fogState/fogLevel/sunVisibility/unknown_16d[0]/sunOrbit/sunOrbitAngle/sunOrbitDistance/sunLumens/brightnessLevel/moonOrbit/moonOrbitAngle/orbitPhase/atmosphereSunReflections/sunPower/starsIntensity`, `weatherProfileInstance->rootHandler` (conditionally).

## 140488300.cpp

`UCepWeatherComponent::RecoverDataSnapshot()` reads `saved = rootHandler->currentFactors->factorFloats.Data`; computes `today = (int32)saved[196]`, `hour = (int32)saved[197]`, `tomorrow = today + 1`; subtracts `yearDaysLen` from `today` while `today >= yearDaysLen`, and from `tomorrow` while `tomorrow >= yearDaysLen`; reads `logger = rootHandler->seasonClouds.Data[today]`, `next = rootHandler->seasonClouds.Data[tomorrow]`, calls `Unknown_14047e110(logger, next, 200, MarkupIndex(logger, (float)hour))`; repeats with `seasonRainDetails` (pass 250) and `seasonHeatProfile` (pass 300); repeats again with `seasonClouds` (pass 350). `MarkupIndex` computes `hours` by decrementing `hour` by 1.0f while `hour > 1.0f`, then `markups` by subtracting `logger->markupHourStep` while `hour > markupHourStep`, returns `hours * markupsPerHour + markups`. Field changes: none by this function itself; `Unknown_14047e110` may change fields. Conditions gate none except the while-loop wraps.

## 140488550.cpp

`ABU_ManagerActor::RefreshBuildingObjects()` returns without doing anything when `UpgradeLines.Num < 1`; otherwise iterates each `line` in `UpgradeLines`, calls `line->AdaptMaxLevel()` when `line->MaxLevelAutoAdaptAfterLoad`, and when `line->CurrentLevel >= 0` calls `line->ProcessForLevel(level)` for `level` from 0 to `CurrentLevel` inclusive. Field changes: none by this function itself; `AdaptMaxLevel` sets `MaxLevel`, `ProcessForLevel` may change fields. Conditions gate `MaxLevelAutoAdaptAfterLoad` and `CurrentLevel >= 0`.

## 1404885f0.cpp

`ABU_UpgradeLineActor::RefreshDetails()` calls `ProcessForLevel(CurrentLevel)`. It changes no fields itself; `ProcessForLevel` may change fields.

## 140488600.cpp

`ABU_UpgradeLineActor::RefreshDetailsAfterLoad()` calls `AdaptMaxLevel()` when `MaxLevelAutoAdaptAfterLoad`; when `CurrentLevel >= 0` calls `ProcessForLevel(level)` for `level` from 0 to `CurrentLevel` inclusive. It changes no fields itself; `AdaptMaxLevel` sets `MaxLevel`, `ProcessForLevel` may change fields. Conditions gate `MaxLevelAutoAdaptAfterLoad` and `CurrentLevel >= 0`.

## 140488e30.cpp

`Unknown_140488e30(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id = it.Bits.CurrentBitIndex` it calls `HashElement(set, id, Elements.Data[id])` which sets `element.HashIndex = GetTypeHash(element.Key) & (set->HashSize - 1)` where `GetTypeHash(key) = HashCombine((uint32)((uint64)key >> 4), 0)`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, and `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 1404890c0.cpp

`Unknown_1404890c0(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id` it calls `HashElement(set, id, Elements.Data[id])` which sets `element.HashIndex = element.Key & (set->HashSize - 1)`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 1404892d0.cpp

`Unknown_1404892d0(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id` it calls `HashElement(set, id, Elements.Data[id])` which sets `element.HashIndex = element.Key & (set->HashSize - 1)`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 1404894f0.cpp

`Unknown_1404894f0(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id` it calls `HashElement(set, id, Elements.Data[id])` which sets `element.HashIndex = element.Key & (set->HashSize - 1)`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 140489710.cpp

`Unknown_140489710(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id` it calls `HashElement(set, id, Elements.Data[id])` which sets `element.HashIndex = element.Key & (set->HashSize - 1)`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, and `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 140489bb0.cpp

`Unknown_140489bb0(FSet* set)` reads `hash = &set->Hash`; when `hash->Secondary` is non-null it reallocs `hash->Secondary = (int32*)FMemory_Realloc(hash->Secondary, 0, 0)`; reads `size = set->HashSize`; when `size != 0` it calls `ResizeInlineHash(&set->Hash, 0, size, sizeof(int32))`, writes `Bucket(set, i) = -1` for every `i` in `0..size-1`, then iterates each allocated element via the bit iterator: for each `id` it calls `HashElement(set, id, Elements.Data[id])` which sets `keyHash = StrihashDeprecated(element.Key.Num ? element.Key.Data : L"")`, `element.HashIndex = (set->HashSize - 1) & keyHash`, `element.HashNextId = GetTypedHash(set, element.HashIndex)`, and `GetTypedHash(set, element.HashIndex) = id`; then clears the visited bit and seeks the next. Field changes: `hash->Secondary` (reallocated to 0), every `Bucket` set to -1, every element's `HashIndex` and `HashNextId` rewritten. Conditions gate the `Secondary` realloc and the whole rehash on `size != 0`.

## 140489dc0.cpp

`UWTACFactorsComponent::Reinitialize()` loops `i` from `factorFloats.Num` to `targetFloatsCount - 1` inclusive, calling `AddFloat(&factorFloats, 0.0f)` each time (`index = arr->Num++`, grow via `TArrayFloatResizeGrow(arr, index)` when `arr->Num > arr->Max`, `arr->Data[index] = 0.0f`). Field changes: `factorFloats.Num`, `factorFloats.Data[index]` (new entries set to 0.0f), `factorFloats.Max` (maybe, via grow). Condition: loop only runs while `factorFloats.Num < targetFloatsCount`.

## 140489e50.cpp

`Unknown_140489e50(FIntSet* set, int32 key)` sets `removed = 0`; returns 0 when `set->Num - set->NumFreeIndices == 0`; otherwise walks the hash chain from `GetTypedHash(*set, key)` through `set->Elements[id].NextId` while `id != -1`, and on the first `element.Value == key` match it unlinks the node: it finds the predecessor by walking `for (int32* next = &GetTypedHash(*set, element.HashIndex); *next != -1; next = &set->Elements[*next].NextId)` until `*next == id`, then sets `*next = element.NextId` and breaks; calls `Unknown_14037a610(set, id, 1)`, sets `removed = 1`, breaks; returns `removed`. Field changes: `set->Elements[...].NextId` via unlink, whatever `Unknown_14037a610` does (count passed as 1).

## 14048a0a0.cpp

`Unknown_14048a0a0(FSparseArray16* array, int32 index, int32 count)` returns without doing anything when `count == 0`; otherwise it loops `count` times: when `array->NumFreeIndices` is non-zero it sets `array->Data[array->FirstFreeIndex].PrevFreeIndex = index`; then it sets `link.PrevFreeIndex = -1`, `link.NextFreeIndex = array->NumFreeIndices > 0 ? array->FirstFreeIndex : -1`, `array->FirstFreeIndex = index`, increments `array->NumFreeIndices`, clears the bit `GetData(array->AllocationFlags)[index / 32] &= ~mask` where `mask` starts as `_rotl(1, index)` and rotates left by 1 each iteration, and increments `index`. Field changes: `array->Data[array->FirstFreeIndex].PrevFreeIndex` (conditionally), `array->Data[index].PrevFreeIndex`, `array->Data[index].NextFreeIndex`, `array->FirstFreeIndex`, `array->NumFreeIndices`, `GetData(array->AllocationFlags)[index/32]` bits cleared.

## 14048a160.cpp

`Unknown_14048a160(FSparseSlots* array, int32 index, int32 count)` loops while `count` is non-zero, decrementing each iteration: when `array->NumFreeIndices` is non-zero it sets `array->Data[array->FirstFreeIndex].PrevFreeIndex = index`; then it sets `slot.PrevFreeIndex = -1`, `slot.NextFreeIndex = array->NumFreeIndices > 0 ? array->FirstFreeIndex : -1`, `array->FirstFreeIndex = index`, increments `array->NumFreeIndices`, builds `FBitReference bit = { GetBits(array->Flags)[index / 32], 1u << (index & 31) }` and calls `ClearBit(bit)` which does `bit.Word &= ~bit.Mask`, then increments `index`. Field changes: `array->Data[array->FirstFreeIndex].PrevFreeIndex` (conditionally), `array->Data[index].PrevFreeIndex`, `array->Data[index].NextFreeIndex`, `array->FirstFreeIndex`, `array->NumFreeIndices`, `GetBits(array->Flags)[index/32]` bit cleared.

## 14048b040.cpp

`ATS_Manager::ReserveAndGetNextActorIndex()` returns `NextIndexGen++` (post-increment, returns the old value). Field changes: `NextIndexGen` incremented by 1.

## 14048b050.cpp

`UAddictionComp::ResetData()` calls `EmptyAddictionData(&AddictionData)` which sets `arr->Num = 0` and, when `arr->Max != 0`, calls `TArrayAddictionMarkResizeTo(arr, 0)`. Field changes: `AddictionData.Num` set to 0, `AddictionData.Max` resized to 0 (when previously non-zero).

## 14048b070.cpp

`ALockpickPuzzle::ResetPuzzle(bool generateNew)` when `generateNew == true` sets `targetedBobbyPinAngle = RandRange(dfcRangeMin.Data[difficultyLevel], dfcRangeMax.Data[difficultyLevel])` and `targetedScrewDriverAngle = RandRange(screwDriverRangeMin.Data[difficultyLevel], screwDriverRangeMax.Data[difficultyLevel])` where `RandRange(min, max) = min + (max - min) * ((float)rand() * (1.0f / 32767.0f))`, and sets `hasReset = false`; then unconditionally sets `elapsedTime = 0.0f`, `tempTimer = 0.0f`, `currentTime = 0.0f`, `bobbyPinAngle = 0.0f`, `screwDriverAngle = ScrewDriverStartAngle`, `bobbyPinHealth = 100.0f`; computes `margin = difficultyAngleMargins.Data[difficultyLevel]`, `maxFailAngle = margin * margin + targetedBobbyPinAngle`, caps `maxFailAngle = 360.0f` when `maxFailAngle >= 360.0f`; sets `flag43c = false`, `flag43d = false`, `boobyPinBroke = false`, `isUnlocked = false`, `flag43f = false`, `flag440 = false`, `flag43e = false`. Field changes: `targetedBobbyPinAngle`, `targetedScrewDriverAngle`, `hasReset` (conditionally on generateNew), `elapsedTime`, `tempTimer`, `currentTime`, `bobbyPinAngle`, `screwDriverAngle`, `bobbyPinHealth`, `maxFailAngle`, `flag43c`, `flag43d`, `boobyPinBroke`, `isUnlocked`, `flag43f`, `flag440`, `flag43e`.

## 14048b1d0.cpp

`TArray160ResizeForCopy(TArray<FElem160>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem160), 0)`, computes `numElements = quantized / sizeof(FElem160)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem160*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem160), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b260.cpp

`TArray24ResizeForCopy(TArray<FElem24>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem24), 0)`, computes `numElements = quantized / sizeof(FElem24)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem24*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem24), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b2f0.cpp

`TArray32ResizeForCopy(TArray<FElem32>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it computes `numElements = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem32), 0) / sizeof(FElem32)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem32*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem32), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b360.cpp

`TArray56ResizeForCopy(TArray<FElem56>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem56), 0)`, computes `numElements = quantized / sizeof(FElem56)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem56*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem56), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b3f0.cpp

`TArray136ResizeForCopy(TArray<FElem136>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem136), 0)`, computes `numElements = quantized / sizeof(FElem136)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem136*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem136), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b480.cpp

`TArray16ResizeTo(TArray<FElem16>* arr, int32 newMax, int32 currentMax)` when `newMax != 0` computes `quantized = FMemory_QuantizeSize((uint64)(int64)newMax * sizeof(FElem16), 0) / sizeof(FElem16)`, sets `quantized = 0x7fffffff` when `newMax > quantized`, and sets `newMax = quantized`; when `newMax != currentMax` it calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)(int64)newMax * sizeof(FElem16), 0)` when `data || newMax != 0`; sets `arr->Max = newMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b4f0.cpp

`TArray12ResizeForCopy(TArray<FElem12>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem12), 0)`, computes `numElements = quantized / sizeof(FElem12)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem12*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem12), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b580.cpp

`TArray20ResizeForCopy(TArray<FElem20>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem20), 0)`, computes `numElements = quantized / sizeof(FElem20)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem20*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem20), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b610.cpp

`TArray80ResizeForCopy(TArray<FElem80>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem80), 0)`, computes `numElements = quantized / sizeof(FElem80)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem80*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem80), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b6a0.cpp

`TArray2CResizeForCopy(TArray<FElem2C>* arr, int32 newMax, int32 prevMax)` computes `allocatedMax = newMax`; when `newMax != 0` it quantizes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FElem2C), 0)`, computes `numElements = quantized / sizeof(FElem2C)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `allocatedMax = numElements`; when `allocatedMax != prevMax` it reallocs `arr->Data = (FElem2C*)FMemory_Realloc(arr->Data, (uint64)allocatedMax * sizeof(FElem2C), 0)` when `arr->Data || allocatedMax != 0`; sets `arr->Max = allocatedMax`. Field changes: `arr->Data` (reallocated when condition met), `arr->Max`.

## 14048b720.cpp

`TArrayAddictionMarkResizeGrow(TArray<FAddictionMark>* arr, int32 prevNum)` reads `num = arr->Num`, sets `grow = 4`; when `arr->Max != 0 || (uint32)num > grow` it sets `grow = num + 3 * num / 8 + 16`; computes `quantized = FMemory_QuantizeSize(grow * sizeof(FAddictionMark), 0)`, `newMax = quantized / sizeof(FAddictionMark)`, sets `newMax = 0x7fffffff` when `num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)newMax * sizeof(FAddictionMark), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048b7c0.cpp

`TArray24ResizeGrow(TArray<FElem24>* arr)` reads `num = arr->Num`, sets `grow = 4`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem24), 0) / sizeof(FElem24)`, sets `newMax = 0x7fffffff` when `num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(&arr->Data, newMax)` which reallocs `*data = (FElem24*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElem24), 0)` when `*data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048b850.cpp

`TArray32ResizeGrow(TArray<FElem32>* arr)` reads `num = arr->Num`, sets `grow = 4`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem32), 0) / sizeof(FElem32)`, sets `newMax = 0x7fffffff` when `num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(&arr->Data, newMax)` which reallocs `*data = (FElem32*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElem32), 0)` when `*data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048b8d0.cpp

`TArray12ResizeGrow(TArray<FElem12>* arr)` sets `grow = 4`, `num = arr->Num`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem12), 0) / sizeof(FElem12)`, sets `newMax = 0x7fffffff` when `(int32)num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)newMax * sizeof(FElem12), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048b960.cpp

`TArray168ResizeGrow(TArray<FElem168>* arr)` sets `grow = 4`, `num = arr->Num`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem168), 0) / sizeof(FElem168)`, sets `newMax = 0x7fffffff` when `(int32)num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)newMax * sizeof(FElem168), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048ba00.cpp

`TArray40ResizeGrow(TArray<FElem40>* arr)` sets `grow = 4`, `num = arr->Num`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem40), 0) / sizeof(FElem40)`, sets `newMax = 0x7fffffff` when `(int32)num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)newMax * sizeof(FElem40), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate).

## 14048ba90.cpp

`TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum)` reads `num = arr->Num`, sets `grow = 4`; when `arr->Max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FTS_RaidLog), 0) / sizeof(FTS_RaidLog)`, sets `newMax = 0x7fffffff` when `num > newMax`; sets `arr->Max = newMax`; calls `Reallocate(&arr->Data, newMax)` which reallocs `*data = (FTS_RaidLog*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FTS_RaidLog), 0)` when `*data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated unconditionally at the end via Reallocate). The `prevNum` parameter is read but unused.

## 14048bb20.cpp

`Unknown_14048bb20(TArray<FElem16>* arr)` calls `CalculateSlackGrow(arr->Num, arr->Max)` exactly once, which sets `grow = 4`; when `max != 0 || (uint32)num > (uint32)grow` it sets `grow = num + 3 * num / 8 + 16`; computes `newMax = FMemory_QuantizeSize(grow * sizeof(FElem16), 0) / sizeof(FElem16)`, sets `newMax = 0x7fffffff` when `num > newMax`; returns `newMax`; the result is assigned to `arr->Max` inline, then `ResizeAllocation(arr->Data, arr->Max)` reallocs `data = (FElem16*)FMemory_Realloc(data, (uint64)newMax * sizeof(FElem16), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated via ResizeAllocation).

## 14048bba0.cpp

`TArrayA8ResizeShrink(TArray<FElemA8>* arr)` reads `max = arr->Max`, `num = arr->Num`, computes `slack = max - num`, `slackBytes = slack * sizeof(FElemA8)`, `newMax = max`; when `(slackBytes >= 0x4000 || 3 * num < 2 * max) && ((uint32)slack > 0x40 || num == 0)` it sets `newMax = num`, and when `newMax > 0` it sets `newMax = FMemory_QuantizeSize((uint64)num * sizeof(FElemA8), 0) / sizeof(FElemA8)`; when `newMax != arr->Max` it sets `arr->Max = newMax` and calls `Reallocate(&arr->Data, newMax)` which reallocs `*data = (FElemA8*)FMemory_Realloc(*data, (uint64)newMax * sizeof(FElemA8), 0)` when `*data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated when `newMax != arr->Max`). Conditions gate the shrink on slack size/ratio and slack threshold.

## 14048bc50.cpp

`TArray16ResizeShrink(TArray<FElem16>* arr)` calls `SlackShrink(arr->Num, arr->Max)` which computes `slack = max - num`; when `(((uint64)slack * 16) >= 16384 || 3 * num < 2 * max) && ((uint32)slack > 64 || num == 0)` it sets `result = num`, and when `result > 0` it sets `result = FMemory_QuantizeSize((uint64)num * sizeof(FElem16), 0) / sizeof(FElem16)`; otherwise `result = max`; returns `result`; when `newMax != arr->Max` it sets `arr->Max = newMax` and calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (int64)newMax * sizeof(FElem16), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated when `newMax != arr->Max`). Conditions gate the shrink on slack size/ratio and slack threshold.

## 14048bce0.cpp

`TArrayAddictionMarkResizeTo(TArray<FAddictionMark>* arr, int32 newMax)` when `newMax != 0` computes `quantized = FMemory_QuantizeSize((uint64)newMax * sizeof(FAddictionMark), 0)`, `numElements = quantized / sizeof(FAddictionMark)`, sets `numElements = 0x7fffffff` when `newMax > numElements`, and sets `newMax = numElements`; when `newMax != arr->Max` it sets `arr->Max = newMax` and calls `Reallocate(*(void**)&arr->Data, newMax)` which reallocs `data = FMemory_Realloc(data, (uint64)newMax * sizeof(FAddictionMark), 0)` when `data || newMax != 0`. Field changes: `arr->Max`, `arr->Data` (reallocated when `newMax != arr->Max`).

## 14048ce30.cpp

`Unknown_14048ce30(Unknown_14048ce30_Owner* self, TArray<int32>& data, int32 offset)` reads `self->values[0..9] = data.Data[offset + i]` for `i` in `0..9` when `data.Num >= self->count + offset`; then frees `data.Data` via `FMemoryFree` when non-null. Field changes: `self->values[0..9]` (conditionally); `data.Data` is released (freed).

## 14048cef0.cpp

`UEB_BodyHealth::RestoreFromData(TArray<float>& data, int32 index)` sets `nervousSystem = data.Data[index]`, `digestiveSystem = data.Data[index + 1]`, `urinaryTract = data.Data[index + 2]`, `liver = data.Data[index + 3]`, `kidneys = data.Data[index + 4]`, `circulatory = data.Data[index + 5]`, `respiratory = data.Data[index + 6]`, `heart = data.Data[index + 7]` when `data.Num >= saveInnerPropertiesCount + index`; then frees `data.Data` via `FMemoryFree` when non-null. Field changes: the 8 `UEB_BodyHealth` fields (conditionally); `data.Data` is freed.

## 14048cf90.cpp

`UEB_BrainFunctions::RestoreFromData(TArray<float>& data, int32 index)` sets `Mathematics = data.Data[index]`, `Navigation = data.Data[index + 1]`, `Observation = data.Data[index + 2]`, `Communication = data.Data[index + 3]` when `data.Num >= saveInnerPropertiesCount + index`; then frees `data.Data` via `FMemoryFree` when non-null. Field changes: the 4 `UEB_BrainFunctions` fields (conditionally); `data.Data` is freed.

## 14048cff0.cpp

`UEB_Perception::RestoreFromData(TArray<float>& data, int32 index)` computes `start = saveInnerPropertiesCount + index`; when `data.Num >= start` it sets `soundHal`, `VoiceHal`, `Scotomas`, `ColorTrans`, `SizeTrans`, `Contours`, `ImgCreation`, `SelfHearthHear`, `TimeMultiplier`, `FOVMultiplier`, `THC`, `THCSativa`, `Amfetamina`, `Metaamfetamina`, `MDMA`, `Ergolina`, `Tryptamina`, `Psylocybina`, `Alkaloid`, `Diamorfina`, `Piperydyna` from `data.Data[index]` through `data.Data[index + 20]`; then frees `data.Data` via `FMemoryFree` when non-null. Field changes: the 21 `UEB_Perception` fields (conditionally); `data.Data` is freed.

## 14048d160.cpp

`Unknown_14048d160_Owner::Unknown_14048d160(TArray<int32>* data, int32 index)` reads `values[0..4] = data->Data[index..index+4]` when `data->Num >= index + count`; then frees `data->Data` via `FMemoryFree` when non-null. Field changes: `values[0..4]` (conditionally); `data->Data` is freed.

## 14048d1d0.cpp

`UEB_Spirit::RestoreFromData(TArray<float>& data, int32 index)` sets `Afraid = data.Data[index]`, `Agrresive = data.Data[index + 1]`, `Sad = data.Data[index + 2]`, `Happy = data.Data[index + 3]`, `Calm = data.Data[index + 4]`, `Enraged = data.Data[index + 5]` when `data.Num >= saveInnerPropertiesCount + index`; then frees `data.Data` via `FMemoryFree` when non-null. Field changes: the 6 `UEB_Spirit` fields (conditionally); `data.Data` is freed.

## 14048d630.cpp

`AWorldTimeAndConditions::SaveDataSnapshot()` sets `debSaveMinute = (float)timeProfileInstance->iMinute`; sets `currentFactors->factorFloats.Data[50] = (float)timeProfileInstance->iDay`, `[51] = (float)iHour`, `[52] = debSaveMinute`, `[53] = 1.0f/0.0f` by `earlyNiceWeatherEnabled`, `[54] = 1.0f/0.0f` by `earlyWSCeremonyEnd`, `[55] = (float)earlyWSEnabledDay`, `[56] = earlyWSEnabledHour`; calls `SaveFactors(currentFactors)` which writes `factorFloats.Data[100..120]` from `rainValue`, `cloudsLevel`, `sunRaysAngle`, `isRaining`/`fogState`/`sunVisibility`/`*(bool*)&unknown_16d[0]` as 1.0f/0.0f, `fogLevel`, `sunOrbit`, `sunOrbitAngle`, `sunOrbitDistance`, `sunLumens`, `brightnessLevel`, `moonOrbit`, `moonOrbitAngle`, `orbitPhase`, `atmosphereSunReflections`, `sunPower`, `starsIntensity`; then calls `weatherProfileInstance->SaveDataSnapshot()`. Field changes: `debSaveMinute`, `currentFactors->factorFloats.Data[50..56]` and `[100..120]`. Condition: none on the main path; all writes unconditional once called (assumes `timeProfileInstance` and `currentFactors` non-null).

## 14048d900.cpp

`UCepWeatherComponent::SaveDataSnapshot()` reads `day = currentTimeInstance->iDay`, `nextDay = day + 1`, wraps both via `WrapDay` against `yearDaysLen` into `today`/`tomorrow`, reads `hour = (float)currentTimeInstance->iHour`, `minute = (float)currentTimeInstance->iMinute`; sets `rootHandler->currentFactors->factorFloats.Data[196] = (float)day`, `[197] = hour`, `[198] = minute`; then calls `sub_1404902b0(this, seasonClouds.Data[today], seasonClouds.Data[tomorrow], 200, MarkupIndex(logger, hour))`, repeats with `seasonRainDetails` (outIndex 250) and `seasonHeatProfile` (outIndex 300), and repeats again with `seasonClouds` (outIndex 350). Field changes: `rootHandler->currentFactors->factorFloats.Data[196..198]`, plus whatever `sub_1404902b0` writes. Condition: none on the main path.

## 14048dbb0.cpp

`UDayConditionsLogger_UE::SeekIndex(float hour)` computes `hourIndex` by decrementing `hour` by 1.0f while `hour > 1.0f`, then `subIndex` by subtracting `markupHourStep` while `hour > markupHourStep`, and returns `hourIndex * markupsPerHour + subIndex`. It changes no fields.

## 14048dc00.cpp

`UHumanoidComponent::SetAddictionLevel(AActiveSubstance* substance, float level)` when `value != 0.0f`: if `!SubstanceFloatMapContains(addictionList_raw, key)` it emplaces `{substance, level}` via `SubstanceFloatMapEmplace`, otherwise it sets `FindPairInSubstanceFloatMap(...)->Value = value`; when `value == 0.0f` and the key is present it calls `SubstanceFloatMapRemove(addictionList_raw, key)`. Field changes: `addictionList_raw` (entry added/updated/removed via the map helpers). Conditions gate insert vs update vs remove.

## 14048dcf0.cpp

`UWTACFactorsComponent::SetAtmosphereSunReflections(float value)` sets `atmosphereSunReflections = value`. Every write happens unconditionally.

## 14048dd00.cpp

`UWTACFactorsComponent::SetBrigthnesslevel(float value)` sets `brightnessLevel = value`. Every write happens unconditionally.

## 14048dd10.cpp

`UEB_BaseFactors::SetClassBasics()` sets `innerType = 1` and `saveInnerPropertiesCount = 20`. Every write happens unconditionally.

## 14048dd30.cpp

`UEB_BodyHealth::SetClassBasics()` sets `innerType = 2` and `saveInnerPropertiesCount = 20`. Every write happens unconditionally.

## 14048dd50.cpp

`UEB_BrainFunctions::SetClassBasics()` sets `innerType = 5` and `saveInnerPropertiesCount = 20`. Every write happens unconditionally.

## 14048dd70.cpp

`UEB_Perception::SetClassBasics()` sets `innerType = 4` and `saveInnerPropertiesCount = 25`. Every write happens unconditionally.

## 14048dd90.cpp

`UEB_Physical::SetClassBasics()` sets `innerType = 6` and `saveInnerPropertiesCount = 10`. Every write happens unconditionally.

## 14048ddb0.cpp

`UEB_Spirit::SetClassBasics()` sets `innerType = 3` and `saveInnerPropertiesCount = 10`. Every write happens unconditionally.

## 14048ddd0.cpp

`UWTACFactorsComponent::SetCloudsLevel(float value)` sets `cloudsLevel = value`. Every write happens unconditionally.

## 14048dde0.cpp

`UDdsSteamHelpersFunctionLibrary::SetConfigBool(FString* section, FString* key, bool value)` calls `ConfigSetBool(GConfig, section->Text.Num ? section->Text.Data : L"", key->Text.Num ? key->Text.Data : L"", value, GGameIni)`, then frees `section->Text.Data` via `FMemoryFree` when non-null and `key->Text.Data` via `FMemoryFree` when non-null. Field changes: none on the objects themselves; the `section` and `key` string buffers are released (freed). The `ConfigSetBool` call may write config state.

## 14048de50.cpp

`ATS_Manager::SetDebDigFactor(float factor)` sets `DebugDigSpeedFactor = factor`. Every write happens unconditionally.

## 14048de60.cpp

`UWTACFactorsComponent::SetFactorFloatData(int32 index, float value)` sets `factorFloats.Data[index] = value`. Every write happens unconditionally; assumes `index` is within `factorFloats` bounds.

## 14048de70.cpp

`UWTACFactorsComponent::SetFogLevel(float value)` sets `fogLevel = value`. Every write happens unconditionally.

## 14048de80.cpp

`UWTACFactorsComponent::SetFogState(bool state)` sets `fogState = state`. Every write happens unconditionally.

## 14048de90.cpp

`ATS_TunnelEntrence::SetManagerIndex(int32 index)` sets `StartGameManaged = true` and `ManagerIndex = index`. Every write happens unconditionally.

## 14048e280.cpp

`UWTACFactorsComponent::SetMoonOrbit(float value)` sets `moonOrbit = value`. Every write happens unconditionally.

## 14048e290.cpp

`UWTACFactorsComponent::SetOrbitPhase(float value)` sets `orbitPhase = value`. Every write happens unconditionally.

## 14048e2a0.cpp

`UWTACFactorsComponent::SetRainState(bool state)` sets `isRaining = state`; when `!state` it sets `rainValue = 0.0f`, otherwise it sets `rainValue = 0.01f`. Field changes: `isRaining`, `rainValue` (conditionally on `state`).

## 14048e2d0.cpp

`UWTACFactorsComponent::SetRainValue(float value)` sets `rainValue = value`. Every write happens unconditionally.

## 14048e2e0.cpp

`UWTACFactorsComponent::SetStarsIntensity(float value)` sets `starsIntensity = value`. Every write happens unconditionally.

## 14048e2f0.cpp

`UWTACFactorsComponent::SetSunLumens(float value)` sets `sunLumens = value`. Every write happens unconditionally.

## 14048e300.cpp

`UWTACFactorsComponent::SetSunOrbitAngle(float value)` sets `sunOrbitAngle = value`. Every write happens unconditionally.

## 14048e310.cpp

`UWTACFactorsComponent::SetSunOrbitDistance(float value)` sets `sunOrbitDistance = value`. Every write happens unconditionally.

## 14048e320.cpp

`UWTACFactorsComponent::SetSunOrbitProgress(float progress)` when `progress > 0.0f && progress < 360.0f` computes `progress /= 360.0f` and when the result is `> 0.0f && < 1.0f` it sets `sunOrbit = progress * 2.0f - 1.0f` and returns; otherwise it sets `sunOrbit = progress <= 0.0f ? -1.0f : 1.0f`. Field changes: `sunOrbit` (always set, either in the normalized branch or the fallback). Conditions gate which formula is used.

## 14048e370.cpp

`UWTACFactorsComponent::SetSunPower(float value)` sets `sunPower = value`. Every write happens unconditionally.

## 14048e380.cpp

`UWTACFactorsComponent::SetSunRaysAngle(float value)` sets `sunRaysAngle = value`. Every write happens unconditionally.

## 14048e390.cpp

`UWTACFactorsComponent::SetSunVisibility(bool visible)` sets `sunVisibility = visible`. Every write happens unconditionally.

## 14048e3a0.cpp

`AHumanoidActor::SetTestInt(int32 newVal)` sets `testInt = newVal`. Every write happens unconditionally.

## 14048e3b0.cpp

`AWorldTimeAndConditions::SetTime(int32 day, int32 hour, int32 minute)` reads `timeProfile = timeProfileInstance` and sets `timeProfile->iDay = day`, `timeProfile->iHour = hour`, `timeProfile->iMinute = minute`, `timeProfile->iSec = 0.0f`, then calls `timeProfile->NormalizeTime()`. Field changes: `timeProfile->iDay`, `iHour`, `iMinute`, `iSec` (and whatever `NormalizeTime` changes). Assumes `timeProfileInstance` non-null.

## 14048e3e0.cpp

`AWorldTimeAndConditions::SetTimeMulptiplier(float multiplier, float transitionTime)` reads `timeProfile = timeProfileInstance`; when `transitionTime > 0.0f` it sets `end = timeProfile->TransitionTimeAccumulator`, `timeProfile->TransitionTimeStart = end`, `end += transitionTime`, `timeProfile->TransitionTargetMultiplier = multiplier`, `timeProfile->TransitionStartMultiplier = timeProfile->iTimeMultiplier`, `timeProfile->bTimeMultiplierTransition = true`, `timeProfile->TransitionTimeAccumulator = end`, `timeProfile->TransitionTimeEnd = end`; otherwise it sets `timeProfile->iTimeMultiplier = multiplier`; finally it sets `ultraSkyInited = false`. Field changes: `timeProfile->TransitionTimeStart/Accumulator/TargetMultiplier/StartMultiplier/bTimeMultiplierTransition/TimeEnd` (transition branch) or `timeProfile->iTimeMultiplier` (immediate branch), plus `ultraSkyInited`. Condition: `transitionTime > 0.0f` gates transition setup vs immediate set.

## 14048e450.cpp

`UHumanoidComponent::SetToleranceLevel(AActiveSubstance* substance, float level)` when `value != 0.0f`: if `!SubstanceFloatMapContains(toleranceList_raw, key)` it emplaces `{substance, level}` via `SubstanceFloatMapEmplace`, otherwise it sets `FindPairInSubstanceFloatMap(...)->Value = value`; when `value == 0.0f` and the key is present it calls `SubstanceFloatMapRemove(toleranceList_raw, key)`. Field changes: `toleranceList_raw` (entry added/updated/removed via the map helpers). Conditions gate insert vs update vs remove.

## 14048e540.cpp

`AWorldTimeAndConditions::SetUltraSkyInit()` sets `ultraSkyInited = true`. Every write happens unconditionally.

## 14048e550.cpp

`UDayConditionsLogger_UE::SetValueByHour(float hour, float value)` computes `hourIndex` by decrementing `hour` by 1.0f while `hour > 1.0f`, then `subIndex` by subtracting `markupHourStep` while `hour > markupHourStep`, computes `index = hourIndex * markupsPerHour + subIndex`; when `index < 0 || index > 71` it sets `ttIndex = (float)index`; then calls `SetValueByIndex(index, value)`. Field changes: `ttIndex` (conditionally); whatever `SetValueByIndex` writes.

## 14048f080.cpp

`UCepWeatherComponent::SetupRain(int32 dayIndex, float duration, float density)` computes `startHour = RandRange(24.0f - duration)` where `RandRange(max) = ((float)rand() * (1.0f / 32767.0f)) * max`, sets `seasonRainStartHour.Data[dayIndex] = startHour`, `seasonRainEndHour.Data[dayIndex] = startHour + duration`, `seasonRainDensity.Data[dayIndex] = density`, and returns `true`. Field changes: `seasonRainStartHour.Data[dayIndex]`, `seasonRainEndHour.Data[dayIndex]`, `seasonRainDensity.Data[dayIndex]`. Every write happens unconditionally.

## 14048f110.cpp

`ResetNextSingletonGlobal()` sets `Unknown_0x142b771c8 = 1`, `Unknown_0x142b771c6 = 1`, `Unknown_0x142b771c2 = 0`; reads `obj = GEngine->GameSingleton`; when `obj && IsChildOf(*(uint8**)(obj + 0x10), UNextSingletonStaticClass())` it sets `gNextSingleton = !IsValidLowLevelFast(obj) ? nullptr : (UNextSingleton*)obj`; otherwise it sets `gNextSingleton = nullptr`. Field changes: `Unknown_0x142b771c8`, `Unknown_0x142b771c6`, `Unknown_0x142b771c2` (globals), `gNextSingleton` (global). Conditions gate which value `gNextSingleton` gets.

## 14048f1a0.cpp

`UShiroBlueprint::SimpleGrid(float spacingX, float spacingY, int32 width, int32 index, float& x, float& y)` when `index < width` sets `x = index * spacingX`, `y = 0.0f`; otherwise computes `column = index % width`, sets `x = column * spacingX`, `y = ((index - column) / width) * spacingY`. Field changes: `x`, `y` output parameters. Conditions gate row vs column computation.

## 14048f5c0.cpp

`UDayConditionsLogger_UE::StartCommitSession(float startTime)` sets `startCommitVal = 0.0f` when `startTime >= 0.0f`; then sets `committingMode = true`, `lastWriteIndex = -1`, `firstCommitIndex = -1`. Field changes: `startCommitVal` (conditionally), `committingMode`, `lastWriteIndex`, `firstCommitIndex`.

## 14048f5e0.cpp

`ATS_Manager::StartDEARaid(int32 entranceIndex, int32 depth, float gameTime)` returns without doing anything when `entranceIndex` is already in `RaidedEntrances`; otherwise it appends `entranceIndex` to `RaidedEntrances` via `AddRaidedEntrance` (`index = arr->Num++`, grow via `TArrayFloatResizeGrow(arr, index)` when `Num > Max`, `arr->Data[index] = value`); builds `entranceName` via `InitUndefinedName` (`Text.Data = 0`, `Num = 11`, `Max = 0`, grow via `TArrayWCharResizeGrow`, copy `L"Undefinded"` via `FMemoryCopy`), copies `EntrencesData.Data[TranslateActorToDataIndex(entranceIndex)].EntrenceName` into `entranceName` via `CopyFString` when `ValidateActorIndex(entranceIndex)` is true; builds `otherName` via `InitUndefinedName`; calls `PrintRaidMessage(2, 0, entranceName, otherName)`; calls `AddStartRaidLog(&RaidLog, gameTime, entranceIndex)` (`entry->Timestamp = gameTime`, `TypeIndex = 2`, `IndexA = entranceIndex`, `IndexB = -1`, `adtValue = 0.0f`, with grow via `TArrayRaidLogResizeGrow`); sets `startedAny = false`, `maxEndRaidTime = 0.0f`; when `EntConnections.Num >= 1` iterates each `conn` in `EntConnections`, skips (`continue`) when `entA != entranceIndex && conn.EntIndexB != entranceIndex`; sets `conn.BeeingRaided = true` when it was false, skips when `conn.DoubleRaidTime > 0.0f`; computes `otherEntrance`, sets `conn.RaidedEntranceA = true` or `conn.RaidedEntranceB = true` depending on which side matches `entranceIndex`, skips when the other side was already raided; sets `conn.RaidChainIndex = depth - 1` when `conn.RaidChainIndex < depth - 1`; when `otherAlreadyRaided` sets `conn.DoubleRaidTime = gameTime`, `conn.DoubleRaidProgress = conn.DugDistance / conn.TotalDistance`; otherwise calls `LogRaidAction(gameTime, 3, conn.EntIndexA, indexB, (float)conn.ConnectionIndex)`; reads `done = conn.Done`; when `done != true && !(0.0f < conn.DugDistance)` it calls `ConnectionRaided(conn.ConnectionIndex, gameTime, gameTime, depth)` and continues; otherwise computes `seekCount = DEARaidSeekSpeed.Num`, `speedIndex = raidDifficultyLevel` (clamped to `seekCount - 1` when `speedIndex >= seekCount`), `seekSpeed = DEARaidSeekSpeed.Data[speedIndex]` or `DEARaidSeekSpeedMetersPerGameHour` when `seekCount < 1`, multiplies by `conn.CurrentDEASeekSpeedFactor`, sets `startedAny = true`, computes `endRaidTime = 0.01f / seekSpeed * conn.DugDistance + gameTime`; when `otherAlreadyRaided` and `done` it computes `elapsed = gameTime - conn.RaidTime`, `remain = conn.EndRaidTime - conn.RaidTime`, `remain -= elapsed`, sets `conn.EndRaidTime = remain * 0.5f + gameTime`; otherwise sets `conn.RaidTime = gameTime`, `conn.EndRaidTime = endRaidTime`, copies `EntrencesData.Data[TranslateActorToDataIndex(otherEntrance)].EntrenceName` into `otherName` when `ValidateActorIndex(otherEntrance)` is true, calls `PrintRaidMessage(3, 0, entranceName, otherName)`; after the loop, when `startedAny == true && HasCooldownLock == false` sets `HasCooldownLock = true`; then loops again over `EntConnections` to compute `maxEndRaidTime` as the max of `conn.EndRaidTime` among `conn.BeeingRaided == true` connections; sets `LastEndRaidTime = maxEndRaidTime`; frees `otherName.Text.Data` and `entranceName.Text.Data` via `FMemoryFree` when non-null. Field changes: `RaidedEntrances` (Num/Data/Max), `conn.BeeingRaided`, `conn.RaidedEntranceA/B`, `conn.RaidChainIndex`, `conn.DoubleRaidTime`, `conn.DoubleRaidProgress`, `conn.RaidTime`, `conn.EndRaidTime` (various conditions), `HasCooldownLock`, `LastEndRaidTime`, plus `PrintRaidMessage`/`LogRaidAction`/`ConnectionRaided` side effects; `entranceName`/`otherName` buffers freed at the end.

## 14048fb00.cpp

`AWorldTimeAndConditions::StartFog()` sets `currentFactors->fogState = true`. Every write happens unconditionally.

## 14048fb10.cpp

`AWorldTimeAndConditions::StartRain()` reads `factors = currentFactors` and sets `factors->isRaining = true`, `factors->rainValue = 0.01f`. Every write happens unconditionally.

## 140490290.cpp

`AWorldTimeAndConditions::StoreInSaveSpace(int32 index, float value)` sets `currentFactors->factorFloats.Data[index] = value`. Every write happens unconditionally; assumes `index` is within `factorFloats` bounds.

## 140490530.cpp

`UAddictionComp::StoreSaveData(TArray<float>* saveData)` reads `saveNum = saveData->Num`, `needed = saveDataStride * AddictionData.Num + saveDataStart`; when `saveNum < needed` it appends `0.0f` to `saveData` via `AddFloat` (`index = arr->Num++`, grow via `TArrayFloatResizeGrow(arr, index)` when `Num > Max`, `Data[index] = value`) `(uint32)needed - (uint32)saveNum` times; sets `saveData->Data[0] = 1.0f`, `saveData->Data[saveDataStart - 1] = (float)AddictionData.Num`; then iterates each `mark` in `AddictionData`, computing `base = markIndex * saveDataStride + saveDataStart`, and sets `saveData->Data[base] = (float)mark.substanceIndex`, `[base+1] = mark.startTime`, `[base+2] = mark.value`, `[base+3] = mark.endTime`, `[base+4] = mark.sustainTime`, `[base+5] = mark.decayTime`, incrementing `markIndex` each iteration. Field changes: `saveData->Num`/`Data`/`Max` (via AddFloat and direct stores), `saveData->Data[0]`, `saveData->Data[saveDataStart - 1]`, and the per-mark slots at `base..base+5`. Conditions gate the padding loop on `saveNum < needed`.

## 140490db0.cpp

`UEB_BaseFactors::StoreSelfData(TArray<float>& data, int32 offset)` reads `num = data.Num`, `needed = saveInnerPropertiesCount + offset`; when `num < needed` it appends `0.0f` via `AddFloat` (`list.Num++`, grow via `TArrayFloatResizeGrow(&list, index)` when `Num > Max`, `Data[index] = value`) `(uint32)(needed - num)` times; then sets `data.Data[offset] = Strength`, `[offset+1] = purity`, `[offset+2] = Quality`, `[offset+3] = addictiveness`, `[offset+4] = toleranceFactor`, `[offset+5] = effectsEffectivnessFactor`, `[offset+6] = rateAbsorption`, `[offset+7] = rateDecomposition`, `[offset+8] = rateExcretion`, `[offset+9] = junkieHunger`. Field changes: `data.Num`/`Data`/`Max` (via padding), `data.Data[offset..offset+9]`. Condition: padding only when `num < needed`.

## 140490ec0.cpp

`UEB_BodyHealth::Unknown_140490ec0(TArray<float>* data, int32 start)` reads `num = data->Num`, `needed = saveInnerPropertiesCount + start`; when `num < needed` it loops `i` from `num` to `needed - 1`, each time `index = data->Num++`, grows via `TArrayFloatResizeGrow(data, index)` when `data->Num > data->Max`, and sets `data->Data[index] = 0.0f`; then reads `source = &nervousSystem` and sets `data->Data[start + i] = source[i]` for `i` in `0..7`. Field changes: `data->Num`/`Data`/`Max` (via padding), `data->Data[start..start+7]` from `nervousSystem` through `heart`. Condition: padding only when `num < needed`.

## 140490fb0.cpp

`UEB_BrainFunctions::StoreSelfData(TArray<float>& data, int32 index)` reads `num = data.Num`, `needed = saveInnerPropertiesCount + index`; when `num < needed` it loops `i` from `num` to `needed - 1`, each time `slot = data.Num++`, grows via `TArrayFloatResizeGrow(&data, slot)` when `data.Num > data.Max`, sets `data.Data[slot] = 0.0f`; then sets `data.Data[index] = Mathematics`, `[index+1] = Navigation`, `[index+2] = Observation`, `[index+3] = Communication`. Field changes: `data.Num`/`Data`/`Max` (via padding), `data.Data[index..index+3]`. Condition: padding only when `num < needed`.

## 140491070.cpp

`UEB_Perception::StoreSelfData(TArray<float>& data, int32 offset)` reads `num = data.Num`, `needed = saveInnerPropertiesCount + offset`; when `num < needed` it appends `0.0f` via `AddFloat` `(uint32)(needed - num)` times; then sets `data.Data[offset] = soundHal`, `[offset+1] = VoiceHal`, `[offset+2] = Scotomas`, `[offset+3] = ColorTrans`, `[offset+4] = SizeTrans`, `[offset+5] = Contours`, `[offset+6] = ImgCreation`, `[offset+7] = SelfHearthHear`, `[offset+8] = TimeMultiplier`, `[offset+9] = FOVMultiplier`, `[offset+10] = THC`, `[offset+11] = THCSativa`, `[offset+12] = Amfetamina`, `[offset+13] = Metaamfetamina`, `[offset+14] = MDMA`, `[offset+15] = Ergolina`, `[offset+16] = Tryptamina`, `[offset+17] = Psylocybina`, `[offset+18] = Alkaloid`, `[offset+19] = Diamorfina`, `[offset+20] = Piperydyna`. Field changes: `data.Num`/`Data`/`Max` (via padding), `data.Data[offset..offset+20]`. Condition: padding only when `num < needed`.

## 1404912f0.cpp

`UEB_Spirit::StoreSelfData(TArray<float>& data, int32 offset)` reads `num = data.Num`, `needed = saveInnerPropertiesCount + offset`; when `num < needed` it appends `0.0f` via `AddFloat` `(uint32)(needed - num)` times; then sets `data.Data[offset] = Afraid`, `[offset+1] = Agrresive`, `[offset+2] = Sad`, `[offset+3] = Happy`, `[offset+4] = Calm`, `[offset+5] = Enraged`. Field changes: `data.Num`/`Data`/`Max` (via padding), `data.Data[offset..offset+5]`. Condition: padding only when `num < needed`.

## 1404913d0.cpp

`UAbsorbedSubstanceComp::SubstanceHaveExcreted(float currentTime)` returns `currentTime > (calcRateDecomposition + calcRateAbsorption + calcRateExcretion) * (1.0f / 24.0f) + takenTime`. It changes no fields.

## 140491400.cpp

`UNextSingleton::TestCallFunction()` increments `callCount`; when `callCount >= 10000` it sets `callCount = 0`. Field changes: `callCount` (incremented, reset to 0 when >= 10000).

## 140491420.cpp

`Unknown_140491420(void* self, float deltaTime)` calls `Unknown_1411954d0(self, deltaTime)` and returns nothing. It changes no fields itself; `Unknown_1411954d0` may change fields.

## 140491430.cpp

`Unknown_140491430(void* self, float amount)` calls `Unknown_1411954d0(self, amount)`; reads `value = *(float*)(self + 0x32c) + amount`, writes `*(float*)(self + 0x32c) = value`; when `value > 1.0f` it increments `*(int32*)(self + 0x328)` by 1 and sets `*(float*)(self + 0x32c) = value - 1.0f`. Field changes: offset `0x32c` (float, always), offset `0x328` (int32, only when `value > 1.0f`).

## 1404931d0.cpp

`AWorldTimeAndConditions::Tick(float deltaTime)` calls `Unknown_1411954d0(this, deltaTime)`; returns without doing anything when `initiationState != true`; otherwise sets `timeProfileInstance->instanceTime += deltaTime`; when `calcRunning == true` it calls `Calc()` and sets `skippedCalcFrames = 0` when `innerCalcFrameSkip >= ++skippedCalcFrames`; otherwise it increments `timeSinceCalc` (aliased at `unknown_474`) by `deltaTime`, increments `framesSinceCalc` (aliased at `unknown_478`), and when `timeSinceCalc >= calculationInterval && framesSinceCalc > minNonCalcFrames` it sets `calcRunning = true` and `skippedCalcFrames = 0`. Field changes: `timeProfileInstance->instanceTime`, `skippedCalcFrames` (conditionally), `unknown_474`/`unknown_478` aliases (when `!calcRunning`), `calcRunning` (conditionally). Conditions gate `initiationState`, `calcRunning`, and the threshold comparison.

## 140493290.cpp

`Unknown_140493290(void* self)` calls `Unknown_141296020(self)` and returns nothing. It changes no fields itself; `Unknown_141296020` may change fields.

## 1404932a0.cpp

`Unknown_1404932a0(void* self, float amount)` calls `Unknown_141296020(self)`; reads `value = amount + *(float*)(self + 0x230)`, increments `*(int32*)(self + 0x22c)` by 1, writes `*(float*)(self + 0x230) = value`; when `value > 0.5f` it calls `sub_14046c3b0(self, value)` and sets `*(float*)(self + 0x230) = 0`. Field changes: offset `0x22c` (int32, incremented), offset `0x230` (float, set then possibly reset to 0). Condition: `value > 0.5f` gates the `sub_14046c3b0` call and reset.

## 140493600.cpp

`ABU_ManagerActor::UpgradeBought(int32 level, FString* name)` sets `bought = false`; returns `false` when `!HasLine(LineNameIndex_raw, name)` (which checks `*TMapFindId(map, &id.Index, key) != -1`); otherwise reads `line = FindLineEntry(LineNameIndex_raw, name)->Value` (null-deref if `FindLineEntry` returns 0); when `line->IsAvailable() == true && line->CurrentLevel < line->MaxLevel` it sets `line->CurrentLevel = level`, `bought = true`, and calls `line->ProcessForLevel(level)`; after the block it frees `name->Text.Data` via `FMemoryFree` when non-null; returns `bought`. Field changes: `line->CurrentLevel` (conditionally), whatever `ProcessForLevel` and `TMapFindId` do; `name->Text.Data` is freed.

## 1404936c0.cpp

`ABU_UpgradeLineActor::UpgradeToLevel(int32 level)` returns `false` when `IsAvailable() != true`; returns `false` when `CurrentLevel >= MaxLevel`; otherwise sets `CurrentLevel = level` and returns `true`. Field changes: `CurrentLevel` (conditionally). Conditions gate on `IsAvailable()` and `CurrentLevel < MaxLevel`.

## 140495090.cpp

`UNextSingleton::ValidateWorld()` returns `loadData_0e0 != nullptr`. It changes no fields.

## 1404950a0.cpp

`UNextSingleton::WTACRecover()` calls `WTAC->RecoverDataSnapshot(nativeTimeRecover)` when `hasWTAC == 1`. It changes no fields itself; `RecoverDataSnapshot` may change fields. Condition: `hasWTAC == 1`.

## 1404950c0.cpp

`UNextSingleton::WTACStoreInSaveSpace()` calls `WTAC->SaveDataSnapshot()` when `hasWTAC == true`. It changes no fields itself; `SaveDataSnapshot` may change fields. Condition: `hasWTAC == true`.

## 1404950e0.cpp

`UShiroBlueprint::WeightedArrayRand(TArray<float>& values)` returns `0` when `values.Num <= 0`; otherwise it computes `randValue = (double)((float)rand() * (1.0f / 32767.0f))`, `total = sum of values.Data[i]` over all `i`; loops `i` from 0 to `values.Num - 1`, subtracting `(double)values.Data[i] / total` from `randValue`, and when `randValue <= 0.0` it frees `values.Data` via `FMemoryFree` and returns `picked` (which is `i`); after the loop it frees `values.Data` and returns `0`. Field changes: `values.Data` is freed (released) on every exit path; `values.Num`/`Max` are not changed by this function.

## 140495270.cpp

`ACepWeatherProfile::YearDay()` returns `0` when `!currentTimeInstance`; otherwise computes `curDay = (float)currentTimeInstance->iDay`, `yearLen = (float)yearDaysLen`, subtracts `yearLen` from `curDay` while `curDay > yearLen`, and returns `(int32)curDay`. It changes no fields.

## 1404952b0.cpp

`UCepWeatherComponent::YearDay()` returns `0` when `currentTimeInstance == nullptr`; otherwise computes `day = (float)currentTimeInstance->iDay`, `yearDays = (float)yearDaysLen`, subtracts `yearDays` from `day` while `day >= yearDays`, and returns `(int32)day`. It changes no fields.

## 1404952f0.cpp

`ACepWeatherProfile::YearPassed()` returns `0.0f` when `!currentTimeInstance`; otherwise computes `curDay = currentTimeInstance->dayFloatResult()`, `yearLen = (float)yearDaysLen`, subtracts `yearLen` from `curDay` while `curDay > yearLen`, and returns `InverseLerpClamped(0.0f, yearLen, curDay)` where `InverseLerpClamped(from, to, value)` returns `1.0f - InverseLerp(to, from, value, false)` when `!(to >= from)`, `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`. It changes no fields itself; `dayFloatResult` may change fields.

## 140495390.cpp

`UCepWeatherComponent::YearPassed()` returns `0.0f` when `!currentTimeInstance`; otherwise computes `curDay = currentTimeInstance->dayFloatResult()`, `yearLen = (float)yearDaysLen`, subtracts `yearLen` from `curDay` while `curDay > yearLen`, and returns `InverseLerpClamped(0.0f, yearLen, curDay)` (same helper as above). It changes no fields itself; `dayFloatResult` may change fields.

## 140495430.cpp

`ATimeProfile::addMinutes(int32 minutes)` sets `iMinute += minutes` and calls `NormalizeTime()`. Field changes: `iMinute`, plus whatever `NormalizeTime` changes.

## 140495440.cpp

`ATimeProfile::addSeconds(float seconds)` sets `iSec += seconds` and calls `NormalizeTime()`. Field changes: `iSec`, plus whatever `NormalizeTime` changes.

## 140495460.cpp

`Unknown_140495460(const FVector& from, const FVector& to)` computes `dx = to.X - from.X`, `dy = to.Y - from.Y`, `angle = Unknown_1404ca920(dx, dy)`; computes `SinCos(&s, &c, angle * 0.5f)` where `SinCos` reduces `value` modulo `2*pi` via a quotient, determines `sign` based on `y` being `> pi/2` or `< -pi/2`, then computes a polynomial sine and cosine; returns `Unknown_140495460Quat{0.0f, 0.0f, -s, c}`. It changes no fields.

## 1404955d0.cpp

`ATrainControllerCode::calcSegmentDistanceToLeader(int32 segmentIndex)` sets `totalDistance = 0.0f`; when `segmentsInit > 0` it loops `i` from 0 to `segmentIndex` inclusive, adding `segments[i]->modelLength` to `totalDistance`; returns `totalDistance`. Field changes: none.

## 140495680.cpp

`ATrainControllerCode::calcSingleSegment(ATrainRealSegment* segment)` returns without doing anything when `segment == nullptr`; when `segment->hasEngine == true` it adds `segment->enginePower` to `forwardEnginePower` when `segment->backwardDirectionEngine == false` else to `backwardEnginePower`; then adds `segment->weigth` to `totalWeigth`. Field changes: `forwardEnginePower` or `backwardEnginePower` (conditionally), `totalWeigth` (always). Conditions gate on `segment` null, `hasEngine`, `backwardDirectionEngine`.

## 1404956f0.cpp

`ATrainControllerCode::calcTotalFrictionForce()` sets `factor = 0.0f`; when `slopeAngle > 0.0f` it sets `factor = 1.0f` when `slopeAngle >= 1.04719758f` else `factor = slopeAngle * 0.95492965f`; when `factor > 0.01f` it sets `factor = FrictionCurve(factor, 3)`; returns `factor < 0.9f ? factor : 0.9f`. Field changes: none. Conditions gate on `slopeAngle`, `factor > 0.01f`, `factor >= 0.9f`.

## 140495750.cpp

`ATrainControllerCode::calcTotalWeigthAndPower()` sets `forwardEnginePower = 0.0f`, `backwardEnginePower = 0.0f`, `hasForwardPower = false`, `hasBackwardPower = false`, `totalWeigth = 0.0f`; calls `AddSegmentPowerAndWeight(this, unknown_328)` which does nothing when `segment == nullptr`, otherwise adds `segment->enginePower` to `forwardEnginePower` (when `segment->hasEngine && !segment->backwardDirectionEngine`) or to `backwardEnginePower` (when `hasEngine && backwardDirectionEngine`), and adds `segment->weigth` to `totalWeigth`; then loops `i` from 0 to `segmentsInit - 1` calling `AddSegmentPowerAndWeight(this, segments[i])` when `segmentsInit > 0`; sets `hasForwardPower = true` when `forwardEnginePower > 1.0f`, sets `hasBackwardPower = true` when `backwardEnginePower > 1.0f`. Field changes: `forwardEnginePower`, `backwardEnginePower`, `hasForwardPower`, `hasBackwardPower`, `totalWeigth` (all reset then accumulated). Conditions gate `segment` null, `hasEngine`, `backwardDirectionEngine`, `segmentsInit > 0`, `> 1.0f` thresholds.

## 140495860.cpp

`ASeasonProfile::Unknown_140495860()` returns without doing anything when `unknown_670` is true; otherwise computes `length = seasonConditionsImpactance * 100.0f`, sets `seasonMargin = (100.0f - length) * 0.5f`, loops `i` from 0 to 99 inclusive: sets `x = (float)i`; when `x >= seasonMargin && x <= seasonMargin + length` sets `unknown_4e0[i] = 1.0f`; else when `x > seasonMargin + length && x >= seasonMargin` sets `unknown_4e0[i] = 1.0f - InlineInverseLerp(seasonMargin + length, 100.0f, x)` where `InlineInverseLerp` handles reversed bounds via `1.0f - InverseLerp(to, from, value, false)`, returns `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`; then sets `unknown_350[i] = InlineLerp(0.0f, seasonConditionsImpactance, unknown_4e0[i])` where `InlineLerp` returns `from` when `!(amount > 0.0f)`, `to` when `amount >= 1.0f`, `from` when `from == to`, handles reversed bounds via `Lerp(to, from, 1.0f - amount)`, else `from + (to - from) * amount`; finally sets `unknown_670 = true`. Field changes: `seasonMargin`, `unknown_4e0[0..99]`, `unknown_350[0..99]`, `unknown_670`. Condition: `!unknown_670` gates the whole body.

## 140495d90.cpp

`FrictionCurve(float factor, int32 order)` returns `0.0f` when `factor <= 0.0f`; returns `1.0f` when `factor >= 1.0f`; otherwise returns `(float)(pow((double)factor, 1.0 + (double)(1 / order)) + factor * (1.0f - factor))` using `pow`. It changes no fields.

## 140495e10.cpp

`ATimeProfile::dayFloatResult()` calls `NormalizeTime()`; computes `days = iDay + iHour * (1.0 / 24.0) + iMinute * (1.0 / 24.0 / 60.0) + iSec * (1.0 / 24.0 / 60.0 / 60.0)`; returns `(float)days`. Field changes: whatever `NormalizeTime` changes; no direct field writes.

## 140495e80.cpp

`Lerp(float from, float to, float amount)` returns `from` when `amount <= 0.0f`, `to` when `amount >= 1.0f`, `from` when `from == to`, handles `from > to` via recursion `Lerp(to, from, 1.0f - amount)`, otherwise returns `from + (to - from) * amount`. It changes no fields.

## 140495ef0.cpp

`UShiroBlueprint::extrapolateTest(float unusedA, float unusedB, float value)` builds `times[] = {5.0f, 10.0f, 15.0f, 20.0f}` and `values[] = {0.0f, 40.0f, 70.0f, 30.0f}`, then returns `EvalTimeCurve(value, 0.0f, 0.0f, times, values, 4)`. It changes no fields itself; `EvalTimeCurve` may change fields. Parameters `unusedA` and `unusedB` are not read.

## 140495f60.cpp

`AWorldTimeAndConditions::getBasicAirProfile()` returns `myBaseAirProfile`. It changes no fields.

## 140495f70.cpp

`ATimeProfile::getIntTimeData(int32 part)` returns `iDay` when `part == 0`, `iHour` when `part == 1`, `iMinute` when `part == 2`, `(int32)iSec` when `part == 3`, otherwise `-1`. It changes no fields.

## 140495fb0.cpp

`AAstralProfile::heatPower()` returns `heatEmmitingPerc * emmitPower` when `isEmmitingEnergy == true`, otherwise returns `0.0f`. It changes no fields.

## 140498ef0.cpp

`ATrainControllerCode::initOnWorld()` calls `reinterpret_cast<VirtualAt40*>(this)->v40()` (a vtable dispatch at offset 0x140 through a 41-virtual shim) and returns `0.0f` when that returns false; otherwise sets `this->isInitialized = true` and returns `1.0f`. Field changes: `isInitialized` (set to true only when `v40()` is true). Condition: `v40()` result gates the write.

## 140498f30.cpp

`EvalTimeCurve(float input, float startValue, float endValue, const float* times, const float* values, int32 count)` loops `i` from 0 to `count - 1`; when `input < times[i]` it sets `next = i` and breaks; when `input == times[i]` it returns `values[i]`; when `next < 0` it returns `endValue` when `values[count - 1] == endValue`, otherwise sets `start = times[count - 1]`, `end = 24.0f`, `from = values[count - 1]`, `to = endValue`; when `next == 0` it returns `startValue` when `values[0] == startValue`, otherwise sets `start = 0.0f`, `end = times[0]`, `from = startValue`, `to = values[0]`; otherwise sets `start = times[next - 1]`, `from = values[next - 1]`, `end = times[next]`, `to = values[next]`; when `from == to` it returns `from`; otherwise it returns `BlendValues(from, to, FrictionCurve(TimeFraction(start, end, input), 3))` where `TimeFraction` returns `1.0f - InverseLerp(to, from, input, false)` when `from > to`, `0.0f` when `input <= from`, `1.0f` when `input >= to`, else `(input - from) / (to - from)`, `BlendValues` returns `from` when `amount <= 0.0f`, `to` when `amount >= 1.0f`, handles `from > to` via `Lerp(to, from, 1.0f - amount)`, else `from + (to - to) * amount`, and `FrictionCurve` returns `0.0f` when `factor <= 0.0f`, `1.0f` when `factor >= 1.0f`, else `pow(factor, 1.0 + 1/order) + factor * (1.0f - factor)`. It changes no fields.

## 1404990c0.cpp

`ACepSaveTester::noticeAction()` increments `someInt` by 1 and decrements `someFloat` by 1.0f. Field changes: `someInt`, `someFloat`. Every write happens unconditionally.

## 1404990e0.cpp

`Unknown_1404990e0(long long* result)` calls `_Query_perf_frequency()` into `freq` and `_Query_perf_counter()` into `ctr`; when `freq == 10000000` it sets `*result = ctr * 100`; else when `freq == 24000000` it sets `*result = ToNanoseconds(ctr, 24000000)`; otherwise it sets `*result = ToNanoseconds(ctr, freq)` where `ToNanoseconds(ctr, freq) = (ctr / freq) * 1000000000 + (ctr % freq) * 1000000000 / freq`; returns `result`. Field changes: `*result`. Conditions gate which formula is used based on `freq`.

## 1404991c0.cpp

`Unknown_1404991c0(int32 start, int32 end, int32 value)` handles `start > end` via recursion `1.0f - Unknown_1404991c0(end, start, value)`; returns `0.0f` when `value <= start`, `1.0f` when `value >= end`, otherwise returns `(float)(value - start) / (float)(end - start)`. It changes no fields.

## 140499230.cpp

`InverseLerp(float from, float to, float value, bool unbound)` when `!unbound` handles `from > to` via `1.0f - InverseLerp(to, from, value, false)`, returns `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`; when `unbound` handles `from > to` via `1.0f - (value - to) / (from - to)`, otherwise returns `(value - from) / (to - from)`. It changes no fields.

## 1404992c0.cpp

`Unknown_1404992c0(void*, TArray<wchar_t>* out)` sets `out->Num = 5`, `out->Max = 0`, `out->Data = nullptr`; calls `TArrayWCharResizeGrow(out, 0)`; copies `SebaText` (10 bytes, "Seba\0") into `out->Data` via `FMemoryCopy`; returns `out`. Field changes: `out->Num`, `out->Max`, `out->Data` (reallocated by `TArrayWCharResizeGrow`), then `out->Data` contents overwritten by `FMemoryCopy`. The first parameter is unused.

## 140499300.cpp

`ATimeProfile::setDayHourMinuteTime(int32 day, int32 hour, int32 minute)` sets `iDay = day`, `iHour = hour`, `iMinute = minute`, `iSec = 0`, then calls `NormalizeTime()`. Field changes: `iDay`, `iHour`, `iMinute`, `iSec`, plus whatever `NormalizeTime` changes.

## 140499330.cpp

`ATimeProfile::setTimeMultiplier(float NewMultiplier, float TransitionTime)` when `TransitionTime > 0.0f` sets `StartTime = TransitionTimeAccumulator`, `TransitionTimeStart = StartTime`, `StartTime += TransitionTime`, `TransitionTargetMultiplier = NewMultiplier`, `TransitionStartMultiplier = iTimeMultiplier`, `bTimeMultiplierTransition = true`, `TransitionTimeAccumulator = StartTime`, `TransitionTimeEnd = StartTime`; otherwise sets `iTimeMultiplier = NewMultiplier`. Field changes: `TransitionTimeAccumulator`, `TransitionTimeStart`, `TransitionTargetMultiplier`, `TransitionStartMultiplier`, `bTimeMultiplierTransition`, `TransitionTimeEnd` (transition branch) or `iTimeMultiplier` (immediate branch). Condition: `TransitionTime > 0.0f`.

## 140499990.cpp

`UShiroBlueprint::shiroFunc2(int32 value)` returns `value - 1`. It changes no fields.

## 1404999a0.cpp

`UShiroBlueprint::shiroFunc(int32 value)` returns `value + 1`. It changes no fields.

## 1404999b0.cpp

`UShiroBlueprint::testReferences(float& a, float& b, float& c, float& d)` sets `a = 1.0f`, `b = 1.0f`, `c = 1.0f`, `d = 1.0f`. Every write happens unconditionally.

## 1404999d0.cpp

`ATimeProfile::NormalizeTime()` subtracts 60.0f from `iSec` and increments `iMinute` while `iSec >= 60.0f`; adds 60.0f to `iSec` and decrements `iMinute` while `iSec < 0.0f`; subtracts 60 from `iMinute` and increments `iHour` while `iMinute >= 60`; adds 60 to `iMinute` and decrements `iHour` while `iMinute < 0`; subtracts 24 from `iHour` and increments `iDay` while `iHour >= 24`; adds 24 to `iHour` and decrements `iDay` while `iHour < 0`; sets `iDay = 0` when `iDay < 0`. Field changes: `iSec`, `iMinute`, `iHour`, `iDay` (all normalized, possibly multiple times via loops). Every write happens unconditionally once called; the loops carry their own conditions.

## 140499ad0.cpp

`AWeatherProfile::yearPassed()` computes `curDay = currentTimeInstance->dayFloatResult()`, `yearLen = (float)yearDaysLen`, subtracts `yearLen` from `curDay` while `curDay > yearLen`, and returns `InverseLerpClamped(0.0f, yearLen, curDay)` where `InverseLerpClamped(from, to, value)` returns `1.0f - InverseLerp(to, from, value, false)` when `!(to >= from)`, `0.0f` when `!(value > from)`, `1.0f` when `value >= to`, else `(value - from) / (to - from)`. It changes no fields itself; `dayFloatResult` may change fields. Assumes `currentTimeInstance` non-null.

## 140499b60.cpp

`SetBit_autoCleanup(void* object)` casts `object` to `UAddictionComp*` and sets `autoCleanup = true`. Every write happens unconditionally.

## 140499b70.cpp

`Unknown_140499b70()` calls `Unknown_14049b490()` and returns nothing. It changes no fields itself; `Unknown_14049b490` may change fields.
