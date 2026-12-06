# Workwarrior and WebWarrior: comparative review and findings

**Prepared:** 2026-12-06
**Audience:** Warrior's creator
**Purpose:** Capture the current evidence and the highest-value structural work suggested by reviewing Workwarrior, WebWarrior and the initial Warrior synthesis.

## Executive synthesis

Workwarrior and WebWarrior already cover much of the same personal-work domain through very different persistence contracts. Workwarrior is an integration layer around Taskwarrior, Timewarrior, JRNL and hledger, with profile-aware CLI and service workflows. Its value includes preserving established tools and their files. WebWarrior is a browser-native local application with service modules over IndexedDB, profile selection in browser storage, import/export, and a broader interactive cross-service UI. It can operate without a server connection, but its database and service-worker cache solve different problems: local record persistence and application delivery respectively.

The strongest common ground is the domain model and user workflow, not a shared storage engine. Both already use Taskwarrior-compatible UUIDs for tasks. They diverge most sharply for journal, interval, transaction and list identity, as well as history, deletion and profile scope. That gap is the main obstacle to portable references and reliable local reconciliation. Warrior can provide a durable app-level model and identity layer while each product keeps its appropriate storage adapter; Workwarrior can continue passing native commands and formats through to the tools underneath.

The highest-priority work is to define portable identity and reference semantics, make import/export repeatable and identity-preserving, and give local reconciliation explicit change history, conflict presentation, deletion handling and recovery. The first useful vertical slice is journal entries: it exercises WebWarrior's local numeric keys, Workwarrior's JRNL text preservation, collision-prone timestamp locators, edit/delete behavior, and provenance in one manageable domain.

## Evidence and scope

This review uses the local Workwarrior source at `14b9f7d` and WebWarrior at `4e29d54`, plus the initial Warrior source scan and three CSV-backed landscape sets on the Warrior branch `docs/warrior-foundations` (commit `d973910`). It also uses the current Workwarrior project handoff and WebWarrior documentation. This is a focused architecture and data-path review, not a complete line-by-line audit or a live data migration test. No implementation tests were run for this review.

The Workwarrior checkout has unrelated uncommitted development-sync and TUI-lab work, including modifications under `dev/` and `labs/`. Those changes are not included in the released `14b9f7d` baseline and are excluded from capability claims here. WebWarrior's checkout was clean at `4e29d54` when reviewed.

## Workwarrior: current strengths and design constraints

Workwarrior presents a coherent `ww` command context around multiple independent tools. Profile context selects each tool's data and configuration; services wrap common operations while native passthrough commands preserve access to the underlying programs. The codebase includes task, time, journal and ledger functionality, cross-profile views, export and backup commands, a local browser UI, a terminal UI, community capture, and Stream-related event and projection workflows. The command surface also includes issue integration, routines, scheduling, search and recommendations. Its architecture therefore contributes both direct tool integration and practical patterns for profile isolation and command composition.

The key design constraint is that Workwarrior should not be required to rewrite native data just to participate in a Warrior-level identity or exchange system. Taskwarrior already supplies stable UUIDs and Workwarrior uses them in cross-references. JRNL remains text, with Workwarrior scanning entries using `date_slug` values at minute resolution; those are useful locators but can collide. The current evidence did not establish stable portable identity for Timewarrior intervals or hledger transactions. A profile name/path is also not yet established as a permanent identity across rename, copy, restore and machine movement.

Workwarrior's community feature is a concrete relational example. Community entries retain a snapshot and a `source_ref`; task references use Taskwarrior UUIDs, while journal references use profile plus the date-derived slug. This shows the value of explicit relations and captured provenance, while also showing why a local locator is not necessarily a portable entity key.

The October–November GitHub sync hardening is merged, but the product handoff says live Bugwarrior import and linked GitHub sync were not qualified in the latest environment. The merged behavior keeps one-way Bugwarrior import separate from opt-in linked sync, propagates partial failures without advancing the successful baseline, and retains last-write-wins conflict behavior. These provider-sync lessons should inform retry and conflict design, but remote GitHub sync is separate from the proposed local-only experience.

### Workwarrior findings to carry forward

- Preserve native tool ownership and format contracts; put Warrior identity/provenance alongside or around native records where needed.
- Model profile identity separately from profile labels and paths before relating records across replicas.
- Treat `date_slug` and current TimeWarrior/hledger references as locators until stronger identity evidence exists.
- Keep export, backup, restore and interoperability as core product capabilities, not administrative afterthoughts.
- Distinguish Stream event identity and event history from durable entity identity and a complete record state.
- Reconcile working-tree experiments, current source and deployed/released behavior before making claims about maturity.

## WebWarrior: current strengths and design constraints

