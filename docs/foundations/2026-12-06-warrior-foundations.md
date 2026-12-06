# Warrior: foundational understandings

**Status:** working synthesis; exploratory, not a specification or adoption decision.  
**Started:** 2026-12-06  
**Purpose:** preserve the general understanding of what Warrior can become, the useful designs already available, and the questions that should shape implementation in Workwarrior and WebWarrior.

This is a durable learning record. Add dated findings as reviews, scans, experiments and designs produce evidence. Keep observations, interpretations, decisions and unresolved questions distinct. Do not treat a pattern described here as adopted until a separate decision says so.

## Evidence registers

The comparative source scans and master workbooks are indexed in [INDEX.md](INDEX.md). The CSVs in [Workwarrior](../../landscape/workwarrior/README.md), [WebWarrior](../../landscape/webwarrior/README.md) and [Warrior synthesis](../../landscape/warrior/README.md) are the source of truth; each workbook is generated from its set.

## Direction

Warrior is intended to deeply inter-relate primitive personal productivity tools. Its first implementations should be able to reach those capabilities through several forms: CLI, desktop, TUI, Android, iOS and potentially browser/web interfaces. It may use local browser storage, local files or remote storage, but the central experience should work strongly as a personal work suite without an internet connection. Cloud service is not a prerequisite for the product to be useful.

Workwarrior and WebWarrior are important sources of working software and learning. They are not required to become identical implementations. Workwarrior is an elaborate pass-through to tools such as Taskwarrior, JRNL and hledger; preserving the formats and behavior those tools expect is a strong constraint. WebWarrior already models similar services over browser storage. Improvements to either should, where practical, clarify and exercise concepts that Warrior can later use.

## Working constraints and assumptions

These are current understandings to guide exploration, not frozen requirements:

- **Local operation is a first-class experience.** Reading, writing, history and useful reconciliation must not depend on cloud availability.
- **Interfaces should share concepts and contracts.** CLI, TUI, browser, desktop and mobile may use different storage adapters while exposing related capabilities.
- **Native tools keep their native contracts.** Warrior-level identity and metadata may wrap or accompany records without silently changing formats passed to Taskwarrior, JRNL, hledger or other tools.
- **Identity and transport are separate concerns.** Stable IDs let copies recognize the same entity; they do not move data between stores.
- **History and current state are separate concerns.** An event history can record how a state came to be; current records may be stored or materialized in different forms.
- **Sync means reconciling edits made on multiple local copies.** It must preserve user work, represent deletions, and make unresolved conflicts understandable.
- **Stream is an available design pattern, not an adopted Warrior architecture.** Borrowed concepts need to be tested against the broader product and its source-tool constraints.

## Concepts to keep distinct

Use these distinctions while comparing designs:

| Concept | Meaning |
|---|---|
| Entity identity | Which task, journal entry, interval, transaction, list item, profile, or other record is meant across time and copies. |
| Native identity | Identity already supplied by an underlying tool or storage format, such as a Taskwarrior UUID. |
| App identity | A Warrior/WebWarrior identity used when native identity is absent, unsuitable, or scoped too narrowly. |
| Event identity | Which recorded change or occurrence this is. It is distinct from the identity of the entity changed. |
| Actor identity | Which person, tool, device or process performed an action. |
| Source/provenance | Which tool, adapter, profile, replica or import produced the record or event. |
| Replica identity | Which local copy participated in a change; useful when comparing histories from offline copies. |
| Current state | The presently materialized record used by an interface or adapter. |
| History | The ordered or causally related changes from which some or all current state may be reconstructed. |
| Transport | The mechanism that transfers changes between local stores, such as a user-selected folder, exchange file, direct page messaging, removable media or a future LAN connection. |
| Reconciliation | Determining which changes are already known, which are concurrent, how they combine, and where the user must choose. |

## Stream as a source of design patterns

Workwarrior's Stream Event Format v1 is documented in `babbworks/workwarrior`, `dev/schemas/stream-event-v1.md`; related contracts include `dev/schemas/actors-v1.md` and `dev/schemas/punch-posting-v1.md`.

Patterns worth carrying into Warrior's design space:

- A frozen positional envelope with an extensible metadata object allows readers and writers to evolve compatibly.
- Actor and object are separate: an event can say who acted and what was acted on.
- Profile, source, project and tags provide context without overloading the object identity.
- Corrections are attributable new events rather than silent edits to old history.
- Schema changes can themselves be represented and versioned.
- A log can remain the source record while reports and other representations are regenerated as projections.

Important boundary: the current Stream event record describes an action, object token and context. It is not by itself a general serialized before/after record or guaranteed change payload for arbitrary entity types. Reconstructing arbitrary state would require sufficiently complete operations or payloads, clear ordering/causality rules, and replay semantics. Its current event deduplication identity is also not the same thing as a globally stable entity ID. These mechanisms should not be conflated.

