// @reconstructed
// Shared module log category LogA2 (shipping global 0x149d7b0a8, static initializer near 0x140f14476).
// One category object in the binary, so declared extern here and defined once in A2Log.cpp (unity-build safe).
#pragma once

#include "CoreMinimal.h"
#include "Logging/LogMacros.h"

A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2, Log, All);
// CL 31419: LogA2Moderation (shipping global 0x149d7c198, static initializer at 0x140f18816; 35 references).
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2Moderation, Log, All);
// CL 31419: LogGenericPooling (shipping global 0x149d7cab0, static initializer at 0x140f1b1b6; 17 references).
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogGenericPooling, Log, All);
// CL 31419: LogA2Audio (shipping global 0x149d7b360, static initializer at 0x140f153d0); shared by UA2SoundComponent and
// UA2AnnouncementManagerComponent (file-static in the CL 22284 reconstruction).
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2Audio, Log, All);
// CL 31419: LogA2VOIPSubsystem (shipping global 0x149d7c178, static initializer at 0x140f189d0); shared by UA2VOIPSubsystem and
// UVoipInputComponent (file-static in UA2VOIPSubsystem.cpp before).
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2VOIPSubsystem, Log, All);

// CL 31419 log shape: record format "%s(%s): %s" = (function, line, message). Shipping builds the message with FString::Printf
// (0x140fd9340), the line with FString::FromInt (0x140fd14e0) and the function from an ANSI literal (0x140fcdf50); Function/Line are
// the original source's __FUNCTION__/__LINE__, so they are passed explicitly here (the record's line is cited next to each use).
#define A2_LOG_FL(CategoryName, Verbosity, Function, Line, Format, ...) \
	UE_LOG(CategoryName, Verbosity, TEXT("%s(%s): %s"), *FString(Function), *FString::FromInt(Line), *FString::Printf(Format, ##__VA_ARGS__))
