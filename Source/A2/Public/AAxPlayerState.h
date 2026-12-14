// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/PlayerState.h"
#include "AAxPlayerState.generated.h"


// shipping size 0x3F8
UCLASS(Blueprintable, BlueprintType, Config=Engine, NotPlaceable)
class A2_API AAxPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=NotifyReplicatedTeamIndex)
	int32 TeamIndex = -1; // 0x0380 (ctor 0x14555cae0 stores qword -1 over TeamIndex/TeamSlotIndex)
	UPROPERTY(ReplicatedUsing=NotifyReplicatedTeamSlotIndex)
	int32 TeamSlotIndex = -1; // 0x0384
	UPROPERTY(ReplicatedUsing=NotifyReplicatedPresenceString)
	FString PresenceString; // 0x03A8
	UPROPERTY(ReplicatedUsing=NotifyReplicatedDistrict)
	uint8 District = 0; // 0x03B8
	UPROPERTY()
	bool bAnonymousModeEnabled = false; // 0x03D0
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_NameDecoration, Category="A2")
	TArray<FString> NameDecoration; // 0x03D8
	UPROPERTY()
	FString PlatformPlayerName; // 0x03E8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void Reset() override;                                  // slot 214, 0x1454c0d80[22284]
	virtual void OnRep_PlayerName() override;                       // slot 228, 0x14520e310
	virtual void OverrideWith(APlayerState* PlayerState) override;  // slot 248, 0x1454badb0[22284]
	virtual void CopyProperties(APlayerState* PlayerState) override; // slot 249, 0x1454a5130[22284]

	// Native (non-reflected) notification fired by all three NotifyReplicated* handlers.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnAxPlayerStateUpdated, AAxPlayerState*);
	/** global listener list (shipping: static object at 0x1496fa750) */
	static FOnAxPlayerStateUpdated OnAnyPlayerStateUpdated;
	/** shipping +0x350: native multicast delegate broadcast with GetPlayerName() by OnRep_PlayerName (slot 228, 0x14520e310). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnAxPlayerNameChanged, const FString&);
	FOnAxPlayerNameChanged OnPlayerNameChanged;
	/** CL 31419 shipping +0x370: broadcast with GetDecoratedPlayerName() whenever the name or its decorations change. Name INFERRED. */
	FOnAxPlayerNameChanged OnDecoratedPlayerNameChanged;
	/** per-instance listener list (shipping +0x368) */
	FOnAxPlayerStateUpdated OnPlayerStateUpdated;

	UFUNCTION()
	void DoSetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType); // thunk 0x14532e8c0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetDecoratedPlayerName() const; // thunk 0x14532e9a0
	UFUNCTION(BlueprintPure, Category="A2")
	uint8 GetDistrict() const; // thunk 0x14532ea20
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetPlayerNameDecoration(EA2NameTagDecoration DecorationType) const; // thunk 0x14532eb50
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetPresenceString() const; // thunk 0x14532ec30
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetTeamIndex() const; // thunk 0x14532ec70
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetTeamSlotIndex() const; // thunk 0x14532eca0
	UFUNCTION()
	void NotifyReplicatedDistrict(); // thunk 0x14532ef70
	UFUNCTION()
	void NotifyReplicatedPresenceString(); // thunk 0x14532ef70
	UFUNCTION()
	void NotifyReplicatedTeamIndex(); // thunk 0x14532ef70
	UFUNCTION()
	void NotifyReplicatedTeamSlotIndex(); // thunk 0x14532ef70
	UFUNCTION()
	void OnRep_NameDecoration(); // thunk 0x14532f370
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SetAnonymousMode(const bool bSetAnonymousModeEnabled, const int32 RandomSeed); // thunk 0x14532f6b0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SetDistrict(const uint8 NewDistrict); // thunk 0x14532f780
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_SetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType); // thunk 0x14532f880
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SetPresenceString(const FString& NewPresenceString); // thunk 0x14532f990
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlatformPlayerName(const FString& NewPlatformPlayerName); // thunk 0x14532fe10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType); // thunk 0x14532feb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamIndex(int32 NewTeamIndex); // thunk 0x145330020
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamSlotIndex(int32 NewTeamSlotIndex); // thunk 0x1453300b0
};
