// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144730540): owned function CHANGED since CL 22284 (0x1446a2ed0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446c2f50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446c3af0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144757850): cited-game function CHANGED since CL 22284 (0x1446d1da0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d5690); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446fda30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472b980); re-reconstruct from the 31419 binary
// NOTE: Done: SerializeCompiledData (NEW slot 87, 0x144757850) and the FProjectSource string form it uses: ProjectSourceToString
// NOTE:   0x1446fda30[22284] and ParseProjectSource 0x1446d5690[22284] (with its inlined FProjectSource::IsValidChecked logs, LogTemp).
#include "USandboxCompiledProjectData.h"

namespace
{
	// 0x149691080 (byte, 1): the ProjectLinkVersion a parsed source starts with.
	constexpr uint8 SandboxProjectLinkVersion = 1;
}

// 0x1446fda30[22284]
FString USandboxCompiledProjectData::ProjectSourceToString(const FProjectSource& Source)
{
	FString Result;
	Result += "1;";
	switch (Source.DataSource) // +0x14
	{
	case EProjectSource::BakedFile: Result += "f;"; break;
	case EProjectSource::LiveFile:  Result += "l;"; break;
	case EProjectSource::Cloud:     Result += "c;"; break;
	default: break;
	}
	switch ((int32)Source.Type) // +0x18: 1 g, 2 q, 3 p (Unknown writes nothing)
	{
	case 1: Result += "g;"; break;
	case 2: Result += "q;"; break;
	case 3: Result += "p;"; break;
	default: break;
	}
	Result += Source.ProjectID.ToString(EGuidFormats::Digits); // 0x1410e9f00

	if (Source.DataSource == EProjectSource::BakedFile || Source.DataSource == EProjectSource::LiveFile)
	{
		Result += FString(TEXT(";")) + Source.SaveTime.ToString(TEXT("%Y-%m-%d-%H-%M-%S")); // 0x1411046d0, format 0x1495e0e08[22284]
	}
	else if (Source.DataSource == EProjectSource::Cloud)
	{
		if (Source.VersionIdentifier.DigestString.Len() > 0) // FString ArrayNum (+0x30) > 1
		{
			// 0x14472b980[22284]: "%08d-%s"
			Result += FString(TEXT(";")) + FString::Printf(TEXT("%08d-%s"), Source.VersionIdentifier.VersionNumber, *Source.VersionIdentifier.DigestString);
		}
		else
		{
			Result += TEXT(";");
		}
		if (Source.VersionRange.IsSet()) // +0x68
		{
			Result += FString(TEXT(";")) + Source.VersionRange.GetValue().ToString(); // 0x1447d84b0
		}
	}
	return Result;
}

