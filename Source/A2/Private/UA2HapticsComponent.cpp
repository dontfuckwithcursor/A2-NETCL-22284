#include "UA2HapticsComponent.h"
#include "UMetaXRHapticsPlayerComponent.h"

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

