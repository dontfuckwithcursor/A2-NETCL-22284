// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done. UA2GameUserSettings has no native UFUNCTIONs and overrides no virtuals (only the dtor differs from
// NOTE:   UGameUserSettings). Ctor is inlined in InternalConstructor 0x14531c500 (forwards the FObjectInitializer).
// NOTE: finding: decomp/virtuals for this class shows UGameUserSettings' ctor/vtable (wrong resolution).
#include "UA2GameUserSettings.h"

UA2GameUserSettings::UA2GameUserSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SpectatorOverlayUrl = TEXT("http://127.0.0.1:5420/ui");
	SpectatorUseCustomUIDir = false;
	ReplayFileSaveInterval = 0.0333000011742115f;
	EnableLods = false;
	EnableVoip = true;
	DefaultCameraId = TEXT("anotheraxiom.freecam");
	bRecordOnStartup = false;
	MaximumReplayDuration = 600.f;
}
