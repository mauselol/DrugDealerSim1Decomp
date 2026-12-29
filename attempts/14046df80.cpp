// address: 0x14046df80
// name: ATS_Manager::Unknown_14046df80
// attempt: 188 of 2099 bytes right, 187 of 454 instructions match
// uses: TArrayIntResizeTo = 0x14027eef0
// uses: ATS_Manager::ConnectionRaided = 0x140470be0
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: ATS_Manager::RecalcProgressReportsForConn = 0x140487c70
// uses: TArrayRaidLogResizeGrow = 0x14048ba90
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
// uses: ATS_Manager::sub_1404ac2e0 = 0x1404ac2e0
// uses: ATS_Manager::sub_1404ac360 = 0x1404ac360
// uses: ATS_Manager::OnAfterRaidRelease = 0x1404ac980
// uses: ATS_Manager::sub_1404acd70 = 0x1404acd70
// uses: ATS_Manager::sub_1404acdc0 = 0x1404acdc0
// uses: fmod = 0x141e3e43a
#include "types/ATS_Manager.h"

extern "C" double fmod(double x, double y);
extern "C" double floor(double x);
void TArrayIntResizeTo(void* arr, int32 newMax);
void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum);
float Lerp(float from, float to, float amount);
float InverseLerp(float from, float to, float value, bool unbound);

static inline float InlineInverseLerp(float from, float to, float value)
{
    if (from > to)
        return 1.0f - InverseLerp(to, from, value, false);
    if (!(value > from))
        return 0.0f;
    if (value >= to)
        return 1.0f;
    return (value - from) / (to - from);
}

static inline void EmptyIntArray(TArray<int32>* arr)
{
    arr->Num = 0;
    if (arr->Max != 0)
        TArrayIntResizeTo(arr, 0);
}

static inline void AddRaidLog(TArray<FTS_RaidLog>* arr, const FTS_RaidLog& entry)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        TArrayRaidLogResizeGrow(arr, index);
    arr->Data[index] = entry;
}

