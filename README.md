# Walker SDK Unreal

Unreal Engine runtime plugin for partner games that integrate with Walker wallet credits.

Walker turns movement into wellness credits:

```text
1 step = 1 credit
```

The official Walker mobile app syncs activity and maintains the trusted wallet. Unreal games use this SDK to connect a game account to a Walker player, read the connected wallet balance, list ledger transactions, and spend explicit credit amounts for game-defined actions.

## Current Status

This is a source plugin scaffold for Unreal Engine 5 projects. It is intentionally small and mirrors the production partner API used by `Walker-sdk-js`.

Implemented:

- Hosted Walker consent URL creation.
- Browser/deep-link launch helper.
- Hosted callback parsing.
- Partner wallet balance reads.
- Partner wallet transaction listing.
- Partner credit spends with idempotency keys.
- Optional direct player-auth connection helper for local development or games that already have a Walker bearer token.

Not included:

- Step or activity upload.
- Screen Time or Family Controls policy.
- Partner app self-enrollment.
- Any secret-bearing server-to-server API.

## Install

Copy this repository into your Unreal project:

```text
YourGame/
  Plugins/
    WalkerSdkUnreal/
      WalkerSdkUnreal.uplugin
      Source/
```

Regenerate project files, then enable the plugin in Unreal.

For C++ game modules, add the plugin to your dependency list when using Walker types directly:

```csharp
PublicDependencyModuleNames.AddRange(new[] { "WalkerSdkUnreal" });
```

## Hosted Connect Flow

Production games should use hosted Walker consent. Register the exact redirect URL for your game in Walker admin, then open a connect URL from Unreal.

Blueprint flow:

1. Call `Create Walker Hosted Connect URL`.
2. Call `Open Walker URL`.
3. Receive your redirect URL through your platform-specific deep-link handler.
4. Call `Parse Walker Connect Callback URL`.
5. Store `Connection Token` securely for the local player profile.
6. Create `Walker Client` with the token and call wallet methods.

C++ example:

```cpp
const TArray<FString> Scopes = { UWalkerUrlLibrary::WalletReadScope(), UWalkerUrlLibrary::WalletSpendScope() };
const FString ConnectUrl = UWalkerUrlLibrary::CreateWalkerHostedConnectUrl(
    TEXT("https://walker-xl5k.onrender.com"),
    TEXT("wpk_partner_client_id"),
    TEXT("unreal-player-123"),
    TEXT("mygame://walker/callback"),
    Scopes);

UWalkerUrlLibrary::OpenWalkerUrl(ConnectUrl);
```

Walker redirects to your registered callback with:

```text
walker_connection_token
walker_connection_id
external_user_id
scopes
```

## Runtime Client

Create a client with the hosted callback token:

```cpp
UWalkerClient* Walker = UWalkerClient::CreateWalkerClient(
    this,
    TEXT("https://walker-xl5k.onrender.com"),
    ConnectionToken);
```

Read the balance:

```cpp
FWalkerBalanceCallback Callback;
Callback.BindDynamic(this, &UMyObject::OnWalkerBalance);
Walker->GetBalance(Callback);
```

Spend credits for an explicit game event:

```cpp
FWalkerSpendRequest Request;
Request.Amount = 250;
Request.Reason = TEXT("unit_unlock");
Request.ExternalReference = TEXT("unit:scout");
Request.IdempotencyKey = TEXT("unreal-player-123:unit:scout:v1");
Request.Metadata.Add(TEXT("description"), TEXT("Scout unit unlock"));

FWalkerSpendCallback Callback;
Callback.BindDynamic(this, &UMyObject::OnWalkerSpend);
Walker->SpendCredits(Request, Callback);
```

Always generate stable idempotency keys for spend actions. Replaying the same key for the same spend returns the existing transaction instead of deducting credits twice.

## Blueprint Notes

The SDK exposes Blueprint structs for all core responses. `FWalkerApiResult` is returned with every callback:

- `bSuccess`
- `StatusCode`
- `ErrorMessage`
- `DetailJson`

Transaction metadata is returned as raw JSON in `MetadataJson` because Walker metadata can contain arbitrary JSON values. Spend requests support simple string metadata through `Metadata`, plus an optional `MetadataJson` object for advanced callers.

## Local Development

Use a local Walker API if you are running the backend with Docker:

```text
http://localhost:8000
```

`ConnectPartnerUser` can create a connection directly when the Walker API is running with `DEV_AUTH_ENABLED=true` and you provide `DevPlayerEmail`. Production games should prefer hosted consent unless they already have a Walker user bearer token.

## Product Guardrails

- Credits are wellness incentives, not money.
- Do not use words like buying, selling, trading, transferring, cashing out, or converting unless the product actually implements that behavior.
- Do not submit steps from Unreal.
- Do not infer wallet movement from activity events. Use `ListTransactions` and the current balance.
- Keep game-specific spending rules inside the game before calling `SpendCredits`.