// 0x1446d5690[22284]
FProjectSource USandboxCompiledProjectData::ParseProjectSource(const FString& String)
{
	FProjectSource Result;
	Result.ProjectLinkVersion = SandboxProjectLinkVersion;

	TArray<FString> Fields;
	String.ParseIntoArray(Fields, TEXT(";"), false); // 0x140fd8380
	const int32 Num = Fields.Num();
	if (Num != 3 && Num != 5 && Num != 6)
	{
		return Result;
	}

	FString SourceField, KindField, IdField, VersionField, RangeField;
	if (Num == 3)
	{
		// Legacy form "<source>;<kind>;<id>-<rest>" (field 0 is the source; there is no leading version field).
		SourceField = Fields[0];
		KindField = Fields[1];
		FString Rest = Fields[2];
		Rest.Split(TEXT("-"), &IdField, &VersionField); // 0x140fdded0
	}
	else
	{
		SourceField = Fields[1];
		KindField = Fields[2];
		IdField = Fields[3];
		VersionField = Fields[4];
		if (Num == 6)
		{
			RangeField = Fields[5];
		}
	}

	if (FCString::Stricmp(*KindField, TEXT("g")) == 0) { Result.Type = (EProjectType)1; } // 0x141004ab0
	if (FCString::Stricmp(*KindField, TEXT("q")) == 0) { Result.Type = (EProjectType)2; }
	if (FCString::Stricmp(*KindField, TEXT("p")) == 0) { Result.Type = (EProjectType)3; }

	const bool bBaked = FCString::Stricmp(*SourceField, TEXT("f")) == 0;
	const bool bLive = !bBaked && FCString::Stricmp(*SourceField, TEXT("l")) == 0;
	if (bBaked || bLive)
	{
		Result.DataSource = bBaked ? EProjectSource::BakedFile : EProjectSource::LiveFile;
		FDateTime::Parse(VersionField, Result.SaveTime); // 0x1410fbb60
		FGuid::Parse(IdField, Result.ProjectID);         // 0x1410fbde0
		Result.VersionIdentifier.VersionNumber = 0;
	}
	else if (FCString::Stricmp(*SourceField, TEXT("c")) == 0)
	{
		Result.DataSource = EProjectSource::Cloud;
		FGuid::Parse(IdField, Result.ProjectID);
		if (VersionField.Len() > 0)
		{
			FString NumberString, Digest;
			VersionField.Split(TEXT("-"), &NumberString, &Digest);
			Result.VersionIdentifier.VersionNumber = FCString::Atoi(*NumberString); // _wtoi
			Result.VersionIdentifier.DigestString = Digest;
		}
		if (RangeField.Len() > 0)
		{
			// 0x1447d1250 per " || " part (a leading letter makes it a channel name); a failing part leaves VersionRange unset (0x1446c2f50[22284])
			Result.VersionRange = FReleaseVersionRange::Parse(RangeField);
			// TODO(mothership 0x1446d5690[22284]): resolving the range to a concrete cloud release is the Mothership side's job (not implemented).
		}
	}
	else
	{
		return Result;
	}

	// Inlined FProjectSource::IsValidChecked (LogTemp)
	if (!Result.ProjectID.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked ProjectID.IsValid()")); // 0x14804dbf0[22284]
	}
	else if (Result.Type == EProjectType::Unknown)
	{
		UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked Type == EProjectType::Unknown")); // 0x14804dcd0[22284]
	}
	else if (Result.DataSource == EProjectSource::Cloud)
	{
		if (!Result.VersionRange.IsSet() && Result.VersionIdentifier.VersionNumber == 0)
		{
			UE_LOG(LogTemp, Error, TEXT("FProjectSource::IsValidChecked DataSource == EProjectSource::Cloud && VersionIdentifier.VersionNumber == 0")); // 0x14804dd70[22284]
		}
	}
	else if (Result.VersionIdentifier.VersionNumber != 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("FProjectSource::IsValidChecked DataSource != EProjectSource::Cloud && VersionIdentifier.VersionNumber != 0")); // 0x14804de68[22284]
	}
	return Result;
}

// slot 87, 0x144757850
void USandboxCompiledProjectData::SerializeCompiledData(FArchive& Ar)
{
	uint16 Version = 2; // a local in shipping (not stored)
	Ar << Version;
	Ar << (int32&)ProjectType; // +0x44
	Ar << FormatVersion;       // +0x30
	Ar << ProjectGuid;         // +0x34 (0x1410e6200)
	if (Version <= 1)
	{
		DataSource.ProjectID = ProjectGuid; // +0xA4
	}
	else
	{
		FString SourceString = ProjectSourceToString(DataSource); // +0xA0
		Ar << SourceString;                                       // 0x140fcf180
		if (Ar.IsLoading())
		{
			DataSource = ParseProjectSource(SourceString); // move-assign 0x1446c3af0[22284]
		}
	}
	FProjectDataInstance::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&Settings, FProjectDataInstance::StaticStruct(), nullptr); // +0x48, 0x14120a9f0
}

// ctor 0x144730540 (shipping; UObject() first). DataSource.ProjectLinkVersion = 1 comes from the FProjectSource initializer.
USandboxCompiledProjectData::USandboxCompiledProjectData()
{
	FormatVersion = 1; // +0x30 (qword store 1: also zeroes +0x34)
}
