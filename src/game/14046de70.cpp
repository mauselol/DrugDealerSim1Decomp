// address: 0x14046de70
// name: UShiroBlueprint::CheckPrice
// uses: Lerp = 0x140495e80
#include "types/UShiroBlueprint.h"

float Lerp(float from, float to, float amount);

static inline float CheckPriceInverseLerp(float value)
{
    if (!(value > 0.0f))
        return 0.0f;
    if (value >= 100.0f)
        return 1.0f;
    return value * 0.01f;
}

void UShiroBlueprint::CheckPrice(float offeredPrice, float basePrice, float factor, bool useBonus, bool& outAccepted,
                                 bool& outFullAccept, float markup, float factorScale, float bonus)
{
    float bonusAmount = 0.0f;
    if (useBonus == true)
        bonusAmount = basePrice * bonus;

    float targetPrice = basePrice * (markup + 1.0f) + bonusAmount;
    float maxDelta = targetPrice * factorScale;
    float absFactor = factor;
    if (!(factor >= 0.0f))
        absFactor = -factor;
    float delta = Lerp(0.0f, maxDelta, CheckPriceInverseLerp(absFactor));

    if (!(factor >= 0.0f))
        targetPrice -= delta;
    else
        targetPrice += delta;

    if (offeredPrice >= targetPrice)
    {
        outAccepted = true;
        outFullAccept = true;
    }
    else
    {
        outFullAccept = false;
        targetPrice *= 0.9f;
        outAccepted = offeredPrice >= targetPrice;
    }
}
