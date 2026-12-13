// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452dbff0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Complete: ctor (0x1452dbff0[22284], forwards the initializer; default socket/bone names and tuning values) and
// NOTE:   GetPrimaryAssetId (slot 58, 0x1453c7540). PostLoad (slot 20) is the shared Super thunk.
#include "UA2AnimationSubsystemDataAsset.h"

// shipping 0x1452dbff0[22284]
UA2AnimationSubsystemDataAsset::UA2AnimationSubsystemDataAsset(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	HeadSocket = FName(TEXT("HeadSocket"));
	LeftHandSocket = FName(TEXT("HandLIKSocket"));
	RightHandSocket = FName(TEXT("HandRIKSocket"));
	LeftElbowBone = FName(TEXT("ForearmUpperL"));
	RightElbowBone = FName(TEXT("ForearmUpperR"));
	LeftShoulderBone = FName(TEXT("ArmL"));
	RightShoulderBone = FName(TEXT("ArmR"));
	LeftHandThumbRootBone = FName(TEXT("ThumbLA"));
	LeftHandTriggerFingerRootBone = FName(TEXT("IndexLA"));
	RightHandThumbRootBone = FName(TEXT("ThumbRA"));
	RightHandTriggerFingerRootBone = FName(TEXT("IndexRA"));
	MinAdditionalArmLengthPercent = 10.0f;
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): MaxArmGrowthPercent = 15.0f;
	bAllowForearmExtension = true;
	bEnablePogo = true;
	PogoSocket = NAME_None;
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): MaxPogoCompression = 10.0f;
	PogoCompressionRate = 100.0f;
	PogoExtensionRate = 5.0f;
}

// slot 58, shipping 0x1453c7540
FPrimaryAssetId UA2AnimationSubsystemDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FName(TEXT("A2AnimationSubsystem")), GetFName());
}


