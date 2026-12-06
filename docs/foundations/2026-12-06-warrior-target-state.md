# Warrior: target-state product and architecture overview

**Prepared:** 2026-12-06
**Audience:** Warrior's creator
**Purpose:** Describe the successful, fully built Warrior as a coherent local-first personal work suite, grounded in the capabilities and lessons already present in Workwarrior and WebWarrior.

## The product in one view

Warrior is a personal work environment that helps one person understand, plan, record and review the work of their life. Tasks, time, journal, money, projects, routines, research and supporting lists live in a connected workspace. The system preserves both the practical details of individual tools and the relationships between them: a task can lead to a work interval, an interval can inform a ledger entry, a journal entry can explain a decision, and a project can bring those records into a coherent view.

Warrior works on the user's own devices, with or without internet access. It is useful without an account, hosted database or cloud service. Data remains inspectable, portable and under the user's control. The same underlying concepts are available through command line, TUI, desktop, browser, Android and iOS interfaces. Each interface feels native to its environment while sharing compatible records, actions and history.

Workwarrior and WebWarrior supply proven starting points for this system. Workwarrior demonstrates how a consistent interface can coordinate mature native tools without replacing their formats. WebWarrior demonstrates a complete local browser workspace with service-based domain logic, offline delivery, browser storage and cross-service interaction. Warrior carries forward the strongest parts of both and gives them a common identity, data exchange and application model.

## 1. One personal workspace, many useful forms

A Warrior workspace connects the user's operational records rather than flattening them into one generic list. Tasks express intended work and dependency. Time intervals express effort and context. Journal entries hold observations, decisions and daily memory. Ledgers hold transactions and balances. Projects, routines, questions, lists and attributes supply organization and repeatable workflows. Cross-service relations explain how records affect one another.

The workspace supports multiple profiles or contexts—such as work, personal and client work—without confusing their records or identities. A profile is a logical workspace with its own policies and resources. Its display name can change; its identity does not. Profiles can be grouped for summary views while still keeping sensitive domains separate when desired.

The landing experience answers three connected questions: what needs attention, what is happening across the user's work, and what has changed since their last review. Search, command entry and navigation make details reachable without imposing a single workflow on every user.

## 2. A shared domain model with faithful adapters

Warrior defines stable domain concepts and service contracts for tasks, intervals, journals, ledgers, lists, profiles, projects and relations. Interfaces call those contracts; storage adapters translate them into the local representation that best serves each platform. The user receives consistent lifecycle semantics and portable links without requiring every platform to store bytes the same way.

A record has a durable Warrior entity ID that survives edits, renames, exports, copies and profile movement. Where an underlying tool already has a stable identity—Taskwarrior's UUID is the leading example—Warrior preserves and maps it. Where native formats lack a suitable key, Warrior stores an app-level ID in metadata, a sidecar registry or an adapter-owned mapping, selected to preserve the native tool's expected input and output. A Warrior ID does not replace a native ID; the mapping records the relationship between the application entity and each representation.

The model keeps identity dimensions explicit:

- **Entity ID:** which logical task, entry, interval, transaction or profile is involved.
- **Native reference:** how the owning tool locates that entity in its own data.
- **Event ID:** which edit, import, annotation or deletion occurred.
- **Actor ID:** which person, device or process performed it.
- **Replica ID:** which local copy recorded and exchanged the change.
- **Relation ID or edge:** how one entity references another.
- **Provenance:** which adapter, source file, profile or import produced a representation.

This lets two independently stored copies recognize the same entity without assuming their local database keys, file positions, names or URLs are the same. Legacy records are matched using explicit evidence and confidence; uncertain matches are brought to the user for confirmation instead of being silently merged.

## 3. Local-first storage and native file respect

Warrior has no required central server. Each installation is a complete working client with a local database or native files, indexes and a local change history. The interface continues to read and write while offline. Search, reports, prioritization and cross-service views are computed locally from available data.

On systems with existing productivity tools, Warrior can operate as an intelligent application layer over their native stores. The Workwarrior pattern remains valuable: commands and data continue to reach Taskwarrior, JRNL, hledger and other tools in the forms they expect. Warrior-managed identity, provenance, history and reconciliation metadata accompany those native records without forcing a wholesale format conversion. Native commands remain available, and the user can still inspect, edit and use their files with the underlying programs.

On browser and mobile systems, a local adapter stores records in platform storage such as IndexedDB or an equivalent embedded database. The browser implementation can import and export ordinary files and use a user-authorized local folder where supported. A local database key remains an implementation detail; portable IDs and mappings travel with the data. Every adapter reports what it can preserve, what it cannot represent, and when a transformation needs user review.

