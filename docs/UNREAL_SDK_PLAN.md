# Walker Unreal SDK Plan

## Goal

Support Unreal Engine partner games that use a connected Walker credit balance for game-defined wellness incentives. The SDK should let a game connect a Walker player, display the current balance, show ledger history when needed, and deduct explicit credit chunks for gameplay actions.

Credits are not money. The SDK must avoid exchange, transfer, cash-out, trading, or stored-value framing.

## API Contract

The Unreal SDK follows the same partner API contract as `Walker-sdk-js`:

- Hosted consent starts at `/connect`.
- Hosted consent returns a `wct_...` connection token to the game's registered redirect URL.
- Partner wallet calls use `Authorization: Bearer <connection_token>`.
- Balance reads call `GET /v1/partner/wallet/balance`.
- Transaction history calls `GET /v1/partner/wallet/transactions?limit=...`.
- Spends call `POST /v1/partner/wallet/spend`.
- Spend calls require a caller-supplied `idempotency_key`.

The SDK does not call activity endpoints. The Walker iOS app remains the trusted activity producer.

## Unreal Connectivity

Unreal's runtime HTTP stack is available through the `HTTP` module and is suitable for game clients, dedicated servers, and editor play sessions. The SDK is implemented as a runtime plugin with no editor-only dependency.

The public surface is Blueprint-friendly:

- `UWalkerUrlLibrary` creates hosted connect URLs, opens URLs, and parses callback URLs.
- `UWalkerClient` wraps Walker API calls.
- `FWalkerApiResult` carries success, status code, readable error text, and raw detail JSON.
- Response structs use Unreal-native `FString`, `int32`, `TArray`, and `TMap`.

Callbacks use dynamic delegates so both Blueprint and C++ callers can consume the same async methods.

## RTS Integration Guidance

Use Walker credits as a connected wellness balance, not as an authoritative game economy by itself.

Recommended production flow for an online RTS:

1. Game client opens hosted Walker consent.
2. Game client receives and parses the Walker callback token.
3. If the game has an account backend, the client sends the token to that backend over HTTPS and the backend stores it against the game account.
4. The game backend or authoritative dedicated server decides whether an RTS action should spend credits.
5. The spender calls Walker with a stable idempotency key such as `gameUserId:actionType:entityId:seasonOrVersion`.
6. The game grants the unit, match entry, cosmetic, or other entitlement only after Walker spend success or idempotent replay success.

For local or prototype-only games, the Unreal client can call Walker directly. Do not treat locally cached balance or local save data as proof of a spend in competitive multiplayer.

## Token And Storage Notes

Connection tokens authorize wallet reads and spends for granted scopes. The SDK accepts and uses tokens but does not implement platform secure storage because Unreal projects vary across desktop, mobile, and console targets.

Integrators should choose storage based on platform:

- Account backend storage for online games.
- Platform secure storage for client-only games where available.
- Short-lived in-memory storage for prototypes.

Do not store partner client secrets in the Unreal client. Partner app creation and secret rotation belong in Walker admin.

## Current Implementation Scope

Implemented now:

- Runtime plugin scaffold.
- Hosted connect URL creation.
- External URL launch helper.
- Callback query parsing.
- Partner connection helper for development or bearer-token flows.
- Balance read.
- Transaction listing.
- Spend call with idempotency.
- Structured response mapping and API error handling.

Deferred:

- Secure token storage abstractions per platform.
- Unreal async Blueprint node classes with latent pins.
- Automated Unreal build matrix.
- Sample game UI widgets.
- Server-specific wrappers for a future game backend SDK.

