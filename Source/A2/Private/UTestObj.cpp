// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 9 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: all 7 test UFUNCTIONs (Luau binding tests). Each one only logs "worked" (LogTemp, Log); the bodies were in
// NOTE: Game/TestObj.h. Test7 returns an uninitialized FVector in shipping.
#include "UTestObj.h"

// native thunk 0x1453b05f0
void UTestObj::Test(const FString& Name, const FString& Name2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453affb0
void UTestObj::Test2(bool Num, const FString& Name)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453b00f0
void UTestObj::Test3(float Num, const FVector& Vector, const TArray<FString>& List)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453b0290
void UTestObj::Test4(bool Bool, bool Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453b0360
void UTestObj::Test5(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453b0430
void UTestObj::Test6(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
}

// native thunk 0x1453b0500
FVector UTestObj::Test7(bool Bool, int32 Bool2)
{
	UE_LOG(LogTemp, Log, TEXT("worked"));
	return FVector();
}
