// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446c4f10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d4e40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144759c50): cited-game function CHANGED since CL 22284 (0x1446d54b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446da420); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e1af0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e3340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eb6d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eee50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446efa50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f3690); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f6ab0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446fc140); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446fc4a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446fe2f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470d900); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470da20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e2190): cited-game function CHANGED since CL 22284 (0x14470dde0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470e370); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470e4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470e940); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144710ff0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447c6820): cited-game function CHANGED since CL 22284 (0x14471a620); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14471af90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14471f8b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447c6730): owned function CHANGED since CL 22284 (0x144724e50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144725100); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144726f80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447d1200): owned function CHANGED since CL 22284 (0x144729180); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447d6200): cited-game function CHANGED since CL 22284 (0x14472a460); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472a980); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472c6f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472d020); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done (first pass): ctor, Initialize, OnWorldBeginPlay, BeginPlay (vtable slot 95, impl 0x1447c6820) structure, BeginDestroy.
// NOTE: helpers identified after the IDA DB rebuild are named at their call sites:
// NOTE:   the 0x168-byte native sandbox runtime object (+0x298), SandboxMigrations.json parsing, prefab/collection loading
// NOTE:   (0x14472C6F0[22284], 0x144726F80[22284], 0x144725100[22284]), the "Recompile_Script" net event registration and the recompile timer lambda.
// NOTE: finding: original source file is A2/Source/SandboxEngine/Private/SandboxEngine.cpp (log records).
// NOTE: finding: BeginPlay is a virtual UFUNCTION (exec thunk dispatches through vtable slot 95).
// NOTE: finding: DoesSupportWorldType / ShouldCreateSubsystem / GetWorld slots in the dump are the stock UWorldSubsystem bodies (not overridden).
// NOTE: finding: the UNetVarsManager lookup (sub_14470DC80) has a global override instance (byte_149C08590 / qword_149C08598).
#include "USandboxEngine.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Level.h"
#include "U_Interface_NetVarSystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "AModuleSlot.h"
#include "ULoadedGameMode.h"
#include "ULuauScriptComponent.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Subsystems/SubsystemCollection.h"
#include "UGamemodesManager.h"
#include "USandboxProjectManager.h"
#include "UPrefabLODSystem.h"
#include "UObjectPrefabCollection.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "UNetEventsManager.h"
#include "ULuauVM.h"
#include "UUnrealLuaBridge.h"
#include "ULuauBehavior.h"
#include "UPrefabTypeManager.h"
#include "UObjectPrefabDefinition.h"
#include "UPrefabComponent.h"
#include "UPrefabFolder.h"
#include "UPrefabsRootDataAsset.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/ObjectLibrary.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "JsonObjectConverter.h"
#include "UObject/UObjectIterator.h"
#include "UObject/Package.h"
#include "ULuauBlueprintComponent.h"
#include "UObjectPrefabDefinitionSettings.h"

DEFINE_LOG_CATEGORY(LogSandbox); // 0x149d25bb0 (static init 0x140ea62c0)

// 0x1447bfe60: "struct.<Name>" / "enum.<Name>" (when the text has a "."), else null / num / bool / str / obj / arr / lclr; anything else is null.
static TSharedPtr<FSEVariableType> ParseSandboxVariableType(FString Text)
{
	TSharedPtr<FSEVariableType> Type = MakeShared<FSEVariableType>();
	if (Text.Find(TEXT(".")) != INDEX_NONE)
	{
		if (Text.RemoveFromStart(TEXT("struct.")))
		{
			Type->StructName = FName(*Text);
			return Type;
		}
		if (Text.RemoveFromStart(TEXT("enum.")))
		{
			// UEnum::LookupEnumName (0x14126da80) of "<Enum>::<Enum>_MAX", any package
			UEnum* Enum = nullptr;
			UEnum::LookupEnumName(FName(), FName(*(Text + TEXT("::") + Text + TEXT("_MAX"))), EFindFirstObjectOptions::EnsureIfAmbiguous, &Enum);
			Type->Enum = Enum;
			return Type;
		}
	}
	static const TCHAR* const Primitives[] = {TEXT("null"), TEXT("num"), TEXT("bool"), TEXT("str"), TEXT("obj"), TEXT("arr")};
	for (uint8 Kind = 0; Kind < UE_ARRAY_COUNT(Primitives); ++Kind)
	{
		if (FCString::Strcmp(*Text, Primitives[Kind]) == 0) // 0x141004ab0
		{
			Type->Kind = Kind;
			return Type;
		}
	}
	if (FCString::Strcmp(*Text, TEXT("lclr")) == 0)
	{
		Type->Kind = 7;
		Type->CustomKind = 5;
	}
	return Type;
}

bool FFullVariableType::ImportTextItem(const TCHAR*& Buffer, int32 PortFlags, UObject* Parent, FOutputDevice* ErrorText)
{
	Type = ParseSandboxVariableType(FString(Buffer));
	return true;
}