void ATS_Manager::Unknown_14046df80(double elapsedDays, double startDay)
{
    float workHours = (float)(elapsedDays * 24.0);
    if (RespectWorkingHours == true)
    {
        double curMod = fmod(lastRecalcDay, 1.0);
        int32 endDay = (int32)floor(lastRecalcDay - curMod);
        int32 firstDay = (int32)floor(startDay);
        double worked = 0.0;
        double rem = elapsedDays;
        double pos = curMod;
        for (int32 d = firstDay; d <= endDay; ++d)
        {
            if (rem > 0.0)
            {
                if (pos < workStartDayFraction)
                {
                    if (pos + rem < workStartDayFraction)
                    {
                        rem = 0.0;
                    }
                    else
                    {
                        rem -= workStartDayFraction - pos;
                        pos = workStartDayFraction;
                    }
                }
                if (rem > 0.0 && pos >= workStartDayFraction && pos < workEndDayFraction)
                {
                    if (pos + rem < workEndDayFraction)
                    {
                        worked += rem;
                        rem = 0.0;
                    }
                    else
                    {
                        double seg = workEndDayFraction - pos;
                        pos = workEndDayFraction;
                        rem -= seg;
                        worked += seg;
                    }
                }
                if (rem > 0.0 && pos >= workEndDayFraction && pos + rem >= 24.0)
                {
                    rem += workEndDayFraction - 24.0;
                }
            }
            pos = 0.0;
        }
        workHours = (float)(worked * 24.0);
    }

    if (EntConnections.Num >= 1)
    {
        float now = GetCurrentGameTime();
        for (FTS_ConnectionData& conn : EntConnections)
        {
            float remH = workHours;
            if (!conn.Done && conn.MoneyForDig > 0.0f && !conn.RaidedEntranceA && !conn.RaidedEntranceB && !HasCooldownLock)
            {
                bool active = true;
                float walkTime = 0.005f / conn.CurrentWorkersWalkSpeed * conn.DugDistance + conn.CurrentWorkDigTime;
                float digSpeed = conn.CurrentWorkDigTime * conn.CurrentDigSpeedPerHour * DebugDigSpeedFactor;
                float totalCost = digSpeed * conn.CurrentMeterCost;
                double invWalk = 1.0 / (double)walkTime;
                double digRatio = (double)conn.CurrentWorkDigTime * invWalk;
                if (workHours > 0.0f)
                {
                    do
                    {
                        float stepH = remH >= walkTime ? walkTime : remH;
                        float stepCost;
                        if (remH >= walkTime)
                        {
                            stepCost = conn.CurrentHourCost * walkTime + totalCost;
                        }
                        else
                        {
                            stepCost = (float)((double)remH * invWalk * digRatio * (double)totalCost) + conn.CurrentHourCost * remH;
                        }
                        // NOTE: the game checks stepCost <= MoneyForDig here instead of stepCost > MoneyForDig.
                        if (stepCost <= conn.MoneyForDig)
                        {
                            active = false;
                            stepH = Lerp(0.0f, stepH, InlineInverseLerp(0.0f, stepCost, conn.MoneyForDig));
                            stepCost = (float)((double)stepH * invWalk * digRatio * (double)totalCost) + conn.CurrentHourCost * stepH;
                        }
                        float spend = conn.MoneyForDig >= stepCost ? stepCost : conn.MoneyForDig;
                        conn.MoneySpend += spend;
                        conn.MoneyForDig -= stepCost;
                        conn.DugDistance = (float)((double)digSpeed * ((double)stepH * invWalk) * 100.0 + (double)conn.DugDistance);
                        remH -= stepH;
                        if (conn.MoneyForDig <= 0.0f)
                        {
                            conn.MoneyForDig = 0.0f;
                            sub_1404ac360(conn.ConnectionIndex);
                        }
                        if (conn.DugDistance >= conn.TotalDistance)
                        {
                            conn.DugDistance = conn.TotalDistance;
                            conn.Done = true;
                            sub_1404ac2e0(conn.ConnectionIndex);
                        }
                        else
                        {
                            float prog = conn.DugDistance / conn.TotalDistance;
                            if (prog >= conn.NextProgressReport)
                            {
                                sub_1404acdc0(conn.ConnectionIndex, prog);
                                conn.LastReportedProgress = prog;
                                RecalcProgressReportsForConn(conn.ConnectionIndex);
                            }
                        }
                    } while (active && !conn.BeeingRaided && remH > 0.0f);
                }
            }
            if (conn.BeeingRaided == true)
            {
                if (now >= conn.EndRaidTime)
                {
                    conn.OldConnectionIndex = conn.ConnectionIndex;
                    if (conn.Done == true && conn.RaidChainIndex > 0)
                        ConnectionRaided(conn.ConnectionIndex, conn.RaidTime, conn.EndRaidTime, conn.RaidChainIndex);
                }
                else
                {
                    float perc;
                    if (conn.DoubleRaidTime > 0.0f)
                    {
                        float t = InlineInverseLerp(conn.DoubleRaidTime, conn.EndRaidTime, now);
                        perc = t * (1.0f - conn.DoubleRaidProgress) + conn.DoubleRaidProgress;
                    }
                    else
                    {
                        perc = InlineInverseLerp(conn.RaidTime, conn.EndRaidTime, now);
                    }
                    conn.RaidedPerc = perc;
                    conn.RaidedDistance = perc * conn.DugDistance;
                    if (perc >= conn.NextRaidProgressReport)
                    {
                        sub_1404acd70(conn.ConnectionIndex);
                        conn.LastReportedRaidProgress = conn.RaidedPerc;
                        RecalcProgressReportsForConn(conn.ConnectionIndex);
                    }
                }
            }
        }
    }

    if (HasCooldownLock == true)
    {
        float t = GetCurrentGameTime();
        if (AfterRaidCoolDownHours * (1.0f / 24.0f) + LastEndRaidTime < t)
        {
        LastRaidEntrancesLoss = RaidedEntrances.Num;
        HasCooldownLock = false;
        RaidReported = false;
        TunnelsBeeingRaided = false;
        LastEndRaidTime = 0.0f;
        EmptyIntArray(&RaidedEntrances);
        if (EntConnections.Num >= 1)
        {
            for (FTS_ConnectionData& conn : EntConnections)
            {
                if (conn.BeeingRaided == true)
                {
                    conn.RaidedCount++;
                    conn.RaidedDistance = 0.0f;
                    conn.RaidedPerc = 0.0f;
                    conn.RaidTime = 0.0f;
                    conn.DoubleRaidTime = 0.0f;
                    conn.DoubleRaidProgress = 0.0f;
                    conn.EndRaidTime = 0.0f;
                    conn.RaidChainIndex = 0;
                }
            }
        }
        FTS_RaidLog entry;
        entry.Timestamp = GetCurrentGameTime();
        entry.TypeIndex = 10;
        entry.IndexA = LastRaidConnectionLoss;
        entry.IndexB = LastRaidEntrancesLoss;
        entry.adtValue = (float)LastRaidUpgradeLoss;
            AddRaidLog(&RaidLog, entry);
            OnAfterRaidRelease(LastRaidConnectionLoss, LastRaidEntrancesLoss, LastRaidUpgradeLoss);
        }
    }
}
