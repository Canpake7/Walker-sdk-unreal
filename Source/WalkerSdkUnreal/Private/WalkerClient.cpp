#include "WalkerClient.h"

#include "Dom/JsonObject.h"
#include "Http.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UObject/Package.h"

namespace
{
FString JsonToString(const TSharedPtr<FJsonObject>& JsonObject)
{
    if (!JsonObject.IsValid())
    {
        return FString();
    }

    FString Output;
    const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
    FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);
    return Output;
}

FString JsonValueToString(const TSharedPtr<FJsonValue>& Value)
{
    if (!Value.IsValid() || Value->IsNull())
    {
        return FString();
    }

    FString Output;
    const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
    FJsonSerializer::Serialize(Value.ToSharedRef(), TEXT(""), Writer);
    return Output;
}

bool ParseJsonObject(const FString& Text, TSharedPtr<FJsonObject>& OutJsonObject)
{
    const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Text);
    return FJsonSerializer::Deserialize(Reader, OutJsonObject) && OutJsonObject.IsValid();
}

FString GetStringField(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    if (!JsonObject.IsValid())
    {
        return FString();
    }

    FString Value;
    JsonObject->TryGetStringField(FieldName, Value);
    return Value;
}

int32 GetIntField(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    if (!JsonObject.IsValid())
    {
        return 0;
    }

    int32 Value = 0;
    JsonObject->TryGetNumberField(FieldName, Value);
    return Value;
}

bool GetBoolField(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    if (!JsonObject.IsValid())
    {
        return false;
    }

    bool Value = false;
    JsonObject->TryGetBoolField(FieldName, Value);
    return Value;
}

TArray<FString> GetStringArrayField(const TSharedPtr<FJsonObject>& JsonObject, const FString& FieldName)
{
    TArray<FString> Values;
    if (!JsonObject.IsValid())
    {
        return Values;
    }

    const TArray<TSharedPtr<FJsonValue>>* RawValues = nullptr;
    if (JsonObject->TryGetArrayField(FieldName, RawValues))
    {
        for (const TSharedPtr<FJsonValue>& RawValue : *RawValues)
        {
            FString Value;
            if (RawValue.IsValid() && RawValue->TryGetString(Value))
            {
                Values.Add(Value);
            }
        }
    }

    return Values;
}

FWalkerTransaction MapTransaction(const TSharedPtr<FJsonObject>& JsonObject)
{
    FWalkerTransaction Transaction;
    Transaction.Id = GetStringField(JsonObject, TEXT("id"));
    Transaction.Amount = GetIntField(JsonObject, TEXT("amount"));
    Transaction.TransactionType = GetStringField(JsonObject, TEXT("transaction_type"));
    Transaction.Reason = GetStringField(JsonObject, TEXT("reason"));
    Transaction.ExternalReference = GetStringField(JsonObject, TEXT("external_reference"));
    Transaction.PartnerAppId = GetStringField(JsonObject, TEXT("partner_app_id"));
    Transaction.PartnerConnectionId = GetStringField(JsonObject, TEXT("partner_connection_id"));
    Transaction.IdempotencyKey = GetStringField(JsonObject, TEXT("idempotency_key"));
    Transaction.CreatedAt = GetStringField(JsonObject, TEXT("created_at"));

    const TSharedPtr<FJsonObject>* Metadata = nullptr;
    if (JsonObject.IsValid() && JsonObject->TryGetObjectField(TEXT("transaction_metadata"), Metadata))
    {
        Transaction.MetadataJson = JsonToString(*Metadata);
    }

    return Transaction;
}

FWalkerPartnerConnection MapConnection(const TSharedPtr<FJsonObject>& JsonObject)
{
    FWalkerPartnerConnection Connection;
    Connection.Id = GetStringField(JsonObject, TEXT("id"));
    Connection.PartnerAppId = GetStringField(JsonObject, TEXT("partner_app_id"));
    Connection.PlayerId = GetStringField(JsonObject, TEXT("player_id"));
    Connection.ExternalUserId = GetStringField(JsonObject, TEXT("external_user_id"));
    Connection.ConnectionToken = GetStringField(JsonObject, TEXT("connection_token"));
    Connection.Scopes = GetStringArrayField(JsonObject, TEXT("scopes"));
    Connection.CreatedAt = GetStringField(JsonObject, TEXT("created_at"));
    return Connection;
}