// ctor 0x1447a4ef0: default constructor (parent constructed without a forwarded FObjectInitializer); besides zero-inits it sets the values below.
USandboxEngine::USandboxEngine()
{
	// ctor 0x1447a4ef0 (shipping; UWorldSubsystem() first)
	MigrationHistory.CurrentMigrationVersion = 1; // +0xA8 (MigrationHistory +0x58, +0x50)
	// NOTE: shipping also stores dword +0x301 = 0x01000000, i.e. byte +0x304 = 1 (between bUnknown303 and bLocalSpectatorMode); no member models it.
}

// slot 88, 0x1447c6730
// Consumes the parameters of a call to an unbound native function and returns defaults.
static void SandboxUnboundNativeThunk(UObject* Context, FFrame& Stack, RESULT_DECL)
{
	if (const UFunction* Function = Stack.CurrentNativeFunction)
	{
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			if (It->HasAnyPropertyFlags(CPF_ReturnParm))
			{
				continue;
			}
			void* Temp = FMemory::Malloc(FMath::Max(It->GetSize(), 1), It->GetMinAlignment());
			It->InitializeValue(Temp);
			Stack.StepCompiledIn(Temp, It->GetClass());
			It->DestroyValue(Temp);
			FMemory::Free(Temp);
		}
	}
	P_FINISH;
}

void USandboxEngine::Initialize(FSubsystemCollectionBase& Collection)
{
	// Diagnostic (not shipping): a native UFUNCTION without a bound thunk crashes at a null call when a Blueprint invokes it. Name them and
	// make them no-ops.
	static bool bNativeCheckDone = false;
	if (!bNativeCheckDone)
	{
		bNativeCheckDone = true;
		for (TObjectIterator<UFunction> It; It; ++It)
		{
			if (It->GetNativeFunc() == nullptr)
			{
				UE_LOG(LogTemp, Error, TEXT("Native function without thunk: %s"), *It->GetFullName());
				if (It->HasAnyFunctionFlags(FUNC_Native))
				{
					It->SetNativeFunc(&SandboxUnboundNativeThunk);
				}
			}
		}
	}
	Collection.InitializeDependency<USandboxProjectManager>();

	static bool bStaticInitDone = false; // byte_149C09FDC
	if (!bStaticInitDone)
	{
		// 0x14470e940[22284] ("ObjectPrefab") + 0x14470e4f0[22284] ("ObjectMetaData"): the net var types of the prefab nodes
		RegisterNetworkedObjectPrefabTypes();
		bStaticInitDone = true;
	}
}

// slot 91, 0x1447d1200
void USandboxEngine::OnWorldBeginPlay(UWorld& InWorld)
{
	UGameInstance* GameInstance = GetWorld()->GetGameInstance();
	if (!GameInstance)
	{
		return;
	}
	// sub_14470DC80(GameInstance) = GetSubsystem<UNetVarsManager>() (with global override, see NOTE)
	UNetVarsManager* NetVarsManager = GameInstance->GetSubsystem<UNetVarsManager>();
	// lambda functor 0x148050a18[22284] (Execute 0x14471f8b0[22284]) on the manager's one-shot creation event (+0x38): once the system exists, a UFunction
	// delegate to this subsystem's BeginPlay is queued on the system's +0x60 event (AddUFunction 0x1446c4f10[22284]), which the authority path of
	// InitNetVarSystem broadcasts right after.
	NetVarsReadyHandle = NetVarsManager->OnNetVarSystemCreated.AddLambda([NetVarsManager, this]()
	{
		NetVarsManager->netVarSystem->Unknown60.AddUFunction(this, FName(TEXT("BeginPlay")));
	}); // handle -> +0x240
}

// 0x1447594e0 (0x1446d4e40[22284]): the component template of ComponentClass on ActorClass: the CDO's components first, then the
// construction-script nodes (AllNodes +0x38, then RootNodes +0x28) of each blueprint class up to AActor whose ComponentClass (+0x28) is a
// ComponentClass, as USCS_Node::GetActualComponentTemplate (0x143e0c350) of the original blueprint class, so inherited overrides resolve.
// Null for a non-actor or pending-kill class. Name INFERRED.
static UActorComponent* FindPrefabDefaultComponent(UClass* ActorClass, UClass* ComponentClass)
{
	if (ActorClass == nullptr || !ActorClass->IsChildOf(AActor::StaticClass()) || !IsValid(ActorClass))
	{
		return nullptr;
	}
	if (const AActor* CDO = Cast<AActor>(ActorClass->GetDefaultObject()))
	{
		if (UActorComponent* Component = CDO->FindComponentByClass(ComponentClass))
		{
			return Component;
		}
	}
	UBlueprintGeneratedClass* ActualClass = Cast<UBlueprintGeneratedClass>(ActorClass);
	for (UBlueprintGeneratedClass* BlueprintClass = ActualClass; BlueprintClass != nullptr;
		BlueprintClass = Cast<UBlueprintGeneratedClass>(BlueprintClass->GetSuperClass()))
	{
		if (BlueprintClass->SimpleConstructionScript == nullptr)
		{
			continue;
		}
		const TArray<USCS_Node*>* NodeLists[] = {&BlueprintClass->SimpleConstructionScript->GetAllNodes(),
			&BlueprintClass->SimpleConstructionScript->GetRootNodes()};
		for (const TArray<USCS_Node*>* Nodes : NodeLists)
		{
			for (USCS_Node* Node : *Nodes)
			{
				if (ComponentClass != nullptr && Node->ComponentClass != nullptr && Node->ComponentClass->IsChildOf(ComponentClass))
				{
					return Node->GetActualComponentTemplate(ActualClass);
				}
			}
		}
	}
	return nullptr;
}

