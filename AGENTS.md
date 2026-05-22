# Walker SDK Unreal Context

Unreal Engine SDK for partner games that integrate with Walker wallet credits.

## Purpose

- Create and open hosted Walker connect URLs.
- Parse hosted connect callback URLs.
- Read a connected Walker wallet balance.
- List wallet transactions from the ledger.
- Spend explicit credit amounts with idempotency.

Never submit steps or activity events. The Walker iOS app is the trusted activity source. Game-specific rules for earning access, unlocking units, matches, cosmetics, or other RTS mechanics belong in the Unreal game before it calls `SpendCredits`.

Credits are wellness incentives, not money. Avoid financial, crypto, stored-value, trading, exchange, transfer, or cash-out language in SDK docs, examples, and Blueprint labels.

## API

- Default backend: `https://walker-xl5k.onrender.com`
- Local backend: `http://localhost:8000`
- Partner client IDs: `wpk_...`
- Partner connection tokens: `wct_...`
- Hosted consent: `https://walker-xl5k.onrender.com/connect?client_id=wpk_...&external_user_id=...&redirect_uri=...`
- Allowed scopes: `wallet:read` and `wallet:spend`

## Unreal Shape

- Runtime plugin module: `WalkerSdkUnreal`
- Blueprint-friendly client: `UWalkerClient`
- URL helpers: `UWalkerUrlLibrary`
- HTTP stack: Unreal `HTTP` and `Json` modules.

Keep the SDK engine-version tolerant. Avoid editor-only dependencies in the runtime module.

## Development

This repository is a source plugin. Copy or add it under an Unreal project's `Plugins/WalkerSdkUnreal` directory, regenerate project files, and build the game target.

If Unreal Engine is not installed in the current environment, validate with repository smoke checks and a syntax review. Final validation still requires compiling the plugin in an Unreal project.