FWalkerBalance MapBalance(const TSharedPtr<FJsonObject>& JsonObject)
{
    FWalkerBalance Balance;
    Balance.ConnectionId = GetStringField(JsonObject, TEXT("connection_id"));
    Balance.PartnerAppId = GetStringField(JsonObject, TEXT("partner_app_id"));
    Balance.ExternalUserId = GetStringField(JsonObject, TEXT("external_user_id"));
    Balance.PlayerId = GetStringField(JsonObject, TEXT("player_id"));
    Balance.CreditBalance = GetIntField(JsonObject, TEXT("credit_balance"));
    Balance.TotalCreditsEarned = GetIntField(JsonObject, TEXT("total_credits_earned"));
    Balance.TotalCreditsSpent = GetIntField(JsonObject, TEXT("total_credits_spent"));
    Balance.TotalSteps = GetIntField(JsonObject, TEXT("total_steps"));
    Balance.TotalActiveCalories = GetIntField(JsonObject, TEXT("total_active_calories"));
    return Balance;
}

TSharedPtr<FJsonObject> BuildMetadataObject(const FWalkerSpendRequest& SpendRequest)
{
    TSharedPtr<FJsonObject> Metadata = MakeShared<FJsonObject>();
    if (!SpendRequest.MetadataJson.IsEmpty())
    {
        TSharedPtr<FJsonObject> ParsedMetadata;
        if (ParseJsonObject(SpendRequest.MetadataJson, ParsedMetadata))
        {
            Metadata = ParsedMetadata;
        }
    }

    for (const TPair<FString, FString>& Pair : SpendRequest.Metadata)
    {
        Metadata->SetStringField(Pair.Key, Pair.Value);
    }

    return Metadata;
}

FWalkerApiResult ResultFromErrorPayload(int32 StatusCode, const TSharedPtr<FJsonObject>& JsonObject)
{
    FWalkerApiResult Result;
    Result.bSuccess = false;
    Result.StatusCode = StatusCode;
    Result.DetailJson = JsonToString(JsonObject);

    if (JsonObject.IsValid())
    {
        FString Detail;
        if (JsonObject->TryGetStringField(TEXT("detail"), Detail))
        {
            Result.ErrorMessage = Detail;
        }
        else
        {
            const TSharedPtr<FJsonValue> DetailValue = JsonObject->TryGetField(TEXT("detail"));
            Result.ErrorMessage = DetailValue.IsValid() ? JsonValueToString(DetailValue) : FString::Printf(TEXT("Walker API request failed with status %d."), StatusCode);
        }
    }
    else
    {
        Result.ErrorMessage = FString::Printf(TEXT("Walker API request failed with status %d."), StatusCode);
    }

    return Result;
}
}

UWalkerClient* UWalkerClient::CreateWalkerClient(UObject* WorldContextObject, const FString& BaseUrl, const FString& ConnectionToken)
{
    UObject* Outer = WorldContextObject ? WorldContextObject : GetTransientPackage();
    UWalkerClient* Client = NewObject<UWalkerClient>(Outer);
    Client->Initialize(BaseUrl, ConnectionToken);
    return Client;
}

void UWalkerClient::Initialize(const FString& InBaseUrl, const FString& InConnectionToken)
{
    BaseUrl = NormalizeBaseUrl(InBaseUrl);
    ConnectionToken = InConnectionToken;
}

void UWalkerClient::SetConnectionToken(const FString& NewConnectionToken)
{
    ConnectionToken = NewConnectionToken;
}

FString UWalkerClient::GetConnectionToken() const
{
    return ConnectionToken;
}

