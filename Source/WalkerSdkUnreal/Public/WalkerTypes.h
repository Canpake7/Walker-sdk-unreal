#pragma once

#include "CoreMinimal.h"
#include "WalkerTypes.generated.h"

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerApiResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    bool bSuccess = false;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 StatusCode = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ErrorMessage;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString DetailJson;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerPlayerAuth
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString WalkerBearerToken;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString DevPlayerEmail;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString DevPlayerName;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerPartnerConnection
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString Id;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PartnerAppId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PlayerId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ExternalUserId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionToken;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    TArray<FString> Scopes;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString CreatedAt;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerBalance
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PartnerAppId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ExternalUserId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PlayerId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 CreditBalance = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 TotalCreditsEarned = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 TotalCreditsSpent = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 TotalSteps = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 TotalActiveCalories = 0;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerTransaction
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString Id;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 Amount = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString TransactionType;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString Reason;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ExternalReference;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PartnerAppId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString PartnerConnectionId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString IdempotencyKey;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString MetadataJson;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString CreatedAt;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerTransactions
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 CreditBalance = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    TArray<FWalkerTransaction> Transactions;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerSpendRequest
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    int32 Amount = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString Reason;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString ExternalReference;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString IdempotencyKey;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    TMap<FString, FString> Metadata;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString MetadataJson;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Walker")
    FString ConnectionToken;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerSpendResponse
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FWalkerTransaction Transaction;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    int32 CreditBalance = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    bool bIdempotentReplay = false;
};

USTRUCT(BlueprintType)
struct WALKERSDKUNREAL_API FWalkerConnectCallback
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    bool bHasConnectionToken = false;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionToken;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ConnectionId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    FString ExternalUserId;

    UPROPERTY(BlueprintReadOnly, Category = "Walker")
    TArray<FString> Scopes;
};

DECLARE_DYNAMIC_DELEGATE_TwoParams(FWalkerConnectionCallback, FWalkerApiResult, Result, FWalkerPartnerConnection, Connection);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FWalkerBalanceCallback, FWalkerApiResult, Result, FWalkerBalance, Balance);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FWalkerTransactionsCallback, FWalkerApiResult, Result, FWalkerTransactions, Transactions);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FWalkerSpendCallback, FWalkerApiResult, Result, FWalkerSpendResponse, Spend);

