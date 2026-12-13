// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: Shared NetVars "config layer" helpers used by ANetVarTriggerApplier (0x1453e7a60 / OnOverlapEnd 0x1454071a0) and UEffectVolume
// NOTE:   (0x1453e7b00 / 0x1454202d0). A layer is a separate store whose root children are linked under the default instance's root, so
// NOTE:   the store with the higher priority (FNetVarStore +0x00) wins per name; removing the layer unlinks those children again.
#pragma once

#include "CoreMinimal.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "UNetVarSystem.h"

namespace A2NetVarConfigLayer
{
	// The default instance's root id: FNetVarId(System->DefaultInstance (+0x88)->Store (+0x20), {1, 0}) (0x1446c58b0)
	inline FNetVarId DefaultRootId(UNetVarSystem* System)
	{
		return FNetVarId(System->DefaultInstance->Store, FNetVarLocalId(1, 0));
	}

	// Inlined in 0x1453e7a60 / 0x1453e7b00: every root child of Layer becomes a candidate under the default root
	// (FNetVarStoreSet::OnChildAdded 0x144651640[22284] on System->StoreSet +0x78).
	inline void Apply(UNetVarSystem* System, FNetVarStore* Layer)
	{
		const FNetVarId LayerRoot(Layer, FNetVarLocalId(1, 0));
		const FNetVarId DefaultRoot = DefaultRootId(System);
		for (const FNetVarId& ChildId : LayerRoot.GetChildIds()) // 0x1446e33f0
		{
			System->StoreSet->OnChildAdded(DefaultRoot, ChildId);
		}
	}

	// 0x144674670[22284] (StoreSet, &ParentId, &Id, 0): only a direct root child of its own store (ParentIndices[Id.Index] == 0, store +0xA8)
	// is removed from ParentId (FNetVarStoreSet::RemoveNode 0x1446695a0[22284], bFlag false).
	inline void RemoveRootChild(FNetVarStoreSet* StoreSet, const FNetVarId& ParentId, const FNetVarId& Id)
	{
		if (Id.Local.Index == 0 || Id.Store == nullptr)
		{
			return;
		}
		const uint16* ParentIndex = Id.Store->Data.ParentIndices.Find(Id.Local.Index);
		if (ParentIndex != nullptr && *ParentIndex == 0)
		{
			StoreSet->RemoveNode(ParentId, Id, false);
		}
	}

	// Inlined in OnOverlapEnd 0x1454071a0 / 0x1454202d0: the counterpart of Apply.
	inline void Remove(UNetVarSystem* System, FNetVarStore* Layer)
	{
		const FNetVarId LayerRoot(Layer, FNetVarLocalId(1, 0));
		const FNetVarId DefaultRoot = DefaultRootId(System);
		for (const FNetVarId& ChildId : LayerRoot.GetChildIds())
		{
			RemoveRootChild(System->StoreSet, DefaultRoot, ChildId);
		}
	}
}