FString UWalkerClient::GetBaseUrl() const
{
    return BaseUrl;
}

void UWalkerClient::ConnectPartnerUser(
    const FString& ClientId,
    const FString& ExternalUserId,
    const TArray<FString>& Scopes,
    const FWalkerPlayerAuth& PlayerAuth,
    FWalkerConnectionCallback Callback)
{
    TMap<FString, FString> Headers;
    if (!PlayerAuth.WalkerBearerToken.IsEmpty())
    {
        Headers.Add(TEXT("Authorization"), FString::Printf(TEXT("Bearer %s"), *PlayerAuth.WalkerBearerToken));
    }
    else if (!PlayerAuth.DevPlayerEmail.IsEmpty())
    {
        Headers.Add(TEXT("X-Player-Email"), PlayerAuth.DevPlayerEmail);
        if (!PlayerAuth.DevPlayerName.IsEmpty())
        {
            Headers.Add(TEXT("X-Player-Name"), PlayerAuth.DevPlayerName);
        }
    }
    else
    {
        Callback.ExecuteIfBound(MakeValidationError(TEXT("Missing Walker player auth. Provide WalkerBearerToken or DevPlayerEmail.")), FWalkerPartnerConnection());
        return;
    }

    TSharedPtr<FJsonObject> Body = MakeShared<FJsonObject>();
    Body->SetStringField(TEXT("client_id"), ClientId);
    Body->SetStringField(TEXT("external_user_id"), ExternalUserId);

    TArray<TSharedPtr<FJsonValue>> ScopeValues;
    TArray<FString> EffectiveScopes = Scopes;
    if (EffectiveScopes.IsEmpty())
    {
        EffectiveScopes.Add(TEXT("wallet:read"));
        EffectiveScopes.Add(TEXT("wallet:spend"));
    }
    for (const FString& Scope : EffectiveScopes)
    {
        ScopeValues.Add(MakeShared<FJsonValueString>(Scope));
    }
    Body->SetArrayField(TEXT("scopes"), ScopeValues);

    SendJsonRequest(TEXT("POST"), TEXT("/v1/partner/connections"), Body, Headers, [Callback](FWalkerApiResult Result, TSharedPtr<FJsonObject> JsonObject)
    {
        Callback.ExecuteIfBound(Result, Result.bSuccess ? MapConnection(JsonObject) : FWalkerPartnerConnection());
    });
}

void UWalkerClient::GetBalance(FWalkerBalanceCallback Callback, const FString& OverrideConnectionToken)
{
    FWalkerApiResult Error;
    const TMap<FString, FString> Headers = BuildConnectionHeaders(OverrideConnectionToken, Error);
    if (!Error.bSuccess && !Error.ErrorMessage.IsEmpty())
    {
        Callback.ExecuteIfBound(Error, FWalkerBalance());
        return;
    }

    SendJsonRequest(TEXT("GET"), TEXT("/v1/partner/wallet/balance"), nullptr, Headers, [Callback](FWalkerApiResult Result, TSharedPtr<FJsonObject> JsonObject)
    {
        Callback.ExecuteIfBound(Result, Result.bSuccess ? MapBalance(JsonObject) : FWalkerBalance());
    });
}

