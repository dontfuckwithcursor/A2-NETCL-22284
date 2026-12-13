#include "UOvrPurchasePagesMethods.h"

// native thunk 0x144921110
FOvrPurchase UOvrPurchasePagesMethods::PurchasePages_GetElement(const FOvrPurchasePages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrPurchase();
}

// native thunk 0x144921360
FString UOvrPurchasePagesMethods::PurchasePages_GetNextUrl(const FOvrPurchasePages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144921470
int64 UOvrPurchasePagesMethods::PurchasePages_GetSize(const FOvrPurchasePages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x144921540
bool UOvrPurchasePagesMethods::PurchasePages_HasNextPage(const FOvrPurchasePages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrPurchasePagesMethods::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
