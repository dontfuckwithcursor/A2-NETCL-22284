// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14555f5b0): owned function CHANGED since CL 22284 (0x145498710); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145498929); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14549937f); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455615c0): cited-game function CHANGED since CL 22284 (0x14549d240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145562910): cited-game function CHANGED since CL 22284 (0x14549de00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557c840): cited-game function CHANGED since CL 22284 (0x1454c04a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454cde70); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: all 24 UFUNCTIONs and the ctor 0x14555f5b0 (tuning pointers into the A2 config block).
// NOTE: Findings: 0x14556ca00 = GetCurrentEnergy body (11 callers); 0x1438560f0 = FRuntimeFloatCurve::GetRichCurveConst;
// NOTE: 0x143852a00 = FRichCurve::Eval.
#include "UBasicBoostComponent.h"
#include "Components/SceneComponent.h"
#include "Misc/ScopeLock.h"
#include "A2ConfigSchema.h"
// #include "UA2Config.h"  // CL 31419: UA2Config removed; TODO(ida31419): reconstruct the users from the 31419 binary
#include "UA2OutOfBoundsComponent.h"
#include "GameFramework/Actor.h"

// ctor 0x14555f5b0. The tuning pointers point straight into the A2 config block (0x1452ffb20 + key offset + 1), like the pawn's Cfg* pointers.
UBasicBoostComponent::UBasicBoostComponent()
{
	PrimaryComponentTick.bCanEverTick = true;          // +0x42 |= 6
	PrimaryComponentTick.bStartWithTickEnabled = true;
	Energy = 0.f;               // +0xA8
	ImpulseCancelTimer = -1.f;  // +0xAC
	ImpulseCharge = 0.f;        // +0xB0
	ImpulseCooldown = -1.f;     // +0xB4
	RechargeDelayTimer = -1.f;  // +0xB8
	bChargingImpulse = false;   // +0xBC
	ImpulseChargeFull = 1.0f;   // +0xC0
	ImpulseChargeMax = 1.5f;    // +0xC4
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): bBoostEconomyEnabled = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::enableBoostEconomy); // +0xC8
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ThrusterCostRatePtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostForceCostRate);     // +0xD0
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ImpulseCooldownPtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostImpulseCooldown);    // +0xD8
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ImpulseCostPtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostImpulseCost);            // +0xE0
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ForceScalarPtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostPowerFactor);            // +0xE8
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RechargeRatePtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostRechargeRate);          // +0xF0
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RechargeDelayPtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::boostRechargeDelay);        // +0xF8
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): SlidingGainRatePtr = A2ConfigValuePtr<const float>(UA2Config::GetConfigValues(this), A2ConfigKeys::slidingRechargeBoostRate); // +0x100
	ImpulseCancelDelay = 1.0f;          // +0x108
	ImpulseChargeMaxBonus = 0.5f;       // +0x10C
	ImpulseChargeMin = 0.5f;            // +0x110
	ImpulseChargeMinPowerFactor = 0.5f; // +0x114
	ImpulseChargeRate = 1.0f;           // +0x118
	// 0x145498929[22284]..0x14549937f[22284]: default per-zone economies (Station, Space, Arena); BP defaults override them.
	FBoostEconomyConfig StationConfig;
	StationConfig.bEnabled = true;
	StationConfig.RechargeRate = 0.1f;
	StationConfig.RechargeLimit = 0.05f;
	StationConfig.bAllowThrustWhenEmpty = true;
	ZoneBoostEconomyConfigs.Add(EA2PlayerZoneType::Station, StationConfig);
	FBoostEconomyConfig SpaceConfig;
	SpaceConfig.bEnabled = true;
	SpaceConfig.RechargeRate = 1.0f;
	SpaceConfig.RechargeLimit = 1.0f;
	SpaceConfig.RechargeDelay = 0.f;
	SpaceConfig.bAllowThrustWhenEmpty = true;
	ZoneBoostEconomyConfigs.Add(EA2PlayerZoneType::Space, SpaceConfig);
	FBoostEconomyConfig ArenaConfig;
	ArenaConfig.bEnabled = false;
	ArenaConfig.RechargeRate = 0.f;
	ArenaConfig.RechargeLimit = 1.0f;
	ArenaConfig.RechargeDelay = 0.f;
	ZoneBoostEconomyConfigs.Add(EA2PlayerZoneType::Arena, ArenaConfig);
}