## Local browser sync design space

WebWarrior stores profiles in origin-scoped IndexedDB/localStorage. Two domains therefore have separate browser stores; one origin's JavaScript cannot directly read the other's IndexedDB. See `babbworks/WebWarrior`, `storage/db.js`, `storage/profiles.js`, and `docs/superpowers/specs/2026-12-06-workwarrior-org-landing-design.md`.

A prominent **Local sync** action is a plausible user entry point. With stable entity IDs assumed, easy reconciliation still needs a change representation and transport. Candidate local transports to evaluate include:

- User selects a shared local folder from each site, if the target browser APIs and permission model support the intended workflow.
- User exports and imports a portable exchange file or bundle.
- Both sites are open and explicitly exchange data by cross-origin messaging.

These are options, not decisions. Browser support, permissions, interrupted writes, concurrent access, folder/file format, user recovery, and removal or revocation of access need review. A service worker supports app delivery/offline behavior but does not bridge origin-scoped data stores.

A reconciliation design will need to answer at least:

1. How does each replica identify itself and remember what changes it has seen?
2. What makes a change unique and idempotent when a bundle is imported more than once?
3. How are concurrent edits detected and represented?
4. Which fields or record types can be merged automatically, and which require user choice?
5. How are deletes retained as tombstones long enough to reach offline replicas?
6. How are references between records preserved when records are copied or merged?
7. How can the user inspect, defer, undo or recover a reconciliation?
8. How does a local sync bundle remain usable without making a cloud account or server authoritative?

## Relationship to Workwarrior and WebWarrior

- **Workwarrior** translates a consistent CLI into behavior provided by underlying tools. Keep this relationship visible in designs: an app-level wrapper or sidecar should not be mistaken for a change to a tool's native data contract.
- **WebWarrior** provides a browser-native implementation with a shared service layer and profile-specific local databases. Its tasks already use UUIDs; time intervals, journal entries, ledger transactions and lists currently use IndexedDB auto-incrementing keys in `storage/db.js`.
- Their similarities are valuable evidence, but they do not imply that their storage engines, record formats or implementations must converge directly.
- Warrior can benefit from shared terminology, capability contracts, conformance examples, migration knowledge and carefully bounded reusable modules as those seams become clear.

## First investigation

Use a journal entry as the first identity-and-reconciliation example because it exposes the difficult boundary clearly: WebWarrior currently has a local numeric key, while Workwarrior's JRNL-facing behavior should preserve the tool's native text format. Map:

- how each system creates, edits, annotates, archives and deletes an entry;
- what native identity or stable reference is already available;
- what app-level identity could be stored without changing JRNL's expected input/output;
- what one change record would need to carry;
- how two offline copies with different edits would be reconciled;
- what source evidence or experiments are still needed.

Do not implement a sync protocol until this example has made the identity, history, transport and conflict boundaries concrete.

## Journal-entry findings (2026-12-06)

This is a code inspection, not a runtime test. The paths below name the source repositories and current files inspected.

### Current behavior observed

| Concern | Workwarrior | WebWarrior |
|---|---|---|
| Native/storage form | JRNL-compatible text files, configured per profile in `jrnl.yaml`. `ww journal write` appends a timestamped entry to the configured file; `ww jrnl` remains a JRNL passthrough. See `babbworks/workwarrior/bin/ww`, `cmd_journal` and `cmd_jrnl_passthrough`. | One object per entry in the profile's `journal_entries` IndexedDB store. The UI calls the journal service. See `babbworks/WebWarrior/services/journal/index.js` and `storage/db.js`. |
| Identity currently used | Scanner derives `date_slug` as `YYYY-MM-DD_HH-MM` from the JRNL header. Community source references use `{profile}.journal.{date_slug}`. See `lib/journal_scanner.py` and `services/community/community_store.py`. | `journal_entries` uses IndexedDB `id` with `autoIncrement`; this key is local to that database and is not an app-wide portable identity. |
| Edits and annotations | The scanner addresses entries by `date_slug`; its annotation operation writes an annotation block into the JRNL file. The general JRNL command is still passed through. | Annotations are timestamped objects nested inside the entry. `updateEntry` changes fields and records `modified`; archive toggles a flag; delete physically removes the record. |
| Import behavior | The text file remains the underlying record, so external JRNL edits and file operations remain possible. | The Workwarrior-folder importer parses JRNL entries without an `id`, then puts them into the auto-increment store. It merges into existing profiles. **Inference from those code paths:** importing the same source repeatedly can create duplicate WebWarrior entries because each import receives fresh keys and the importer does not match prior entries. This should be verified separately before being treated as an operational bug report. |
| Stream observations | Workwarrior's documented Stream event model gives a useful event envelope but is not itself a journal-entry ID scheme or a JRNL payload format. | `services/stream/intercept.js` maps journal write/update/annotate/delete/archive operations into events, but current event context stores summaries (for example, a short name or changed field names), not a complete entry snapshot or patch. It is useful history/provenance, but not sufficient on its own to recreate journal state. |