// 0x14472c6f0[22284]
void USandboxEngine::UpdateMigrationState()
{
	// the save path is built in shipping but only the stripped editor branch uses it
	const FString SavePath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("SandboxEngine"), TEXT("SandboxMigrations.json"));
	(void)SavePath;
	TMap<FName, FLuaBlueprintMigrationState> NewStates;
	TMap<FName, uint16> ChangedVersions;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (Class->HasAnyClassFlags(CLASS_Abstract) || !Class->IsChildOf(ULuauBehavior::StaticClass())) // class +0xD4 bit 0
		{
			continue;
		}
		ULuauBehavior* DefaultBehavior = Cast<ULuauBehavior>(Class->GetDefaultObject()); // +0x110
		const FName Key(*DefaultBehavior->ComponentName); // +0x360
		const FLuauBehaviorMigrations Migrations = DefaultBehavior->LuauSlot191_GetMigrations(); // vtable +0x5F8
		FLuaBlueprintMigrationState State;
		State.LatestVersion = (uint16)Migrations.Version;
		State.Migrations = Migrations.Migrations; // 0x1446fc140[22284]
		NewStates.Add(Key, State);
		const FLuaBlueprintMigrationState* Previous = MigrationHistory.LatestState.LuaBlueprintMigrationStates.Find(Key);
		if (Previous == nullptr || Previous->LatestVersion != State.LatestVersion)
		{
			ChangedVersions.Add(Key, State.LatestVersion);
		}
	}
	MigrationHistory.LatestState.LuaBlueprintMigrationStates = MoveTemp(NewStates); // 0x1446fc4a0[22284] (+0x58)
}