The application separates durable user data from regenerable indexes, caches and projections. A service worker or app cache keeps executable assets available offline; it is not treated as a data backup, cross-origin bridge or sync mechanism. Local storage status, backup age, available space and unsynced changes are visible to the user.

## 4. Connected task, time, journal and ledger workflows

Warrior preserves the useful depth of each domain while making cross-domain actions natural and inspectable.

### Tasks and planning

Tasks support descriptions, projects, tags, priorities, due and scheduled dates, dependencies, annotations, user-defined fields and lifecycle state. A configurable recommendation view explains urgency rather than hiding its inputs. Users can start a task, record progress, add notes, split work, defer or complete it. Stable task identity keeps references intact as tasks move between tools and devices.

### Time and effort

Time tracking records starts, stops and manually entered intervals with clear time zones, precision, tags, project and task attribution. Corrections are visible and traceable. Reports connect actual effort to planned work without requiring every interval to be attached to a task. Independent tracking remains possible for meetings, research, care work or other contexts.

### Journals and memory

Named journals support timestamped entries, tags, annotations, links and references to related tasks, intervals and decisions. Entries remain readable in ordinary text export. Warrior captures provenance and stable identity outside native text where necessary. Edits and annotations remain distinguishable, and delete/archive behavior is explicit.

### Ledgers and finance

Ledgers preserve double-entry meaning, account and commodity precision, posting comments, dates and source references. Warrior uses native hledger behavior where available and produces transparent reports from local transactions. Time-derived or task-derived postings are traceable to the originating records and can be regenerated without duplicating manual journal content.

### Lists, routines and capture

Lightweight lists, questions and templates support fast capture and repeatable processes. Completing one action can offer a context-aware next action—journal the result, record time, post a transaction or share a snapshot—without coupling each service's core logic to every other service. Cross-service automation is observable, reversible when appropriate and configurable by the user.

## 5. Relationships, provenance and useful synthesis

Warrior makes links between domains first-class. A task can have many time intervals, annotations and journal references. A ledger posting can refer to its source task or time record. A project can aggregate tasks, notes, work time and costs. Community or review collections can hold a captured snapshot while retaining a typed link back to the current source record.

Relationships retain their meaning when records are exported or copied. The interface can navigate both directions and show whether a referenced source is present, moved, archived or unavailable. Aggregated views disclose which records and rules produced a number or recommendation. The system supports personal reflection and planning without turning analytics into an opaque authority.

## 6. Explicit local synchronization and reconciliation

Local sync is a visible product action. The user can choose a transport that fits their devices: a user-selected local folder when the platform supports it, an exchange bundle moved through the filesystem, or another direct local transfer mechanism. The system does not require a hosted relay. Multiple browser origins may keep separate stores; Warrior moves changes between them through an explicit package or supported local channel rather than pretending that origin storage is shared.

Every exchange is inspectable before it changes local data. Warrior identifies new, already-known, changed, deleted and conflicting records; summarizes the source and destination; and lets the user review uncertain identity matches and unresolved conflicts. Repeatedly importing the same package is safe. Interrupted transfers can resume or be retried without duplicating records.

Independent field edits merge automatically when their semantics are clear. Competing edits to the same meaningful field remain visible with source, actor, time and prior value. Append-like annotations can be retained as separate contributions. Deletions produce durable tombstones so an old offline replica does not resurrect removed data. The user can defer a conflict, choose a version, edit a merged value, or undo a completed reconciliation from a preserved snapshot.

A transfer package includes a format version, stable IDs, source and replica identity, content, relations, provenance, revisions or change history, tombstones and integrity metadata. Transport and reconciliation remain separate layers: the same package can travel by removable disk, a shared folder or a future direct device link, and the same reconciliation engine handles it.

## 7. Durable history and Stream-informed change records

Warrior maintains a versioned local history of meaningful changes. Each change identifies the entity, operation, actor, replica, source and relevant context. Changes contain either complete state or deterministic patches sufficient for validation and replay. Corrections append a new explanation rather than silently rewriting history. Current-state tables, search indexes, reports and visualizations are derived projections that can be rebuilt or audited.

This design benefits from patterns already visible in Stream: a structured event envelope, actor and object separation, extensible context, attributable corrections, schema evolution and derived views. Warrior's record history has the additional obligation to support actual entity reconstruction and offline reconciliation. Therefore event uniqueness, ordering and causal relations, payload completeness, error atomicity, retention and snapshot semantics are designed for Warrior's needs rather than assumed from any existing Stream format.