void UWalkerClient::ListTransactions(FWalkerTransactionsCallback Callback, int32 Limit, const FString& OverrideConnectionToken)
{
    FWalkerApiResult Error;
    const TMap<FString, FString> Headers = BuildConnectionHeaders(OverrideConnectionToken, Error);
    if (!Error.bSuccess && !Error.ErrorMessage.IsEmpty())
    {
        Callback.ExecuteIfBound(Error, FWalkerTransactions());
        return;
    }

    const int32 ClampedLimit = FMath::Clamp(Limit, 1, 200);
    const FString Path = FString::Printf(TEXT("/v1/partner/wallet/transactions?limit=%d"), ClampedLimit);
    SendJsonRequest(TEXT("GET"), Path, nullptr, Headers, [Callback](FWalkerApiResult Result, TSharedPtr<FJsonObject> JsonObject)
    {
        FWalkerTransactions Transactions;
        if (Result.bSuccess && JsonObject.IsValid())
        {
            Transactions.ConnectionId = GetStringField(JsonObject, TEXT("connection_id"));
            Transactions.CreditBalance = GetIntField(JsonObject, TEXT("credit_balance"));

            const TArray<TSharedPtr<FJsonValue>>* RawTransactions = nullptr;
            if (JsonObject->TryGetArrayField(TEXT("transactions"), RawTransactions))
            {
                for (const TSharedPtr<FJsonValue>& RawTransaction : *RawTransactions)
                {
                    const TSharedPtr<FJsonObject>* TransactionObject = nullptr;
                    if (RawTransaction.IsValid() && RawTransaction->TryGetObject(TransactionObject))
                    {
                        Transactions.Transactions.Add(MapTransaction(*TransactionObject));
                    }
                }
            }
        }
        Callback.ExecuteIfBound(Result, Transactions);
    });
}

void UWalkerClient::SpendCredits(const FWalkerSpendRequest& SpendRequest, FWalkerSpendCallback Callback)
{
    FWalkerApiResult Error;
    const TMap<FString, FString> Headers = BuildConnectionHeaders(SpendRequest.ConnectionToken, Error);
    if (!Error.bSuccess && !Error.ErrorMessage.IsEmpty())
    {
        Callback.ExecuteIfBound(Error, FWalkerSpendResponse());
        return;
    }

    if (SpendRequest.Amount <= 0)
    {
        Callback.ExecuteIfBound(MakeValidationError(TEXT("Spend amount must be greater than zero.")), FWalkerSpendResponse());
        return;
    }
    if (SpendRequest.Reason.IsEmpty())
    {
        Callback.ExecuteIfBound(MakeValidationError(TEXT("Spend reason is required.")), FWalkerSpendResponse());
        return;
    }
    if (SpendRequest.IdempotencyKey.IsEmpty())
    {
        Callback.ExecuteIfBound(MakeValidationError(TEXT("Spend idempotency key is required.")), FWalkerSpendResponse());
        return;
    }

    TSharedPtr<FJsonObject> Body = MakeShared<FJsonObject>();
    Body->SetNumberField(TEXT("amount"), SpendRequest.Amount);
    Body->SetStringField(TEXT("reason"), SpendRequest.Reason);
    if (SpendRequest.ExternalReference.IsEmpty())
    {
        Body->SetField(TEXT("external_reference"), MakeShared<FJsonValueNull>());
    }
    else
    {
        Body->SetStringField(TEXT("external_reference"), SpendRequest.ExternalReference);
    }
    Body->SetStringField(TEXT("idempotency_key"), SpendRequest.IdempotencyKey);
    Body->SetObjectField(TEXT("metadata"), BuildMetadataObject(SpendRequest));

    SendJsonRequest(TEXT("POST"), TEXT("/v1/partner/wallet/spend"), Body, Headers, [Callback](FWalkerApiResult Result, TSharedPtr<FJsonObject> JsonObject)
    {
        FWalkerSpendResponse Spend;
        if (Result.bSuccess && JsonObject.IsValid())
        {
            Spend.ConnectionId = GetStringField(JsonObject, TEXT("connection_id"));
            Spend.CreditBalance = GetIntField(JsonObject, TEXT("credit_balance"));
            Spend.bIdempotentReplay = GetBoolField(JsonObject, TEXT("idempotent_replay"));

            const TSharedPtr<FJsonObject>* TransactionObject = nullptr;
            if (JsonObject->TryGetObjectField(TEXT("transaction"), TransactionObject))
            {
                Spend.Transaction = MapTransaction(*TransactionObject);
            }
        }
        Callback.ExecuteIfBound(Result, Spend);
    });
}