// 0x1447cb450 (0x144726f80[22284]). CL 31419 has no prefab collections: every UObjectPrefabDefinition under /Game/A2/Prefabs/ is a native
// definition (NativeDefinitions); those with a UPrefabComponent template, and a transient definition for each prefab blueprint there without
// one, are filed into the RootFolder tree by path and kept in RawPrefabDefinitions.
void USandboxEngine::LoadPrefabCollections()
{
	const FString PrefabsPath(TEXT("/Game/A2/Prefabs/"));

	UObjectLibrary* DefinitionLibrary = UObjectLibrary::CreateLibrary(UObjectPrefabDefinition::StaticClass(), false, false); // 0x143ba5e40
	DefinitionLibrary->LoadAssetsFromPath(PrefabsPath); // vtable +0x2E8
	RawPrefabDefinitions.Empty(); // +0x1D8
	TArray<UObjectPrefabDefinition*> LoadedDefinitions;
	DefinitionLibrary->GetObjects<UObjectPrefabDefinition>(LoadedDefinitions); // 0x144794a70

	RootFolder = NewObject<UPrefabFolder>(this, FName(TEXT("Root"))); // +0x180
	RootFolder->FolderPath = PrefabsPath; // +0xB0

	// files a definition under the folder path of PathObject below PrefabsPath (the last path element, the asset itself, is dropped)
	auto FileIntoFolders = [this, &PrefabsPath](UObject* PathObject, UObjectPrefabDefinition* Definition)
	{
		const FString PathName = PathObject->GetPathName(); // 0x141390d20
		FString PackagePath;
		FString ObjectName;
		if (!PathName.Split(TEXT("."), &PackagePath, &ObjectName)) // 0x140fdded0
		{
			return false;
		}
		PackagePath.RemoveFromStart(PrefabsPath); // 0x140fdace0
		TArray<FString> Folders;
		PackagePath.ParseIntoArray(Folders, TEXT("/"), true); // 0x140fd8380
		Folders.Pop(); // the asset itself
		UPrefabFolder* Folder = RootFolder;
		for (const FString& FolderName : Folders)
		{
			Folder = Folder->FindOrMakeSubFolder(FString(FolderName)); // 0x144759c50
		}
		Folder->PrefabDefinitions.Add(Definition); // +0x88
		RawPrefabDefinitions.Add(Definition);      // +0x1D8
		return true;
	};

	TSet<UClass*> DefinedBlueprints;
	for (UObjectPrefabDefinition* Definition : LoadedDefinitions)
	{
		DefinedBlueprints.Add(Definition->Blueprint.Get()); // 0x14478dca0 (+0x30)
		NativeDefinitions.Add(Definition);                  // +0x188 (0x140fe1c30)
		UPrefabComponent* PrefabTemplate = Cast<UPrefabComponent>(FindPrefabDefaultComponent(Definition->Blueprint.Get(), UPrefabComponent::StaticClass())); // 0x1447594e0
		if (PrefabTemplate == nullptr)
		{
			UE_LOG(LogSandbox, Error, TEXT("Loading prefab from Prefab Definition that doesnt have a PrefabComponent. \"%s\" \"%s\""), *Definition->GetName(),
				*Definition->GetPathName()); // SandboxEngine.cpp:208
			continue;
		}
		Definition->Settings = PrefabTemplate->Settings; // +0x38 <- template +0xD0
		FileIntoFolders(Definition, Definition);
	}

	// prefab blueprints without a definition asset get a transient one
	TArray<UBlueprintGeneratedClass*> Blueprints;
	UObjectLibrary* BlueprintLibrary = UObjectLibrary::CreateLibrary(AActor::StaticClass(), true, false);
	BlueprintLibrary->LoadBlueprintsFromPath(PrefabsPath); // vtable +0x2F8
	BlueprintLibrary->GetObjects<UBlueprintGeneratedClass>(Blueprints); // 0x144794950
	for (UBlueprintGeneratedClass* BlueprintClass : Blueprints)
	{
		const FString ClassName = BlueprintClass->GetName();
		if (ClassName.Contains(TEXT("SKEL_")) || ClassName.Contains(TEXT("REINST_")) || DefinedBlueprints.Contains(BlueprintClass))
		{
			continue;
		}
		UObjectPrefabDefinition* Definition = NewObject<UObjectPrefabDefinition>(GetTransientPackage()); // 0x1412e75f0
		UPrefabComponent* PrefabTemplate = Cast<UPrefabComponent>(FindPrefabDefaultComponent(BlueprintClass, UPrefabComponent::StaticClass()));
		if (PrefabTemplate == nullptr)
		{
			// (details, title, message) on +0x4C8 (0x144737360); the details are the path name of a null object
			OnContentError.Broadcast(FString(TEXT("None")), TEXT("There was an issue loading the level editor asset"), TEXT("Failed to load Level Editor Asset"));
			UE_LOG(LogSandbox, Error, TEXT("Loading prefab raw Blueprint that doesnt have a PrefabComponent. \"%s\" \"%s\""), *BlueprintClass->GetName(),
				*BlueprintClass->GetPathName()); // SandboxEngine.cpp:271
			continue;
		}
		Definition->Blueprint = BlueprintClass;
		Definition->Settings = PrefabTemplate->Settings;
		FileIntoFolders(BlueprintClass, Definition);
	}
}