// 0x145361ac0: defaults are member initializers; the energy curve gets keys (0, 0.5), (0.9, 1), (1, 1).
FBoostEconomyConfig::FBoostEconomyConfig()
{
	FRichCurve* Curve = EnergyForceCurve.GetRichCurve();
	Curve->AddKey(0.f, 0.5f);
	Curve->AddKey(0.9f, 1.0f);
	Curve->AddKey(1.0f, 1.0f);
}

bool UBasicBoostComponent::IsZoneEconomyActive() const
{
	return bUseZoneBoostEconomy && ActiveZoneBoostEconomyConfig.IsSet() && ActiveZoneBoostEconomyConfig->bEnabled
		&& (bBoostEconomyEnabled || bForceZoneBoostEconomy);
}

// native thunk 0x145363730
// impl 0x1455615c0
void UBasicBoostComponent::AddEnergy(const float Amount, const bool bOvercharge)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		float NewEnergy = Amount + Energy;
		if (!bOvercharge && NewEnergy > 1.0f)
		{
			NewEnergy = 1.0f;
		}
		Energy = NewEnergy;
	}
	else
	{
		const float NewCharge = Amount + ImpulseCharge;
		ImpulseCharge = (bOvercharge || NewCharge <= 1.0f) ? NewCharge : 1.0f;
	}
}

// native thunk 0x145363810
// impl 0x145562910
void UBasicBoostComponent::AddThrusterDisablingComponent(USceneComponent* Component)
{
	FScopeLock Lock(&ThrusterDisablingComponentsLock);
	ThrusterDisablingComponents.Add(Component);
}

// native thunk 0x1453638a0
// impl 0x145562ec0
bool UBasicBoostComponent::ApplyChargedImpulse(FVector& Result, const FVector& Direction, const float Factor)
{
	if (!bChargingImpulse)
	{
		return false;
	}
	bool bApplied = false;
	const float Charge = ImpulseCharge;
	if (Charge >= ImpulseChargeMin)
	{
		bApplied = true;
		float Power;
		if (Charge < ImpulseChargeFull)
		{
			Power = (Charge / ImpulseChargeFull) * (1.0f - ImpulseChargeMinPowerFactor) + ImpulseChargeMinPowerFactor;
		}
		else
		{
			Power = 1.0f;
			if (Charge >= ImpulseChargeMax)
			{
				Power = ImpulseChargeMaxBonus + 1.0f;
			}
		}
		Result += Direction * (double)Factor * (double)(*ForceScalarPtr * Power);
	}
	ImpulseCharge = 0.f;
	ImpulseCancelTimer = -1.f;
	bChargingImpulse = false;
	return bApplied;
}

// native thunk 0x1453639e0
// impl 0x145562ff0
bool UBasicBoostComponent::ApplyForce(FVector& Result, const FVector& Direction, const float Factor, const float DeltaTime)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		RechargeDelayTimer = *RechargeDelayPtr;
		const bool bZoneActive = IsZoneEconomyActive();
		const float Cost = DeltaTime * (bZoneActive ? ActiveZoneBoostEconomyConfig->ThrusterCostRate : *ThrusterCostRatePtr);
		const bool bAllowThrustWhenEmpty = bZoneActive && ActiveZoneBoostEconomyConfig->bAllowThrustWhenEmpty;
		if (Energy < Cost && !bAllowThrustWhenEmpty)
		{
			Energy = 0.f;
			return false;
		}
		Energy = FMath::Max(Energy - Cost, 0.f);
	}
	const float ForceScale = GetEnergyToForceScalar() * *ForceScalarPtr * DeltaTime;
	Result += (Direction * (double)Factor) * (double)ForceScale;
	return true;
}

