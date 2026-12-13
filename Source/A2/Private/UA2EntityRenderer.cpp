// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 3 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done (bin0 #3, Theo-approved): SetEntity 0x14341cd20 (out-of-line `mov [rcx+0xA8], rdx`), called by AA2PlayerProxy::Tick.
// NOTE: no UFUNCTIONs. ctor/virtuals not reviewed yet.
#include "UA2EntityRenderer.h"

// 0x14341cd20
void UA2EntityRenderer::SetEntity(UA2Entity* InEntity)
{
	entity = InEntity;
}