// slot 95 (NEW game virtual), 0x1447afd60
void USandboxEngine::BeginPlay()
{
	// (0x141388b90 is the inlined NewObject outer/name check)
	PrefabTypeManager = NewObject<UPrefabTypeManager>(this); // +0x160
	LODSystem = NewObject<UPrefabLODSystem>(this);           // +0x178
	LODSystem->SandboxEngine = this;                         // +0x88

	GamemodesManager = GetWorld()->GetSubsystem<UGamemodesManager>();          // 0x14473bb80
	SandboxProjectManager = GetWorld()->GetSubsystem<USandboxProjectManager>(); // 0x14473bd80

	// shipping also counts the started engines (0x14969206c), allocates a 0x168-byte native runtime at +0x378 (engine back pointer +0x160,
	// authority flag +0x159, world +0xF0) and a 1-byte helper at +0x250; objectMap / isAuthority / world carry that state here
	// (CODE_DEVIATIONS D-31419-SANDBOX-PIPELINE).

	// 0x144794cd0 on the game instance, or the global override instance (0x149d23ab0 / 0x149d23ab8)
	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();

	// shipping +0x258: the ULuauVM subsystem's native state (+0x5B8)
	ULuauVM* LuauVM = GetWorld()->GetSubsystem<ULuauVM>();
	(void)LuauVM;

	RegisterLuauBehaviorClasses(); // 0x1447c7170

	const FString MigrationsPath = FPaths::Combine(FPaths::ProjectContentDir() /* 0x1411234e0 */, TEXT("SandboxEngine"), TEXT("SandboxMigrations.json"));
	FString MigrationsJson(TEXT(""));
	if (!FFileHelper::LoadFileToString(MigrationsJson, *MigrationsPath)) // 0x1410f8670
	{
		UE_LOG(LogSandbox, Fatal, TEXT("Migrations failed to load, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:690
		return;
	}
	FMigrationHistoryFullState LoadedHistory;
	if (FJsonObjectConverter::JsonObjectStringToUStruct(MigrationsJson, &LoadedHistory, 0, 0)) // 0x1447950d0
	{
		MigrationHistory = MoveTemp(LoadedHistory); // +0x58
	}
	else
	{
		UE_LOG(LogSandbox, Fatal, TEXT("Migrations failed to parse, MigrationsLocation = \"%s\""), *MigrationsPath); // SandboxEngine.cpp:697
	}

	const FString PropertiesPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("SandboxEngine"), TEXT("PropertyMappings.json"));
	FString PropertiesJson(TEXT(""));
	if (!FFileHelper::LoadFileToString(PropertiesJson, *PropertiesPath))
	{
		UE_LOG(LogSandbox, Fatal, TEXT("Properties failed to load, PropertyMappings = \"%s\""), *PropertiesPath); // SandboxEngine.cpp:710
		return;
	}
	FPropertyMappings LoadedMappings;
	if (FJsonObjectConverter::JsonObjectStringToUStruct(PropertiesJson, &LoadedMappings, 0, 0)) // 0x1447952d0
	{
		PropertyMappings = MoveTemp(LoadedMappings); // +0xC0 (0x144731fc0)
	}
	else
	{
		UE_LOG(LogSandbox, Fatal, TEXT("Properties failed to parse, PropertyMappings = \"%s\""), *PropertiesPath); // SandboxEngine.cpp:717
	}

	UpdateMigrationState();  // 0x1447dcd70 TODO(ida31419 0x1447dcd70): the CL 31419 pass also rewrites PropertyMappings.json; this is the CL 22284 body
	LoadPrefabCollections(); // 0x1447cb450

	if (RootFolder == nullptr) // +0x180
	{
		bHasContentErrors = true; // +0x50
		return;
	}

	UUnrealLuaBridge* LuaBridge = GEngine->GetEngineSubsystem<UUnrealLuaBridge>(); // shipping +0x248
	(void)LuaBridge;
	UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem; // manager +0x58

	// shipping binds the prefab LOD refresh (0x1447d0410 -> UPrefabLODSystem 0x144775a70) twice to a NetVarSystem event (+0x88, AddUObject
	// 0x141f92b70); this tree keeps the CL 22284 60 Hz view-location timer below (D-31419-SANDBOX-PIPELINE).

	UGamemodesManager* Gamemodes = GetWorld()->GetSubsystem<UGamemodesManager>();
	UWorld* MyWorld = GetWorld();
	isAuthority = MyWorld == nullptr || MyWorld->GetNetMode() != NM_Client; // +0x430 (and runtime +0x159)
	SetupPrefabTypes();                  // 0x1447c7750
	Gamemodes->Init(this, NetVarSystem); // 0x1447646e0
	world = GetWorld();                  // (runtime +0xF0)
	bEngineStarted = true;               // +0x432

	// shipping registers two net event handlers on UNetEventsManager (0x14473bc00): "Request_Recompile_Script" (delegate vtable 0x14811d3c8)
	// and "Recompile_Script" (0x14811d430), with the CL 31419 event payload API; this tree keeps the CL 22284 server listener.
	UNetEventsManager* NetEvents = GetWorld()->GetSubsystem<UNetEventsManager>();
	NetEvents->AddServerListener(this, &USandboxEngine::HandleRecompileScript, FString(TEXT("Recompile_Script"))); // TODO(ida31419 unverified)

	// CL 22284 lambda 0x14471af90[22284]: the first player's view location drives the prefab LOD (60 Hz)
	FTimerDelegate LODDelegate = FTimerDelegate::CreateWeakLambda(this, [this]()
	{
		APlayerController* Controller = GetWorld() != nullptr ? GetWorld()->GetFirstPlayerController() : nullptr;
		if (Controller != nullptr && Controller->PlayerCameraManager != nullptr && LODSystem != nullptr)
		{
			LODSystem->UpdateViewLocation(Controller->PlayerCameraManager->GetCameraLocation());
		}
	});
	GetWorld()->GetTimerManager().SetTimer(RecompileTimerHandle, LODDelegate, 1.0f / 60.0f, true, -1.0f);
}

// slot 22, 0x1447afc30 -> 0x1447d6200, then UObject::BeginDestroy (0x1412e2940)
void USandboxEngine::BeginDestroy()
{
	// 0x1447d6200: the started-engine count is released, PrefabTypeManager cleared, the native runtime (+0x378) and the helper (+0x250) deleted,
	// and the level editor's ImGui textures (+0x2C0 / +0x270 maps) released; the timer and objectMap stand in for the runtime here.
	PrefabTypeManager = nullptr;
	if (UWorld* MyWorld = GetWorld())
	{
		MyWorld->GetTimerManager().ClearTimer(RecompileTimerHandle);
	}
	objectMap.Empty();
	Super::BeginDestroy();
}

TMap<FName, UClass*> USandboxEngine::LuauBehaviorClassesByName; // shipping 0x149581180[22284]
TMap<UClass*, FName> USandboxEngine::LuauBehaviorComponentNames; // shipping 0x149693010

// 0x1447c7170
void USandboxEngine::RegisterLuauBehaviorClasses()
{
	// 0x1412df040(&Objects, RF_ClassDefaultObject, true, 0) = the TObjectIterator<UClass> snapshot; null entries are skipped.
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		UObject* Default = Class->GetDefaultObject(); // ClassDefaultObject (+0x110), else 0x141239bd0
		ULuauBehavior* Behavior = Cast<ULuauBehavior>(Default);
		if (Behavior == nullptr)
		{
			continue;
		}
		Behavior->ComponentFName = FName(Behavior->ComponentName.Len(), *Behavior->ComponentName); // 0x141149ae0 -> CDO +0x378
		LuauBehaviorComponentNames.Add(Class, Behavior->ComponentFName); // 0x14124c220
		FLuauBehaviorNetworkedProperties& Entry = PrefabTypeManager->NetworkedPropertiesByComponent.FindOrAdd(Behavior->ComponentFName); // 0x14478e260
		Entry.SandboxEngine = this;
		Behavior->LuauSlot192_RegisterNetworkedProperties(Entry); // vtable +0x600
	}
}


