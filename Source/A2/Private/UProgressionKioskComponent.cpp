// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454478a0): cited-game function CHANGED since CL 22284 (0x1446f05e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472a150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452e7950); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145333f50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e6550): owned function CHANGED since CL 22284 (0x145455d20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454718d0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: (mc helper #31) done: ctor 0x1454e6550, slot 197 (LuauSlot197_OnServerDataChanged) 0x1454718d0[22284]; layout asserted. Nothing left.
// NOTE: Slots verified against the ULuauBehavior vtable: only 0 (implicit dtor 0x145333f50[22284]) and 196 differ (209 slots each, no new
// NOTE:   virtuals). No UFUNCTIONs.
// NOTE: The ctor exposes TargetQuests / Header / PreviousHeader / RewardHeader as the Luau net vars "TargetQuests", "Kiosk_Header",
// NOTE:   "Kiosk_Previous_Header", "Kiosk_Reward_Header" through 0x14472a150[22284] (the out-of-line helper of the undeclared ULuauBehavior
// NOTE:   +0x230 helper type), now the ULuauBehavior member AddNetworkedProperty (mc #37; 15+ call sites).
// NOTE: Slot 196 pushes the valid quest GUIDs and the three headers to the owning AA2KioskActor's SetQuestLines event (0x1452e7950[22284]).
#include "UProgressionKioskComponent.h"
#include "AA2KioskActor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, TargetQuests) == 0x450, "shipping +0x450");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, Header) == 0x460, "shipping +0x460");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, PreviousHeader) == 0x470, "shipping +0x470");
static_assert(STRUCT_OFFSET(UProgressionKioskComponent, RewardHeader) == 0x480, "shipping +0x480");
static_assert(sizeof(UProgressionKioskComponent) == 0x510, "UProgressionKioskComponent shipping size 0x510");
static_assert(sizeof(FProgressionQuestReference) == 0x10, "slot 196 walks TargetQuests with a 16-byte stride");
#endif

// CL 31419: the networked properties are registered per class by slot 192 (FLuauBehaviorNetworkedProperties::AddNetworkedProperty 0x1447d5f50),
// no longer by the ctor (CL 22284 ULuauBehavior::AddNetworkedProperty 0x14472a150[22284]).

// 0x1454e6550: default ctor (ULuauBehavior() 0x144748860 without an initializer). The UPROPERTY members are default-constructed
// (+0x450..+0x48F zeroed). ComponentName is move-assigned from an ANSI-built temporary (0x140fcdf50); DefaultNetVarNames is not touched.
// Each registration calls UProgressionKioskComponent::StaticClass (0x14538ba50) again. Strings: 0x14856a438[22284], 0x14802a768[22284], 0x14856a450[22284] /
// 0x147697e88[22284], 0x14856a460[22284] / 0x14847fe10[22284], 0x14856a478[22284] / 0x14847fe20[22284] (all ANSI).
UProgressionKioskComponent::UProgressionKioskComponent()
{
	ComponentName = FString("progressionKiosk");
}

// slot 197, 0x1454718d0[22284]. Super (0x1454478a0); Cast<AA2KioskActor>(OwnerPrivate +0x98) (AA2KioskActor::StaticClass 0x14531f3d0, the
// struct-base-chain IsA); a local TArray<FGuid> gets every TargetQuests[i].Guid with (A|B|C|D) != 0 (FGuid::IsValid); then the UHT event
// caller AA2KioskActor::SetQuestLines 0x1452e7950[22284] (Kiosk, &Guids, &Header, &PreviousHeader, &RewardHeader). Shipping has no null check on
// the cast result before the call.
void UProgressionKioskComponent::LuauSlot197_OnServerDataChanged()
{
	Super::LuauSlot197_OnServerDataChanged();
	AA2KioskActor* Kiosk = Cast<AA2KioskActor>(GetOwner());
	TArray<FGuid> Guids;
	for (const FProgressionQuestReference& Quest : TargetQuests)
	{
		if (Quest.Guid.IsValid())
		{
			Guids.Add(Quest.Guid);
		}
	}
	Kiosk->SetQuestLines(Guids, Header, PreviousHeader, RewardHeader);
}

// slot 192, 0x1454f8ce0: one 0x1447d5f50 call per property (UProgressionKioskComponent::StaticClass() = Z_Construct_UClass_UProgressionKioskComponent_NoRegister each time).
void UProgressionKioskComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "TargetQuests", "TargetQuests", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "Header", "Kiosk_Header", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "PreviousHeader", "Kiosk_Previous_Header", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "RewardHeader", "Kiosk_Reward_Header", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "GlyphColors", "Kiosk_GlyphColors", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "ActivationQuest", "Kiosk_ActivationQuest", false);
	Out.AddNetworkedProperty(UProgressionKioskComponent::StaticClass(), "LicenceQuest", "Kiosk_LicenceQuest", false);
}