// native thunk 0x145363b80
// impl 0x1455631e0
bool UBasicBoostComponent::ApplyImpulse(FVector& Result, const FVector& Direction, float Factor)
{
	if (ImpulseCooldown > 0.f)
	{
		return false;
	}
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		const float Cost = IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ImpulseCost : *ImpulseCostPtr;
		if (Energy < Cost)
		{
			return false;
		}
		Energy -= Cost;
		RechargeDelayTimer = *RechargeDelayPtr;
	}
	Result += Direction * (double)Factor * (double)*ForceScalarPtr;
	ImpulseCooldown = *ImpulseCooldownPtr;
	return true;
}

// native thunk 0x145363ea0
// impl 0x145565320
bool UBasicBoostComponent::CanThrust() const
{
	if (GetCurrentEnergy() > 0.f)
	{
		return true;
	}
	if (IsZoneEconomyActive())
	{
		return ActiveZoneBoostEconomyConfig->bAllowThrustWhenEmpty;
	}
	return false;
}

// native thunk 0x145363ed0
// impl 0x145565390
bool UBasicBoostComponent::ChargeImpulse(const float DeltaTime)
{
	if (!bChargingImpulse)
	{
		return false;
	}
	float Charge = ImpulseCharge;
	const float ChargeMax = ImpulseChargeMax;
	if (Charge < ChargeMax)
	{
		Charge += DeltaTime * ImpulseChargeRate;
		ImpulseCharge = Charge;
		if (Charge >= ChargeMax)
		{
			Charge = ChargeMax;
			ImpulseCancelTimer = ImpulseCancelDelay;
			ImpulseCharge = ChargeMax;
		}
	}
	if (Charge < 0.f)
	{
		ImpulseCharge = 0.f;
	}
	return true;
}

// native thunk 0x1453643a0
// impl 0x14556ca00
float UBasicBoostComponent::GetCurrentEnergy() const
{
	return (bBoostEconomyEnabled || bForceZoneBoostEconomy) ? Energy : ImpulseCharge;
}

// native thunk 0x1453643d0
// impl 0x14556cbb0
float UBasicBoostComponent::GetEnergyToForceScalar() const
{
	if (IsZoneEconomyActive())
	{
		return ActiveZoneBoostEconomyConfig->EnergyForceCurve.GetRichCurveConst()->Eval(Energy, 0.f);
	}
	return 1.0f;
}

// native thunk 0x145364400
// impl 0x14556dcf0
float UBasicBoostComponent::GetImpulseCost() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ImpulseCost : *ImpulseCostPtr;
}

// native thunk 0x145364530
// impl 0x145570640
float UBasicBoostComponent::GetRechargeDelay() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeDelay : *RechargeDelayPtr;
}

// native thunk 0x145364560
// impl 0x145570690
float UBasicBoostComponent::GetRechargeLimit() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeLimit : 1.0f;
}

// native thunk 0x145364590
// impl 0x1455706d0
float UBasicBoostComponent::GetRechargeRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->RechargeRate : *RechargeRatePtr;
}

// native thunk 0x1453645c0
// impl 0x145570720
float UBasicBoostComponent::GetSlidingGainRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->SlidingGainRate : *SlidingGainRatePtr;
}

// native thunk 0x1453645f0
// impl 0x1455707a0
float UBasicBoostComponent::GetThrusterCostRate() const
{
	return IsZoneEconomyActive() ? ActiveZoneBoostEconomyConfig->ThrusterCostRate : *ThrusterCostRatePtr;
}