WebWarrior is a static browser application with domain services, a cross-service UI and local browser persistence. Its CSP sets `connect-src 'none'`; the app's data operations are local, and the service worker caches application assets for offline use. Profiles are registered and selected in `localStorage`; each named profile maps to its own IndexedDB database. This is a useful independent browser implementation of tasks, time intervals, journals, ledgers and lists, with additional services for attributes, questions, community, search, export, visualization, recommendations, Warrior summaries, Stream, and a Works Bridge.

Task records use UUID keys. Time intervals, journal entries, ledger transactions and lists use IndexedDB auto-incrementing numeric keys; account records use names. These keys identify rows inside a particular browser database but do not identify the same logical record across origins, profiles, browser copies or imports. Community data is stored in a separate IndexedDB database and also uses local numeric IDs. Community references currently combine profile names with task UUIDs or local numeric IDs.

WebWarrior's Workwarrior folder importer is useful evidence for a local bridge: the user picks a directory, and the app reads task, Timewarrior, JRNL and hledger files into a browser profile. Tasks retain their source UUID and therefore overwrite by key when imported again. The importer does not preserve or derive stable IDs for imported time intervals, journal entries or ledger transactions. It calls `putMany` into auto-increment stores, so repeat import of unchanged source data can create additional rows in those stores. This is a code-path finding; it has not been validated with a disposable fixture. Export capabilities include JSON, CSV, Markdown and hledger-format output, but a complete identity-preserving round trip with the folder importer is not established.

WebWarrior's Stream service stores an append-oriented log in the browser's Origin Private File System and derives views and samples from events. The interception wrapper records an event before calling the underlying service, and logging errors are best effort so they do not block the service call. Its default event records frequently carry operation names, object locators or field-name summaries rather than complete before/after values. Thus the current WebWarrior Stream is useful for activity signals, projections and provenance experiments, but it is not yet a reliable replay source for reconstructing every domain record. Logging before the mutation also means a failed mutation may still have an event; a failed log may leave a successful mutation without one.

One documentation gap is visible: `docs/service-contract.md` and `docs/architecture-journey.md` describe parts of the service tree and capabilities as planned or parked, while the current source tree already contains working service modules and UI sections for several of them (including lists, community, export, questions, search, attributes, visualization and Stream). The code is the stronger evidence for present implementation; the docs and landscape register should be reconciled before using them as a complete release map.

### WebWarrior findings to carry forward

- Origin isolation is expected browser behavior: IndexedDB on two domains is two separate stores. A service worker does not bridge them.
- Offline-capable delivery is not the same as portable data, backup, identity or sync.
- Replace local auto-increment keys as cross-replica references with app-level IDs while retaining local database keys as implementation details during migration.
- Make imports idempotent using stable IDs and explicit source mappings; display unmatched or ambiguous rows instead of silently duplicating or guessing.
- Preserve deletes and edits in a history or equivalent reconciliation record if another offline copy may later reintroduce older state.
- Document whether Stream is a derived activity log, an authoritative change journal, or a combination by event class; currently the code supports the former more clearly than the latter.

## Cross-product comparison

| Concern | Workwarrior | WebWarrior | Warrior opportunity |
|---|---|---|---|
| Runtime | CLI and services wrap installed tools; also local browser and TUI surfaces | Static application runs in browser JavaScript | Share domain contracts and behaviors across adapters and interfaces |
| Task identity | Native Taskwarrior UUID | UUID key generated by WebWarrior | Preserve the task UUID where its namespace and profile provenance are clear |
| Non-task identity | Native IDs and cross-tool identifiers not yet fully mapped; JRNL uses minute slug | Auto-increment ID for interval, journal, ledger and list rows | Portable Warrior entity IDs with native-reference mappings |
| Primary persistence | Native Taskwarrior, Timewarrior, JRNL and hledger data, plus profile/config and SQLite features | Profile-local IndexedDB; Stream log uses OPFS | Storage adapters preserve native and browser-local strengths |
| Profile scope | Profile names, directories, registries and tool configuration | Browser-local profile names and databases, scoped by origin | Separate logical profile identity from name, origin and replica |
| History | Native tool history plus Workwarrior Stream events/projections | Stream event/activity log and mutable IndexedDB state | Define what history guarantees each mutation and how state can be restored |
| Local transfer | Native files, backup/export and browser UI/import surfaces | Folder import and several export formats | Versioned, repeatable, inspectable local exchange package |
| Reconciliation | Provider sync includes known last-write-wins behavior; local cross-copy reconciliation not established | No cross-origin profile sync established | Offline change exchange, conflict review, tombstones and undo |
| Shared workflows | CLI commands, services, browser UI, profile tools and integrations | Browser terminal-inspired UI and service modules | Conformance fixtures for task/journal/time/ledger semantics |

## Priority improvement slate

### P0 — Establish an identity and reference model

