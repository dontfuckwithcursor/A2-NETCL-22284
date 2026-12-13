#include "UOvrPacketMethods.h"

// native thunk 0x1449209b0
void UOvrPacketMethods::Packet_Free(FOvrPacket& Model)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UOvrPacketMethods::Serialize(FArchive& Ar)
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
