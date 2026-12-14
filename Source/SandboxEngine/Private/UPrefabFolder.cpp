// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144759c50): cited-game function CHANGED since CL 22284 (0x1446d54b0); re-reconstruct from the 31419 binary
// NOTE: done: FindOrMakeSubFolder. Virtuals dump only shows the folded UObject ctor (no overrides).
// NOTE: finding: folders are named UObjects (outer = parent folder, name = folder name) with native ParentFolder/FolderName members.
#include "UPrefabFolder.h"

// native thunk 0x14472b390
// impl 0x144759c50
UPrefabFolder* UPrefabFolder::FindOrMakeSubFolder(const FString& Name)
{
	if (TObjectPtr<UPrefabFolder>* Existing = SubFolderMaps.Find(Name))
	{
		return *Existing;
	}

	UPrefabFolder* NewFolder = NewObject<UPrefabFolder>(this, FName(*Name));
	NewFolder->ParentFolder = this; // shipping: TWeakObjectPtr assign 0x1413a2200
	NewFolder->FolderName = Name;
	SubFolderMaps.Add(Name, NewFolder);
	SubFolders.Add(NewFolder);
	// CL 31419: the parent's path gets a trailing "/" (EndsWith 0x140fd4a50, append 0x140fd13b0) and the child's is <parent path><name>/.
	if (!FolderPath.EndsWith(TEXT("/")))
	{
		FolderPath += TEXT("/");
	}
	NewFolder->FolderPath = FolderPath + Name + TEXT("/");
	return NewFolder;
}
