#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WalkerTypes.h"
#include "WalkerUrlLibrary.generated.h"

UCLASS()
class WALKERSDKUNREAL_API UWalkerUrlLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "Walker")
    static FString WalletReadScope();

    UFUNCTION(BlueprintPure, Category = "Walker")
    static FString WalletSpendScope();

    UFUNCTION(BlueprintPure, Category = "Walker")
    static TArray<FString> DefaultWalletScopes();

    UFUNCTION(BlueprintPure, Category = "Walker", meta = (AutoCreateRefTerm = "Scopes"))
    static FString CreateWalkerHostedConnectUrl(
        const FString& BaseUrl,
        const FString& ClientId,
        const FString& ExternalUserId,
        const FString& RedirectUri,
        const TArray<FString>& Scopes);

    UFUNCTION(BlueprintCallable, Category = "Walker")
    static void OpenWalkerUrl(const FString& Url);

    UFUNCTION(BlueprintPure, Category = "Walker")
    static FWalkerConnectCallback ParseWalkerConnectCallbackUrl(const FString& CallbackUrl);
};
