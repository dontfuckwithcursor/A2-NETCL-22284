// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14466f380): cited-game function CHANGED since CL 22284 (0x144608010); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144620890); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144692710): cited-game function CHANGED since CL 22284 (0x144620ff0); re-reconstruct from the 31419 binary
// NOTE: ctor/vtable: no own code (shared ictor 0x1411c1c90 = UObject ctor; slot 0 is the ICF-folded dtor 0x1411c8ec0).
// NOTE: CreateTimer's Callable is by value in shipping (the exec thunk 0x144696d90 copy-constructs it and the impl moves out
//       of it); the generated declaration says const&, so the copy happens here instead.
#include "ULuauClock.h"
#include "Engine/World.h"
#include "LuauBinding.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauClock) == 0x28, "ULuauClock shipping size is 0x28");
#endif

namespace
{
	// 48-byte element of the global TMap<UWorld*, TArray<Timer>> 0x14957c590[22284].
	struct FLuauTimer
	{
		int32 Unknown00 = 1000; // +0x00 (always 1000)
		float Interval = 0.f;   // +0x04
		float Remaining = 0.f;  // +0x08
		FLuaCallable Callable;  // +0x10
	};

	TMap<UWorld*, TArray<FLuauTimer>> GLuauTimers;                         // 0x14957c590[22284]
	TMap<UWorld*, TArray<TSharedPtr<FLuauTimeoutWaiter>>> GLuauTimeouts;   // 0x14957c540[22284]
}

// native thunk 0x144696d90, impl 0x14466f380
int32 ULuauClock::CreateTimer(UWorld* World, float BetweenTime, const FLuaCallable& Callable)
{
	FLuauTimer& Timer = GLuauTimers.FindOrAdd(World).AddDefaulted_GetRef();
	Timer.Interval = BetweenTime;
	Timer.Remaining = BetweenTime;
	Timer.Callable = Callable;
	return 0; // the impl always returns 0
}

// native thunk 0x144696fc0 (body inlined in the thunk): no null check, TimeSeconds narrowed to float.
float ULuauClock::GetTime(UWorld* World)
{
	return (float)World->TimeSeconds;
}

// native thunk 0x1446974f0, impl 0x144692710
float ULuauClock::Timeout(UWorld* World, float seconds)
{
	TSharedPtr<FLuauTimeoutWaiter> Waiter = MakeShared<FLuauTimeoutWaiter>();
	Waiter->Seconds = seconds;
	GLuauTimeouts.FindOrAdd(World).Add(Waiter);
	// the binding layer turns this call's result into a Promise that ProcessTimers resolves (holder 0x149c07d40[22284])
	GLuauPendingTimeout = Waiter;
	return 0.f;
}

// 0x144620890[22284]
void ULuauClock::ProcessTimers(UWorld* World, float DeltaTime)
{
	if (TArray<FLuauTimer>* Timers = GLuauTimers.Find(World))
	{
		// callbacks may add timers: iterate by index over the entries present now
		const int32 Count = Timers->Num();
		for (int32 Index = 0; Index < Count && Index < Timers->Num(); ++Index)
		{
			FLuauTimer& Timer = (*Timers)[Index];
			Timer.Remaining -= DeltaTime;
			if (Timer.Remaining <= 0.f)
			{
				Timer.Remaining = Timer.Interval;
				const FLuaCallable Callable = Timer.Callable;
				LuauBinding::CallRef(Callable, TEXT("LuauClock timer"));
			}
		}
	}

	TArray<TSharedPtr<FLuauTimeoutWaiter>>* Timeouts = GLuauTimeouts.Find(World);
	if (Timeouts == nullptr)
	{
		return;
	}
	TArray<TSharedPtr<FLuauTimeoutWaiter>> Fired;
	for (int32 Index = Timeouts->Num() - 1; Index >= 0; --Index)
	{
		TSharedPtr<FLuauTimeoutWaiter>& Waiter = (*Timeouts)[Index];
		Waiter->Seconds -= DeltaTime;
		if (Waiter->Seconds <= 0.f)
		{
			Fired.Insert(Waiter, 0);
			Timeouts->RemoveAt(Index);
		}
	}
	for (const TSharedPtr<FLuauTimeoutWaiter>& Waiter : Fired)
	{
		const float Overshoot = -Waiter->Seconds;
		LuauBinding::CallRefWith(Waiter->Resolve, TEXT("LuauClock timeout"), [Overshoot](lua_State* L)
		{
			lua_pushnumber(L, Overshoot);
			return 1;
		});
	}
}

void ULuauClock::ClearWorld(UWorld* World)
{
	GLuauTimers.Remove(World);
	GLuauTimeouts.Remove(World);
}
