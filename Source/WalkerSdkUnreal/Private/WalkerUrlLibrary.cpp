#include "WalkerUrlLibrary.h"

#include "GenericPlatform/GenericPlatformHttp.h"
#include "HAL/PlatformProcess.h"

namespace
{
FString NormalizeBaseUrl(FString BaseUrl)
{
    BaseUrl.TrimStartAndEndInline();
    while (BaseUrl.EndsWith(TEXT("/")))
    {
        BaseUrl.LeftChopInline(1);
    }
    return BaseUrl.IsEmpty() ? TEXT("https://walker-xl5k.onrender.com") : BaseUrl;
}

TMap<FString, FString> ParseQueryString(const FString& Url)
{
    TMap<FString, FString> Query;

    FString QueryAndFragment;
    if (!Url.Split(TEXT("?"), nullptr, &QueryAndFragment))
    {
        return Query;
    }

    FString QueryString;
    QueryAndFragment.Split(TEXT("#"), &QueryString, nullptr);
    if (QueryString.IsEmpty())
    {
        QueryString = QueryAndFragment;
    }

    TArray<FString> Pairs;
    QueryString.ParseIntoArray(Pairs, TEXT("&"), true);
    for (const FString& Pair : Pairs)
    {
        FString Key;
        FString Value;
        if (Pair.Split(TEXT("="), &Key, &Value))
        {
            Query.Add(
                FGenericPlatformHttp::UrlDecode(Key),
                FGenericPlatformHttp::UrlDecode(Value));
        }
    }

    return Query;
}

TArray<FString> SplitScopes(const FString& ScopesValue)
{
    TArray<FString> Scopes;
    ScopesValue.ParseIntoArray(Scopes, TEXT(","), true);
    for (FString& Scope : Scopes)
    {
        Scope.TrimStartAndEndInline();
    }
    return Scopes;
}
}

FString UWalkerUrlLibrary::WalletReadScope()
{
    return TEXT("wallet:read");
}

FString UWalkerUrlLibrary::WalletSpendScope()
{
    return TEXT("wallet:spend");
}

TArray<FString> UWalkerUrlLibrary::DefaultWalletScopes()
{
    return { WalletReadScope(), WalletSpendScope() };
}

FString UWalkerUrlLibrary::CreateWalkerHostedConnectUrl(
    const FString& BaseUrl,
    const FString& ClientId,
    const FString& ExternalUserId,
    const FString& RedirectUri,
    const TArray<FString>& Scopes)
{
    const TArray<FString> EffectiveScopes = Scopes.IsEmpty() ? DefaultWalletScopes() : Scopes;
    const FString ScopeValue = FString::Join(EffectiveScopes, TEXT(","));

    FString Url = NormalizeBaseUrl(BaseUrl) + TEXT("/connect?");
    Url += TEXT("client_id=") + FGenericPlatformHttp::UrlEncode(ClientId);
    Url += TEXT("&external_user_id=") + FGenericPlatformHttp::UrlEncode(ExternalUserId);

    if (!RedirectUri.IsEmpty())
    {
        Url += TEXT("&redirect_uri=") + FGenericPlatformHttp::UrlEncode(RedirectUri);
    }

    Url += TEXT("&scopes=") + FGenericPlatformHttp::UrlEncode(ScopeValue);
    return Url;
}

void UWalkerUrlLibrary::OpenWalkerUrl(const FString& Url)
{
    FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
}

FWalkerConnectCallback UWalkerUrlLibrary::ParseWalkerConnectCallbackUrl(const FString& CallbackUrl)
{
    const TMap<FString, FString> Query = ParseQueryString(CallbackUrl);

    FWalkerConnectCallback Callback;
    if (const FString* Token = Query.Find(TEXT("walker_connection_token")))
    {
        Callback.ConnectionToken = *Token;
        Callback.bHasConnectionToken = !Callback.ConnectionToken.IsEmpty();
    }
    if (const FString* ConnectionId = Query.Find(TEXT("walker_connection_id")))
    {
        Callback.ConnectionId = *ConnectionId;
    }
    if (const FString* ExternalUserId = Query.Find(TEXT("external_user_id")))
    {
        Callback.ExternalUserId = *ExternalUserId;
    }
    if (const FString* Scopes = Query.Find(TEXT("scopes")))
    {
        Callback.Scopes = SplitScopes(*Scopes);
    }

    return Callback;
}

