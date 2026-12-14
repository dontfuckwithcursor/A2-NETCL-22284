#include "Modules/ModuleManager.h"
#include "AxLevelTransform.h"
#include "Engine/LevelStreaming.h"
#include "Streaming/LevelStreamingDelegates.h"

// CODE_DEVIATIONS D-31419-AXLEVELTRANSFORM: shipping's engine calls AAxLevelTransform (0x14367a670) from the streaming level right
// before UWorld::AddToWorld; the stock engine's nearest hook is OnLevelBeginMakingVisible, which fires inside AddToWorld before
// the level transform is applied.
class FA2EngineForkModule : public FDefaultModuleImpl
{
	FDelegateHandle Handle;

	virtual void StartupModule() override
	{
		Handle = FLevelStreamingDelegates::OnLevelBeginMakingVisible.AddLambda([](UWorld*, const ULevelStreaming* LevelStreaming, ULevel*)
		{
			if (LevelStreaming)
			{
				AAxLevelTransform::OnLevelAboutToBeAdded(const_cast<ULevelStreaming*>(LevelStreaming));
			}
		});
	}

	virtual void ShutdownModule() override
	{
		FLevelStreamingDelegates::OnLevelBeginMakingVisible.Remove(Handle);
	}
};

IMPLEMENT_MODULE(FA2EngineForkModule, A2EngineFork);