// 0x1447dd8c0 (0x14472d020[22284]; log text "ValidatePrefabInvarients")
void USandboxEngine::ValidateUniquePrefabIDs()
{
	TMap<FName, TArray<UObjectPrefabDefinition*>> ById;
	for (UObjectPrefabDefinition* Definition : RawPrefabDefinitions) // +0x1D8
	{
		if (Definition == nullptr)
		{
			UE_LOG(LogSandbox, Error, TEXT("ValidatePrefabInvarients: RawPrefab nullptr.")); // SandboxEngine.cpp:315
			continue;
		}
		if (Definition->Settings == nullptr)
		{
			UE_LOG(LogSandbox, Error, TEXT("ValidatePrefabInvarients: RawPrefab->Settings nullptr. \"%s\" \"%s\""), *Definition->GetName(),
				*Definition->GetPathName()); // SandboxEngine.cpp:320
			continue;
		}
		ById.FindOrAdd(Definition->Settings->UniqueID).Add(Definition); // settings +0x8C
	}
	for (const TPair<FName, TArray<UObjectPrefabDefinition*>>& Pair : ById)
	{
		if (Pair.Value.Num() <= 1)
		{
			continue;
		}
		UE_LOG(LogSandbox, Error, TEXT("Prefab ID Conflict. Two or more prefabs share the same ID/Name")); // SandboxEngine.cpp:331
		for (int32 Index = 0; Index < Pair.Value.Num(); ++Index)
		{
			UE_LOG(LogSandbox, Error, TEXT("%i: %s"), Index, *Pair.Value[Index]->GetPathName()); // SandboxEngine.cpp:335
		}
		bHasContentErrors = true; // +0x50
	}
}

// 0x1447c7750 (0x144725100[22284])
void USandboxEngine::SetupPrefabTypes()
{
	if (bPrefabTypesSetUp) // +0x420
	{
		return;
	}
	bPrefabTypesSetUp = true;
	// PLUGIN(imgui): when the ImGui module is loaded shipping registers the level editor's folder icon (/Game/A2/LevelEditor/UI/T_FolderIcon_D,
	// "LE_Folder_ICON", +0x310) and below every definition's AssetTexture ("LE_Asset_" + UniqueID, +0x270); the vendor ImGui plugin is not staged.
	ValidateUniquePrefabIDs(); // 0x1447dd8c0

	for (UObjectPrefabDefinition* Definition : RawPrefabDefinitions) // +0x1D8
	{
		if (Definition == nullptr || Definition->Blueprint == nullptr || !Definition->Blueprint->IsChildOf(AActor::StaticClass()))
		{
			continue;
		}
		// the networked-property slot of the prefab's Luau blueprint component, by its CustomComponentName (+0x458)
		if (ULuauBlueprintComponent* LuauTemplate = Cast<ULuauBlueprintComponent>(FindPrefabDefaultComponent(Definition->Blueprint.Get(),
			ULuauBlueprintComponent::StaticClass())))
		{
			PrefabTypeManager->NetworkedPropertiesByComponent.FindOrAdd(FName(*LuauTemplate->CustomComponentName)); // +0x28 (0x14478e260)
		}
		// Shipping builds (and discards) messages for prefab blueprints without a UPrefabComponent (0x1447594e0, twice).
		prefabTypes.Add(Definition->Settings->UniqueID, Definition); // +0x1E8 (0x1410b75a0), key settings +0x8C
	}

	// Component templates need their class defaults before any prefab spawns.
	for (const TPair<FName, TObjectPtr<UObjectPrefabDefinition>>& Pair : prefabTypes)
	{
		if (Pair.Value == nullptr)
		{
			continue;
		}
		for (const TPair<FName, TSubclassOf<ULuauBehavior>>& Component : Pair.Value->Settings->prefabComponentsMap) // settings +0x38
		{
			UClass* ComponentClass = Component.Value.Get();
			if (ComponentClass != nullptr && ComponentClass->IsChildOf(ULuauBehavior::StaticClass()))
			{
				ComponentClass->GetDefaultObject(); // 0x141239bd0
			}
		}
	}
}