// native thunk 0x145364620
// impl 0x145570bc0
void UBasicBoostComponent::HandleBoostZoneChanged(const EA2PlayerZoneType NewZone)
{
	if (!bUseZoneBoostEconomy)
	{
		return;
	}
	if (const FBoostEconomyConfig* ZoneConfig = ZoneBoostEconomyConfigs.Find(NewZone))
	{
		if (!ActiveZoneBoostEconomyConfig.IsSet() || &ActiveZoneBoostEconomyConfig.GetValue() != ZoneConfig)
		{
			ActiveZoneBoostEconomyConfig.Reset();
			ActiveZoneBoostEconomyConfig.Emplace(*ZoneConfig);
		}
	}
	else
	{
		ActiveZoneBoostEconomyConfig.Reset();
	}
}

// native thunk 0x1453646a0
bool UBasicBoostComponent::IsBoostEconomyEnabled() const
{
	return bBoostEconomyEnabled || bForceZoneBoostEconomy;
}

// native thunk 0x1453648c0
// impl 0x14557c840
void UBasicBoostComponent::RemoveThrusterDisablingComponent(const USceneComponent* Component)
{
	FScopeLock Lock(&ThrusterDisablingComponentsLock);
	ThrusterDisablingComponents.Remove(const_cast<USceneComponent*>(Component));
}

// native thunk 0x1453649e0
void UBasicBoostComponent::SetBoostEconomyEnabled(const bool bEnable)
{
	bBoostEconomyEnabled = bEnable;
}

// native thunk 0x1453650d0
// impl 0x145581120
void UBasicBoostComponent::SetEnergy(const float Amount, const bool bOvercharge)
{
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		Energy = (!bOvercharge && Amount > 1.0f) ? 1.0f : Amount;
	}
	else
	{
		ImpulseCharge = (bOvercharge || Amount <= 1.0f) ? Amount : 1.0f;
	}
}

// native thunk 0x1453656f0
// impl 0x145585830
void UBasicBoostComponent::SetUseZoneBasedEconomy(bool bEnabled)
{
	bUseZoneBoostEconomy = bEnabled;
}

// native thunk 0x143cf0cd0
void UBasicBoostComponent::StartChargingImpulse()
{
	bChargingImpulse = true;
}

// slot 121, 0x1454cde70[22284]: energy recharge (after the recharge delay, up to the zone limit), impulse cancel and cooldown timers
void UBasicBoostComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (bBoostEconomyEnabled || bForceZoneBoostEconomy)
	{
		if (RechargeDelayTimer > 0.f)
		{
			RechargeDelayTimer -= DeltaTime;
		}
		else
		{
			const float Limit = GetRechargeLimit();
			if (Energy < Limit)
			{
				Energy = FMath::Min(Energy + DeltaTime * GetRechargeRate(), Limit);
			}
		}
	}
	if (ImpulseCancelTimer > 0.f)
	{
		ImpulseCancelTimer -= DeltaTime;
		if (ImpulseCancelTimer <= 0.f)
		{
			ImpulseCharge = 0.f;
			bChargingImpulse = false;
		}
	}
	if (ImpulseCooldown > 0.f)
	{
		ImpulseCooldown -= DeltaTime;
	}
}

// slot 118, 0x145564b30: the owner's UA2OutOfBoundsComponent zone changes (+0x100) are bound to HandleBoostZoneChanged, then the base
// BeginPlay (0x1436f9ba0) runs last.
void UBasicBoostComponent::BeginPlay()
{
	if (UA2OutOfBoundsComponent* OutOfBounds = GetOwner()->FindComponentByClass<UA2OutOfBoundsComponent>()) // vtable +0x6F0, no owner check
	{
		OutOfBounds->OnActiveZoneTypeChanged.AddDynamic(this, &UBasicBoostComponent::HandleBoostZoneChanged);
	}
	Super::BeginPlay();
}


