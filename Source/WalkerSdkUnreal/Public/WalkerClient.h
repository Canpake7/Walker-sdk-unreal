#pragma once

#include "CoreMinimal.h"
#include "WalkerTypes.h"
#include "UObject/Object.h"
#include "WalkerClient.generated.h"

class FJsonObject;

UCLASS(BlueprintType)
class WALKERSDKUNREAL_API UWalkerClient : public UObject
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Walker", meta = (WorldContext = "WorldContextObject"))
    static UWalkerClient* CreateWalkerClient(UObject* WorldContextObject, const FString& BaseUrl = FString(), const FString& ConnectionToken = FString());

    UFUNCTION(BlueprintCallable, Category = "Walker")
    void Initialize(const FString& BaseUrl = FString(), const FString& ConnectionToken = FString());

    UFUNCTION(BlueprintCallable, Category = "Walker")
    void SetConnectionToken(const FString& NewConnectionToken);

    UFUNCTION(BlueprintPure, Category = "Walker")
    FString GetConnectionToken() const;

    UFUNCTION(BlueprintPure, Category = "Walker")
    FString GetBaseUrl() const;

    UFUNCTION(BlueprintCallable, Category = "Walker", meta = (AutoCreateRefTerm = "Scopes"))
    void ConnectPartnerUser(const FString& ClientId, const FString& ExternalUserId, const TArray<FString>& Scopes, const FWalkerPlayerAuth& PlayerAuth, FWalkerConnectionCallback Callback);

    UFUNCTION(BlueprintCallable, Category = "Walker")
    void GetBalance(FWalkerBalanceCallback Callback, const FString& OverrideConnectionToken = FString());

    UFUNCTION(BlueprintCallable, Category = "Walker")
    void ListTransactions(FWalkerTransactionsCallback Callback, int32 Limit = 50, const FString& OverrideConnectionToken = FString());

    UFUNCTION(BlueprintCallable, Category = "Walker")
    void SpendCredits(const FWalkerSpendRequest& SpendRequest, FWalkerSpendCallback Callback);

private:
    using FWalkerJsonCallback = TFunction<void(FWalkerApiResult Result, TSharedPtr<FJsonObject> JsonObject)>;

    FString BaseUrl = TEXT("https://walker-xl5k.onrender.com");
    FString ConnectionToken;
    int32 ActiveRequestCount = 0;
    bool bRootedForRequests = false;

    void SendJsonRequest(const FString& Method, const FString& Path, TSharedPtr<FJsonObject> Body, const TMap<FString, FString>& Headers, FWalkerJsonCallback Completion);
    TMap<FString, FString> BuildConnectionHeaders(const FString& OverrideConnectionToken, FWalkerApiResult& OutError) const;
    void RetainForRequest();
    void ReleaseForRequest();

    static FString NormalizeBaseUrl(const FString& InBaseUrl);
    static FWalkerApiResult MakeValidationError(const FString& Message);
};
