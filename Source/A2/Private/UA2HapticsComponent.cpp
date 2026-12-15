#include "UA2HapticsComponent.h"
#include "UMetaXRHapticsPlayerComponent.h"

// ctor 0x14555e760
UA2HapticsComponent::UA2HapticsComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= 0xFD
	LeftHaptics = CreateDefaultSubobject<UMetaXRHapticsPlayerComponent>(TEXT("LeftHaptics"));   // +0xA8
	LeftHaptics->SetController(EMetaXRHapticController::Left);   // 0x144ae7780
	RightHaptics = CreateDefaultSubobject<UMetaXRHapticsPlayerComponent>(TEXT("RightHaptics")); // +0xB0
	RightHaptics->SetController(EMetaXRHapticController::Right);
}

// native thunk 0x14531e400
void UA2HapticsComponent::Play(EPlayerHand Hand, UMetaXRHapticClip* HapticClip)
{

	// impl 0x145579390 (inlined into the exec thunk 0x14531e400 as a call): left hand (0) -> LeftHaptics (+0xA8), otherwise RightHaptics (+0xB0)
	UMetaXRHapticsPlayerComponent* Player = Hand == PlayerLeftHand ? LeftHaptics : RightHaptics;
	Player->SetHapticClip(HapticClip); // 0x144ae77f0
	Player->SetAmplitude(1.0f);        // 0x144ae7730
	Player->SetFrequencyShift(0.0f);   // 0x144ae7790
	Player->SetLooping(false);         // 0x144ae7840
	Player->Play();                    // tail jmp 0x144ae7520
}


// 0x145579440
void UA2HapticsComponent::PlayWithInputs(EPlayerHand Hand, UMetaXRHapticClip* HapticClip, float Amplitude, float FrequencyShift, bool bLooping, int32 Priority)
{
	if (Hand != PlayerLeftHand)
	{
		RightHaptics->SetHapticClip(HapticClip); // 0x144ae77f0
		RightHaptics->PlayWithInputs(EMetaXRHapticController::Right, Priority, Amplitude, FrequencyShift, bLooping); // tail jmp 0x144ae7550
		return;
	}
	LeftHaptics->SetHapticClip(HapticClip);
	LeftHaptics->PlayWithInputs(EMetaXRHapticController::Left, Priority, Amplitude, FrequencyShift, bLooping);
}

// 0x14557fa10
void UA2HapticsComponent::SetAmplitude(EPlayerHand Hand, float Amplitude)
{
	(Hand != PlayerLeftHand ? RightHaptics : LeftHaptics)->SetAmplitude(Amplitude); // 0x144ae7730
}

// 0x1455818e0
void UA2HapticsComponent::SetFrequencyShift(EPlayerHand Hand, float FrequencyShift)
{
	(Hand != PlayerLeftHand ? RightHaptics : LeftHaptics)->SetFrequencyShift(FrequencyShift); // 0x144ae7790
}

// 0x14556c780
float UA2HapticsComponent::GetClipDuration(EPlayerHand Hand) const
{
	return (Hand != PlayerLeftHand ? RightHaptics : LeftHaptics)->GetClipDuration(); // 0x144ae6b70
}

// 0x14558f980 (player Stop inlined)
void UA2HapticsComponent::Stop(EPlayerHand Hand)
{
	(Hand != PlayerLeftHand ? RightHaptics : LeftHaptics)->Stop();
}