Specify distinct identity domains: logical profile, entity, event, actor, source/native record, replica and relation. Reuse a native key when it is stable and semantically appropriate; otherwise assign Warrior identity without silently altering native file formats. Keep native IDs and locators as mappings. Define migration for existing records, including uncertain legacy journal matching, duplicate candidates and profile rename/restore. New records and imported records must receive the same durable identity behavior.

### P0 — Make local transfer repeatable and recoverable

Define a versioned local exchange package that carries stable entity IDs, profile/source context, schema version, record values, relations, deletion markers and enough revision/history metadata for reconciliation. Import must be idempotent, previewable, safe to retry and able to report partial failures. Export and restore must retain identity. Do not equate a browser folder permission with sync semantics: transport moves bytes; the package and reconciliation rules determine correctness.

### P0 — Specify offline reconciliation and conflict handling

Track what each replica has seen and what changed locally. Merge independent fields where semantics are safe; identify concurrent edits at the relevant field or operation boundary; preserve delete markers until expected replicas can observe them; and present unresolved conflicts with source and before/after context. Provide a dry-run review, deferred conflicts, undo/recovery path and clear result summary. Keep local sync explicit and user-visible, with a prominent action and a separate permission/connection state for any chosen local transport.

### P1 — Build a shared domain conformance suite

Define canonical examples and edge cases for tasks, journal entries, annotations, intervals, ledgers, lists and cross-service relations. Run those examples against Workwarrior adapters and WebWarrior services, while allowing each implementation to map to its own storage. Include identity preservation, precision, deleted records, retries, duplicate imports and relationship round trips. Shared semantics and fixtures are a higher-leverage early asset than sharing code prematurely.

### P1 — Clarify history guarantees and Stream boundaries

For each event type, specify whether it is an activity signal, audit record, replayable change or snapshot. A replayable history needs stable event identity, causal/order rules, actor and replica context, complete values or deterministic patches, schema evolution, and behavior on failed mutations. Compare these needs with Workwarrior Stream v1 and WebWarrior Stream before adopting or extending either. Stream concepts such as actor/object separation, extensible context, corrections and projections are useful inputs, not an already selected Warrior standard.

### P1 — Reconcile source documentation and live capability inventories

Update WebWarrior's architecture and service contract docs to match implemented modules, mark historical roadmap text, and record evidence for each capability. Reconcile Workwarrior backlog cards with current implementation and the current release/test baseline. Keep current source, local WIP, merged source and live qualification distinct in the landscape CSVs.

## Recommended first vertical slice: journal portability

Use one named journal and a disposable fixture to define creation, edit, annotation, archive, delete, import, repeat import and external-file edit behavior. Assign a Warrior identity to new entries while leaving JRNL's native text unchanged; map old entries with an explicit confidence/review result. Export the same entry from Workwarrior and WebWarrior, import on a second replica, edit different fields offline, reconcile, delete on one side, and recover from a pre-merge snapshot. The slice is complete when identifiers and relations survive repeated import/export, ambiguous legacy matches require review, concurrent edits remain visible, deletions do not resurrect, and both native JRNL and WebWarrior can still represent the resulting state.

## Evidence gaps and next scans

- Inventory actual Timewarrior and hledger record formats and stable or stable-enough locators from real fixtures; establish what can be mapped without rewriting source files.
- Audit Workwarrior profile creation, rename, backup, restore and resource moves for stable logical identity and mapping preservation.
- Inspect every WebWarrior importer and export path, including hidden metadata, list/community data, schema upgrades and generated formats; add a disposable repeat-import fixture to verify the duplicate behavior.
- Map Stream producers, failure ordering, event ID collisions, payload completeness, replay consumers and schema migration in both products.
- Compare installed CLI/runtime behavior, current tests and deployment pins with repository claims before making release readiness statements.

## References

- [Initial Warrior foundations and identity analysis](2026-12-06-warrior-foundations.md)
- [Evidence index and landscape sheet sets](INDEX.md)
- [Workwarrior landscape CSVs](../../landscape/workwarrior/README.md)
- [WebWarrior landscape CSVs](../../landscape/webwarrior/README.md)
- [Warrior synthesis CSVs](../../landscape/warrior/README.md)
- Workwarrior: `babbworks/workwarrior` at `14b9f7d`, especially `bin/ww`, `lib/journal_scanner.py`, `services/community/`, `dev/schemas/stream-event-v1.md`, `dev/schemas/actors-v1.md`, `dev/docs/modular-journals.md`, and `dev/tasks/`.
- WebWarrior: `babbworks/WebWarrior` at `4e29d54`, especially `storage/db.js`, `storage/profiles.js`, `storage/import.js`, `services/export/`, `services/stream/`, `services/community/`, `docs/service-contract.md`, `docs/architecture-journey.md`, `index.html` and `sw.js`.
- Workwarrior handoff: `~/machine-flows/files/project-coordination/projects/workwarrior-mach-recent.md`.
