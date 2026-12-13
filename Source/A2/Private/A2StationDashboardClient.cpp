// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14549a9a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14549ae00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14549b980); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454a64f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454acbf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ad000); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b04e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b5660); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454bc640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454bc700); re-reconstruct from the 31419 binary
// NOTE: done: FDashboardApiRequest ctor 0x1454a64f0[22284] (+ completion lambda 0x14549b980[22284]), LogResponse 0x1454c79b0,
// NOTE:   A2StationDashboardClient::LoginWithKey 0x1454b5660[22284] (+ lambda 0x14549a9a0[22284]), GetUserRoles 0x1454b04e0[22284] (+ lambda 0x14549ae00[22284]),
// NOTE:   GStationDashboardStationId 0x1495DF980[22284], LogA2StationDashboard 0x149d7c1c8.
// NOTE: left: other client endpoints used by UA2StationDashboardSubsystem timers (0x1454AD000[22284], 0x1454ACBF0[22284], server event 0x1454BC640[22284]/0x1454BC700[22284]).
// NOTE: the two LogResponse verbose toggles (bytes 0x149d7c285 / 0x149d7c286) are never written in shipping (zero .bss, no refs), so false.
// NOTE: all string/data addresses resolved with pedis (the IDA decomp in scratchpad\bin2\ida\b2.c had rip-relative targets 0x10 low).
#include "A2StationDashboardClient.h"
#include "HttpModule.h"

DEFINE_LOG_CATEGORY(LogA2StationDashboard);

FString GStationDashboardStationId;

namespace
{
	// 0x149d7c285 / 0x149d7c286 (names are reconstructed; only read by LogResponse)
	bool bLogDashboardResponseStatus = false;
	bool bLogDashboardSuccessResponseBody = false;
}

// 0x1454a64f0[22284]
FDashboardApiRequest::FDashboardApiRequest(const FString& Path, const FString& Verb, FOnDashboardApiResponse OnSuccess, FOnDashboardApiResponse OnFailure)
{
	Request = FHttpModule::Get().CreateRequest();

	Request->SetURL(StationDashboardConstants::GetDashboardApiUrl() + Path);
	Request->SetVerb(Verb);
	Request->SetHeader(TEXT("User-Agent"), TEXT("X-UnrealEngine-Agent"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->SetHeader(TEXT("Accepts"), TEXT("application/json"));
	Request->SetHeader(TEXT("x-api-key"), StationDashboardConstants::GetDashboardApiKey());

	// lambda 0x14549b980[22284] (captures this, but does not use it)
	Request->OnProcessRequestComplete().BindLambda(
		[this, OnSuccess = MoveTemp(OnSuccess), OnFailure = MoveTemp(OnFailure)](FHttpRequestPtr InRequest, FHttpResponsePtr InResponse, bool bConnectedSuccessfully)
		{
			if (bConnectedSuccessfully)
			{
				OnSuccess.ExecuteIfBound(InResponse);
			}
			else
			{
				OnFailure.ExecuteIfBound(InResponse);
			}
			LogResponse(InRequest, InResponse);
		});
}

// 0x1454c79b0
void FDashboardApiRequest::LogResponse(const FHttpRequestPtr& Request, const FHttpResponsePtr& Response)
{
	if (!Response.IsValid())
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Null/Non-success response for request: \n%s"), *Request->GetURL());
		return;
	}

	const int32 ResponseCode = Response->GetResponseCode();
	if (bLogDashboardResponseStatus)
	{
		UE_LOG(LogA2StationDashboard, Log, TEXT("Dashboard response success. Status Code: %i, %s"), ResponseCode, *Response->GetURL());
	}

	const FString Content = Response->GetContentAsString();
	if (Response->GetResponseCode() != 200)
	{
		UE_LOG(LogA2StationDashboard, Error, TEXT("Non-success response for request: \n%s\n%s"), *Request->GetURL(), *Content);
	}
	else if (bLogDashboardSuccessResponseBody)
	{
		UE_LOG(LogA2StationDashboard, Log, TEXT("Success response for request: \n%s\n%s"), *Request->GetURL(), *Content);
	}
}

namespace A2StationDashboardClient
{
	// 0x1454b5660[22284]
	void LoginWithKey(const FString& Key, FOnLoginWithKeyResponse Callback)
	{
		// lambda 0x14549a9a0[22284]; the same delegate is passed as both the success and the failure handler
		const FOnDashboardApiResponse ResponseHandler = FOnDashboardApiResponse::CreateLambda(
			[Callback = MoveTemp(Callback)](FHttpResponsePtr Response)
			{
				FLoginServerResponse LoginResponse;
				if (ParseDashboardResponse(Response, LoginResponse))
				{
					Callback.ExecuteIfBound(LoginResponse);
				}
			});

		FDashboardApiRequest ApiRequest(FString(TEXT("/users/log_in_with_key")), FString(TEXT("POST")), ResponseHandler, ResponseHandler);
		ApiRequest.Request->SetHeader(TEXT("x-api-key"), Key);
		ApiRequest.Request->ProcessRequest();
	}

	// 0x1454b04e0[22284]
	void GetUserRoles(const FString& UserId, FOnGetUserRolesResponse Callback)
	{
		if (GStationDashboardStationId == TEXT(""))
		{
			UE_LOG(LogA2StationDashboard, Warning, TEXT("Station ID not set, can't get user roles"));
			return;
		}

		// lambda 0x14549ae00[22284]
		const FOnDashboardApiResponse ResponseHandler = FOnDashboardApiResponse::CreateLambda(
			[Callback = MoveTemp(Callback)](FHttpResponsePtr Response)
			{
				FRolesResponse RolesResponse;
				if (ParseDashboardResponse(Response, RolesResponse))
				{
					Callback.ExecuteIfBound(RolesResponse.roles);
				}
			});

		const FString Path = FString(TEXT("/stations/")) + GStationDashboardStationId + FString(TEXT("/users/")) + UserId + FString(TEXT("/roles"));
		FDashboardApiRequest ApiRequest(Path, FString(TEXT("GET")), ResponseHandler, ResponseHandler);
		ApiRequest.Request->ProcessRequest();
	}
}
