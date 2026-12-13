// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 7 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: TeamChange. Ctor is the default ctor (no member init); BeginPlay is a plain Super call (shared jump thunk), so neither is declared.
// NOTE: finding: TeamChange only does Cast<ITicketHolder>(OtherActor) (GetInterfaceAddress 0x14138fc60) and discards the result; teamIndex is unused.
#include "UTeamChangeButton.h"
#include "GameFramework/Actor.h"
#include "UTicketHolder.h"

// native thunk 0x144735bd0
// impl 0x1447d7640
void UTeamChangeButton::TeamChange(AActor* OtherActor, int32 teamIndex)
{
	if (OtherActor != nullptr)
	{
		// 0x14138fc60 = UObject::GetInterfaceAddress(UTicketHolder::StaticClass()) (verified: CLASS_Interface flag test, != UInterface,
		// then the implemented-interface walk), i.e. the body of Cast<ITicketHolder>(UObject*). The result is discarded in shipping.
		ITicketHolder* TicketHolder = Cast<ITicketHolder>(OtherActor);
		(void)TicketHolder;
	}
}