// 0x1447d66c0 (0x14472a980[22284])
AActor* USandboxEngine::SpawnPrefab(const FNetworkedObjectPrefabData& Data, const FNetVarRef& Ref, ULoadedGameMode* Gamemode)
{
	if (Data.bServerOnly && isAuthority) // +0x78 / +0x430
	{
		return nullptr;
	}
	const TObjectPtr<UObjectPrefabDefinition>* Definition = prefabTypes.Find(Data.PrefabType); // +0x1E8
	if (Definition == nullptr)
	{
		return nullptr;
	}
	// (shipping builds the path name of a Deprecated (settings +0x89) definition here and discards it)
	UClass* ActorClass = (*Definition)->Blueprint.Get(); // +0x30
	UWorld* MyWorld = GetWorld();
	if (MyWorld->bIsTearingDown || ActorClass == nullptr || !ActorClass->IsChildOf(AActor::StaticClass())) // World +0x13D bit 5
	{
		return nullptr;
	}

	FActorSpawnParameters Params; // 0x144016810
	Params.Name = FName(*Data.Name); // FName(Len, Data, FNAME_Add) 0x141149ae0
	Params.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested; // +0x33 = 3
	Params.Owner = Gamemode->AttachedSlot;           // +0x390
	Params.OverrideLevel = MyWorld->PersistentLevel; // World +0x30
	FVector Location = Data.Position;
	FRotator Rotation = Data.Rotation;
	if (!FMath::IsFinite(Location.X) || !FMath::IsFinite(Location.Y) || !FMath::IsFinite(Location.Z))
	{
		Location = FVector::ZeroVector; // 0x1495cc2e0
	}
	if (!FMath::IsFinite(Rotation.Pitch) || !FMath::IsFinite(Rotation.Yaw) || !FMath::IsFinite(Rotation.Roll))
	{
		Rotation = FRotator::ZeroRotator; // 0x1495cc3f8
	}
	AActor* Actor = MyWorld->SpawnActor(ActorClass, &Location, &Rotation, Params); // 0x143aabd40
	if (Actor == nullptr)
	{
		UE_LOG(LogSandbox, Error, TEXT("There was an error spawning the prefab, The actor was null")); // SandboxEngine.cpp:1189
		return nullptr;
	}
	if (Gamemode->AttachedSlot->bAllObjectsVisibleAtAllTimes) // slot +0x314
	{
		Actor->SetActorHiddenInGame(false); // vtable +0x360
	}
	Actor->AttachToActor(Gamemode->parentActor, FAttachmentTransformRules::KeepRelativeTransform); // 0x1434e8360 (+0x148), rules 0x149b21694
	UPrefabComponent* Prefab = Actor->FindComponentByClass<UPrefabComponent>(); // 0x1447395a0
	if (Prefab == nullptr)
	{
		UE_LOG(LogSandbox, Error, TEXT("An actor was insteated that didnt have ObjectPrefabComponent")); // SandboxEngine.cpp:1205
		Actor->Destroy(); // 0x1434eda20
		return nullptr;
	}
	ULuauScriptComponent* Script = Actor->FindComponentByClass<ULuauScriptComponent>(); // vtable +0x6F0

	for (UActorComponent* Component : Actor->GetComponents()) // OwnedComponents (+0x228, 0x14124be00)
	{
		if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Component))
		{
			Prefab->StaticMeshes.Add(Mesh); // +0xD8
		}
	}
	// shipping: Script->FolderLocation (+0xE8) = <Gamemode->ModuleFile (+0x2D0)->FullPath (+0x30)>/Scripts when the module file is set, without a
	// null check of the script component; this tree resolves scripts against the gamemode's ProjectFolder (D-31419-SANDBOX-PIPELINE).
	if (Script != nullptr && !Gamemode->ProjectFolder.IsEmpty())
	{
		Script->FolderLocation = FPaths::Combine(Gamemode->ProjectFolder, TEXT("Scripts"));
	}
	// shipping then sets the runner's callable (+0x100: lambda 0x1447b1da0 -> 0x1447acba0 with the prefab) and, below, its script message hook
	// (+0xB0: lambda 0x1447b9f00 with the prefab and the engine) and execution instance (+0xE0 weak <- Gamemode +0x60); not modelled here.

	Prefab->actor = Actor;                  // +0x260
	Prefab->prefabDefinition = *Definition; // +0xF0
	Prefab->RootRef = FNetVarRef(Ref);      // +0x218 (inlined FNetVarRef::operator=, 0x1446f1700 / 0x1446cca10)
	Prefab->Gamemode = Gamemode;            // +0x2B8
	Prefab->scriptComponent = Script;       // +0xF8

	TArray<ULuauBehavior*> Behaviors;
	Actor->GetComponents(Behaviors); // 0x142d8f800
	for (ULuauBehavior* Behavior : Behaviors)
	{
		Behavior->LuauSlot190_InitComponentName(); // vtable +0x5F0
	}
	for (ULuauBehavior* Behavior : Behaviors)
	{
		if (Behavior->ComponentName.IsEmpty())
		{
			// Components whose constructor sets no name (their ctors are not all reconstructed) use the name every one of them follows: the
			// class name without U and Component, lowerCamel (UScoreComponent "score", UBallSpawnerComponent "ballSpawner").
			FString Name = Behavior->GetClass()->GetName();
			Name.RemoveFromEnd(TEXT("_C"));
			Name.RemoveFromEnd(TEXT("Component"));
			if (Name.Len() > 0)
			{
				Name[0] = FChar::ToLower(Name[0]);
			}
			Behavior->ComponentName = Name;
		}
		Prefab->CComponentsIDTable.Add(Behavior->ComponentName, Behavior);              // +0x168 (key +0x368)
		Prefab->CComponentsNameTable.Add(Behavior->ComponentName.ToLower(), Behavior);  // +0x1B8 (0x1447b31f0)
	}
	Prefab->SetupBehaviors(this); // 0x144763430
	for (ULuauBehavior* Behavior : Behaviors)
	{
		Behavior->LuauSlot194_BindPrefab();                // vtable +0x610
		Behavior->LoadedGameMode = Gamemode;               // +0x440
		Behavior->ModuleSlot = Gamemode->AttachedSlot;     // +0x448
	}
	Prefab->ApplyData(Data); // 0x144766410
	// shipping copies the data's FPrefabComponentID (+0x10) to NetworkGUId (+0xC0); the idx is the decoded GUID string here
	FGuid::Parse(Data.Idx, Prefab->NetworkGUId.ID);

	objectMap.Add(Data.Idx, Prefab); // +0x380 (0x141850190); shipping also registers the prefab with the native runtime (0x14477da60)
	LODSystem->RegisterPrefab(Prefab); // 0x144775370
	if (Script != nullptr)
	{
		Script->LoadPrefabScripts(Prefab); // CL 22284 path (D-31419-SANDBOX-PIPELINE)
	}

	// "UPrefabComponent::OnChange" (0x144799f90, handler 0x14476dd60) on the prefab node, then once now with the decoded data; shipping also
	// subscribes "UPrefabComponent::OnMetadataChange" (handler 0x14476fe10) on the "__metadata" child (0x14473a600).
	if (Ref.Holder != nullptr && Ref.Holder->SubscriptionManager != nullptr)
	{
		Ref.Holder->SubscriptionManager->Subscribe(Ref, Prefab, &UPrefabComponent::OnPrefabDataChanged);
	}
	Prefab->OnPrefabDataChanged();

	Prefab->bSpawned = true;             // +0x208
	Gamemode->loadedPrefabs.Add(Prefab); // +0x2E0
	// shipping broadcasts the spawned prefab on +0x498 (a native multicast with no binder in this tree)
	return Actor;
}