void UWalkerClient::SendJsonRequest(
    const FString& Method,
    const FString& Path,
    TSharedPtr<FJsonObject> Body,
    const TMap<FString, FString>& Headers,
    FWalkerJsonCallback Completion)
{
    RetainForRequest();

    const TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(BaseUrl + Path);
    Request->SetVerb(Method);
    Request->SetHeader(TEXT("Accept"), TEXT("application/json"));

    for (const TPair<FString, FString>& Header : Headers)
    {
        Request->SetHeader(Header.Key, Header.Value);
    }

    if (Body.IsValid())
    {
        Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
        Request->SetContentAsString(JsonToString(Body));
    }

    TWeakObjectPtr<UWalkerClient> WeakThis(this);
    Request->OnProcessRequestComplete().BindLambda([WeakThis, Completion](FHttpRequestPtr, FHttpResponsePtr Response, bool bConnectedSuccessfully)
    {
        UWalkerClient* Client = WeakThis.Get();
        if (!Client)
        {
            return;
        }

        FWalkerApiResult Result;
        TSharedPtr<FJsonObject> JsonObject;

        const int32 StatusCode = Response.IsValid() ? Response->GetResponseCode() : 0;
        const FString ResponseText = Response.IsValid() ? Response->GetContentAsString() : FString();
        if (!ResponseText.IsEmpty())
        {
            ParseJsonObject(ResponseText, JsonObject);
        }

        if (!bConnectedSuccessfully || !Response.IsValid())
        {
            Result.bSuccess = false;
            Result.StatusCode = StatusCode;
            Result.ErrorMessage = TEXT("Unable to reach the Walker API.");
        }
        else if (EHttpResponseCodes::IsOk(StatusCode))
        {
            Result.bSuccess = true;
            Result.StatusCode = StatusCode;
        }
        else
        {
            Result = ResultFromErrorPayload(StatusCode, JsonObject);
        }

        Completion(Result, JsonObject);
        Client->ReleaseForRequest();
    });

    if (!Request->ProcessRequest())
    {
        FWalkerApiResult Result;
        Result.bSuccess = false;
        Result.StatusCode = 0;
        Result.ErrorMessage = TEXT("Unable to start the Walker API request.");
        Completion(Result, nullptr);
        ReleaseForRequest();
    }
}

TMap<FString, FString> UWalkerClient::BuildConnectionHeaders(const FString& OverrideConnectionToken, FWalkerApiResult& OutError) const
{
    const FString Token = OverrideConnectionToken.IsEmpty() ? ConnectionToken : OverrideConnectionToken;
    if (Token.IsEmpty())
    {
        OutError = MakeValidationError(TEXT("Missing Walker connection token."));
        return {};
    }

    OutError.bSuccess = true;
    OutError.StatusCode = 0;
    return { { TEXT("Authorization"), FString::Printf(TEXT("Bearer %s"), *Token) } };
}

void UWalkerClient::RetainForRequest()
{
    if (ActiveRequestCount == 0 && !IsRooted())
    {
        AddToRoot();
        bRootedForRequests = true;
    }
    ++ActiveRequestCount;
}

void UWalkerClient::ReleaseForRequest()
{
    ActiveRequestCount = FMath::Max(0, ActiveRequestCount - 1);
    if (ActiveRequestCount == 0 && bRootedForRequests)
    {
        bRootedForRequests = false;
        RemoveFromRoot();
    }
}

FString UWalkerClient::NormalizeBaseUrl(const FString& InBaseUrl)
{
    FString Normalized = InBaseUrl;
    Normalized.TrimStartAndEndInline();
    while (Normalized.EndsWith(TEXT("/")))
    {
        Normalized.LeftChopInline(1);
    }
    return Normalized.IsEmpty() ? TEXT("https://walker-xl5k.onrender.com") : Normalized;
}

FWalkerApiResult UWalkerClient::MakeValidationError(const FString& Message)
{
    FWalkerApiResult Result;
    Result.bSuccess = false;
    Result.StatusCode = 0;
    Result.ErrorMessage = Message;
    return Result;
}