If the user chooses a source tool that cannot supply complete changes, its adapter records observable operations and marks the boundary of its knowledge. Periodic snapshots and careful comparison reconcile external edits. The interface distinguishes captured history from inferred changes so provenance remains trustworthy.

## 8. Interfaces that share behavior, not limitations

- **CLI:** scriptable, composable commands and machine-readable output for power users and automation.
- **TUI:** fast keyboard-driven capture, task movement, review and time tracking in a terminal.
- **Desktop:** full local access to files, native integrations, background indexing and workspace management.
- **Browser:** installable, offline-capable application with local profile data, useful even when served as static assets.
- **Android and iOS:** mobile capture and review with the same IDs, relations, local history and exchange packages.

The surfaces share the same domain contracts, validation rules, interchange format, identity and reconciliation semantics. Each can use an interface appropriate to the screen and platform. Commands and keyboard interactions remain discoverable, while mobile uses focused workflows and native share/file access. A change made in one surface appears in the others after local exchange or shared local storage access, with provenance preserved.

## 9. Extensibility and implementation assets

Warrior grows from explicit seams: domain contracts, storage and native-tool adapters, portable records, command/service APIs, interface components, migration code and conformance fixtures. An extension can add a tool or domain by declaring its entities, identity behavior, imports/exports, relations and history operations. It does not need to rewrite unrelated task or journal code.

As Workwarrior and WebWarrior evolve, reusable Warrior assets accumulate where real compatibility is established: shared schemas, parsers and fixtures, adapter contracts, domain algorithms, identity mappings, reconciliation logic, migration guides, visual assets and interaction patterns. The projects do not need to share every implementation. A capability becomes a Warrior asset when its contract and behavior are portable and tested across the relevant environments.

The Warrior repository is the synthesis and specification home for these shared contracts, evolution history, cross-product evidence, reference fixtures and implementation roadmap. It begins as a documentation and design repository, then gains executable artifacts as contracts become precise. Workwarrior and WebWarrior remain valuable products in their own right and continue to provide real-world validation.

## 10. Privacy, safety and ownership

Personal records stay on the user's devices unless the user deliberately exports or sends them. Network access is absent from core data paths and optional integrations are explicit, separately permissioned and easy to disable. Static hosting can distribute application code without receiving local records. No central account is needed to create, search, relate, back up or reconcile data.

Destructive actions are clear and recoverable where feasible. Profile deletion, import replacement, reconciliation and migration show scope and consequences, create a recovery point, and report completion. Native source files are not rewritten behind the user's back. Encryption at rest uses platform protections or a portable encrypted package when the user chooses it; key recovery and device-loss limits are explained plainly.

## 11. Delivery path and success measures

Warrior reaches this target state through evidence-backed vertical slices, each leaving Workwarrior and WebWarrior stronger and producing reusable assets.

1. **Contracts and evidence:** reconcile capability inventories; define identity terminology, profile boundaries, native references and cross-product conformance examples.
2. **Journal portability:** assign IDs to new entries, map legacy JRNL records safely, make browser import repeatable, preserve annotations and validate round trips.
3. **Portable change package:** define schema/versioning, replica state, relations, provenance, tombstones and integrity; make exports safe to retry.
4. **Reconciliation experience:** compare two local replicas, merge clear changes, surface conflicts, preserve recovery and verify no resurrection or silent loss.
5. **Broader domain adapters:** extend the proven contracts to time, ledger, lists, profiles and community relations while retaining native behaviors.
6. **Multiple interfaces:** reuse contracts in CLI, TUI, browser, desktop and mobile; qualify offline and recovery behavior per platform.
7. **Ecosystem and refinement:** add extensions, search, visual synthesis, templates and optional integrations behind local-first defaults.

The product is succeeding when a person can use any one interface offline; retain usable native files and browser data; move a profile between their own devices without a server; safely repeat an import; find the same logical entity after edits and movement; understand how history and reports were produced; resolve genuine conflicts without losing work; and recover from a failed transfer or mistaken reconciliation.

## Source grounding

This target state synthesizes Workwarrior's pass-through command/service model, profile isolation, Taskwarrior UUID use, native journal and ledger handling, export/backup surfaces, community references and Stream contracts with WebWarrior's service architecture, IndexedDB profiles, Workwarrior-folder import, local export, cross-service workflows, browser CSP, offline asset cache and Stream projections. The detailed present-state comparisons, priorities and source list are in [the comparative review](2026-12-06-workwarrior-webwarrior-review.md) and the [landscape evidence registers](INDEX.md).