// 0x1446efa50[22284] (body). TODO(ida31419 unverified): CL 22284 behaviour; the CL 31419 function takes an FPrefabComponentID.
void USandboxEngine::DespawnPrefab(const FString& Idx, ULoadedGameMode* Gamemode)
{
	const TObjectPtr<UPrefabComponent>* Found = objectMap.Find(Idx);
	if (Found == nullptr || *Found == nullptr)
	{
		return;
	}
	UPrefabComponent* Prefab = *Found;
	if (LODSystem != nullptr && Prefab->LODIndex >= 0 && Prefab->LODIndex < LODSystem->RegisteredPrefabs.Num())
	{
		LODSystem->RegisteredPrefabs[Prefab->LODIndex] = nullptr; // the entry stays (indices are stable), its prefab is cleared
		Prefab->LODIndex = INDEX_NONE;
	}
	if (Gamemode != nullptr)
	{
		Gamemode->loadedPrefabs.Remove(Prefab);
	}
	objectMap.Remove(Idx);
	Prefab->DespawnPrefab();
}

// "Recompile_Script" (0x144710ff0[22284]). TODO(ida31419 unverified): CL 22284 behaviour.
void USandboxEngine::HandleRecompileScript()
{
	for (const TPair<FString, TObjectPtr<UPrefabComponent>>& Pair : objectMap)
	{
		UPrefabComponent* Prefab = Pair.Value;
		if (Prefab == nullptr || Prefab->scriptComponent == nullptr)
		{
			continue;
		}
		Prefab->scriptComponent->UnloadScripts();
		Prefab->scriptComponent->LoadPrefabScripts(Prefab);
		if (Prefab->PrefabState == 3)
		{
			Prefab->scriptComponent->BindExternalReferences(Prefab);
			Prefab->scriptComponent->CallScriptFunction("BeginPlay");
		}
	}
}
