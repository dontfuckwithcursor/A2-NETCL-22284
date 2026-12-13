// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145382d50): owned function CHANGED since CL 22284 (0x14532f200); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547d120): cited-game function CHANGED since CL 22284 (0x1453ef720); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: RequestTexture 0x14547d120: shipping returns a TFuture fulfilled by the HTTP completion (functor vtable 0x14a5be1a0[22284]) that decodes
// NOTE:   the image; here the same flow delivers to callbacks. LoadedTextureTime records when each URL was loaded.
#include "UNetVarImageLoaderCache.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "ImageUtils.h"
#include "Engine/Texture2D.h"

void UNetVarImageLoaderCache::RequestTexture(const FString& URL, TFunction<void(UTexture*)> Callback)
{
	if (const TObjectPtr<UTexture>* Loaded = LoadedTextures.Find(URL)) // +0x30
	{
		Callback(Loaded->Get());
		return;
	}
	if (TArray<TFunction<void(UTexture*)>>* Waiting = PendingRequests.Find(URL))
	{
		Waiting->Add(MoveTemp(Callback)); // a download is already running
		return;
	}
	PendingRequests.Add(URL).Add(MoveTemp(Callback));
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest(); // vtable +0x40
	Request->SetURL(URL);
	Request->SetVerb(TEXT("GET"));
	Request->SetHeader(TEXT("User-Agent"), TEXT("X-UnrealEngine-Agent"));
	TWeakObjectPtr<UNetVarImageLoaderCache> WeakThis(this);
	Request->OnProcessRequestComplete().BindLambda([WeakThis, URL](FHttpRequestPtr, FHttpResponsePtr Response, bool bSucceeded)
	{
		UNetVarImageLoaderCache* Self = WeakThis.Get();
		if (Self == nullptr)
		{
			return;
		}
		UTexture* Texture = nullptr;
		if (bSucceeded && Response.IsValid() && EHttpResponseCodes::IsOk(Response->GetResponseCode()))
		{
			Texture = FImageUtils::ImportBufferAsTexture2D(Response->GetContent());
		}
		if (Texture != nullptr)
		{
			Self->LoadedTextures.Add(URL, Texture);
			Self->LoadedTextureTime.Add(URL, FDateTime::UtcNow());
		}
		TArray<TFunction<void(UTexture*)>> Waiting;
		Self->PendingRequests.RemoveAndCopyValue(URL, Waiting);
		for (TFunction<void(UTexture*)>& Callback : Waiting)
		{
			Callback(Texture);
		}
	});
	Request->ProcessRequest(); // vtable +0xD0
}