### Identity and reconciliation implications

1. **The timestamp slug is a locator, not a safe universal ID.** The header and slug have minute precision. Two entries with the same journal and minute produce the same slug; lookup and annotation by that slug can select ambiguously. This also makes the community source reference ambiguous in that case. See `lib/journal_scanner.py` around `date_to_slug`, `get_entry` and `annotate_entry`, and `lib/community-db.sh` `community_add_journal`.
2. **A native-format-preserving app identity remains plausible.** An app-level identity could live in Warrior-managed metadata or a sidecar mapping while Workwarrior continues reading and writing the JRNL format expected by the underlying tool. This is a design option only. It would need durable backup, transfer, and mapping-repair rules.
3. **Matching legacy entries is a separate problem from assigning IDs to new ones.** Body and timestamp may be edited, duplicated or moved between named journals. A hash of current content would change on edit; a minute timestamp may collide. Existing-entry migration likely needs an explicit matching/review strategy rather than pretending a derived locator is unique.
4. **WebWarrior's local numeric keys are not enough for cross-copy references.** Its Community source references embed the profile name and numeric journal ID. Independently imported copies can assign different IDs to the same native entry.
5. **Hard deletion loses sync evidence.** WebWarrior's journal delete removes the row. A future multi-copy reconciliation mechanism needs deletion history or equivalent retained evidence so a deleted entry is not silently resurrected by an older copy.
6. **History needs payload semantics.** Current WebWarrior Stream intercept events can describe which operation and fields changed, but do not capture enough information to reconstruct all entry state. A future history layer must define how full values or replayable patches are represented, while keeping the native adapter contract intact.

### Design questions carried forward

- Is Warrior identity attached to the app-level entity, to a particular native representation, or both through a mapping?
- How can an ID mapping survive ordinary JRNL edits, file moves, profile restore and edits made outside Workwarrior?
- For legacy text entries, which cases can be matched confidently and which must be presented for user review?
- Which journal fields can be merged independently? Should annotations merge as separate append-like child events, and how are edited or deleted annotations represented?
- What is the smallest portable change envelope that can drive both WebWarrior's IndexedDB and Workwarrior's JRNL adapter?
- Can a local sync exchange carry the history needed to reconcile, or must each side export a current snapshot plus a change journal?

## Understanding log


### 2026-12-06 — Journal identity across the native adapter and browser store

**Observation:** Workwarrior stores JRNL-compatible text and currently exposes minute-derived `date_slug` references for scanning and community links. WebWarrior stores entries in origin/profile-local IndexedDB with auto-increment keys; its folder importer supplies no IDs for imported JRNL entries. WebWarrior's journal API physically deletes entries, while its Stream interceptor records operation summaries rather than full replayable entry values.

**Interpretation:** Native-format preservation and Warrior-level identity can coexist in principle, but old-entry matching, collisions, sidecar durability, deletion history and payload semantics remain unsolved. Timestamp and numeric storage keys must not be mistaken for portable entity identity.

**Possible Warrior value:** A journal slice can exercise an app-level identity mapping and a portable change envelope without first changing JRNL's native format. The importer behavior suggests a separate idempotency question to verify.

**Open questions:** Legacy-match procedure; mapping location and recovery; annotation identity/merge; deletion tombstones; import idempotency; complete payload or patch representation; minimum user review for uncertain matches.

**Decision status:** None. The findings are code inspection and inference, not an adoption decision or verified bug report.

### 2026-12-06 — Local-first Warrior, cross-project identity and Stream

**Observation:** The current discussion establishes an offline-first personal work suite as the product direction. WebWarrior's browser databases are origin-scoped. Task records have UUIDs; several other WebWarrior stores use local auto-increment keys. Workwarrior's pass-through role makes changing native tool formats undesirable. Stream already distinguishes event object, actor, context and correction provenance in an append-only log.

**Interpretation:** Stable entity identity, event identity, actor identity, native identity, replica identity and transport should be modeled separately. Stream may inform event history and auditability, but it does not automatically provide record identity, complete state-reconstruction payloads or a local sync transport.

**Possible Warrior value:** Build a shared conceptual model and eventually contracts/adapters that let multiple interfaces preserve the semantics of the underlying tools while adding portable identity and reconciliation where needed.

**Open questions:** Where to store app-level mappings for native records; how to transfer change history without a server; how much of Stream's event form applies to ordinary record edits; conflict presentation and safe automatic merges; browser and mobile support for user-selected local storage; what a minimally useful journal-entry vertical slice looks like.

**Decision status:** None. This entry records understanding and questions only.
