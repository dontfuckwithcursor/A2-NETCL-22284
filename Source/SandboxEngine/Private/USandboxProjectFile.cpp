// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 4 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Done: the three NEW virtuals' base bodies (slots 87-89 of vtable 0x148111b28). No native UFUNCTIONs.
#include "USandboxProjectFile.h"

// slot 87, 0x141f2b090 (COMDAT shared with slot 89 and unrelated classes)
FString USandboxProjectFile::GetDataFilePath()
{
	return FString(TEXT(""));
}

// slot 88, 0x140faaeb0 (shared "return false" body)
bool USandboxProjectFile::SaveProjectFile(USandboxProjectDataBundle* Bundle)
{
	return false;
}

// slot 89, 0x141f2b090
FString USandboxProjectFile::GetDataFolderPath()
{
	return FString(TEXT(""));
}
