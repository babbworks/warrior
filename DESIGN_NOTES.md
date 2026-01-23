# Warrior Design Notes

This document captures key design decisions, rationale, and trade-offs for the Warrior project.

## Core Design Decisions

### 1. C Implementation

**Decision**: Implement core in C (not C++, Rust, or Go)

**Rationale**:
- Minimal runtime overhead - critical for embedded/Alpine environments
- Direct control over memory layout and allocation
- Native integration with Linux kernel APIs (epoll, namespaces, etc.)
- No garbage collection pauses
- Smaller binary size (~100KB vs 2-10MB for Go/Rust)
- musl libc compatibility on Alpine Linux

**Trade-offs**:
- Manual memory management (mitigated with strict patterns)
- More verbose than higher-level languages
- Requires careful attention to security (buffer overflows, etc.)

### 2. Plugin Architecture

**Decision**: Dynamic plugin loading with shared interface

**Rationale**:
- Extensibility without recompiling core
- Third-party plugin development
- Optional features can be excluded to reduce footprint
- Security isolation per plugin
- Different plugins can have different update cycles

**Trade-offs**:
- Plugin API stability becomes critical
- Slight performance overhead vs static linking
- Need robust plugin versioning

**Implementation Notes**:
- Plugins are .so files loaded via dlopen()
- Each plugin exports `warrior_plugin_init()` function
- Core validates plugin ABI compatibility before loading
- Plugins run in separate namespaces when security policy requires

### 3. Event-Driven Architecture

**Decision**: epoll-based main loop, not threads

**Rationale**:
- Power efficiency - sleep when idle
- Single-threaded simplifies reasoning about state
- Lower memory overhead (no thread stacks)
- Better for I/O-bound operations (most of Warrior's work)

**Trade-offs**:
- Plugins must not block the event loop
- CPU-intensive work (AI inference) needs careful handling
- Callback-based programming can be complex

**Implementation Notes**:
- libevent provides portable epoll/kqueue abstraction
- Long-running operations (AI queries) run in thread pool
- Plugins register event handlers via callback interface

### 4. Security-First Design

**Decision**: All operations route through security broker

**Rationale**:
- Defense in depth - single chokepoint for policy enforcement
- Audit trail completeness
- Prevents plugins from bypassing security
- Enables fine-grained access control

**Trade-offs**:
- Small performance overhead for policy checks
- More complex plugin development (need to check policies)

**Implementation Notes**:
- Policy engine uses compiled DFA for fast matching
- Policies cached in memory, only reloaded on change
- Hardware operations always require policy check
- Network access mediated through proxy when needed

### 5. Configuration Format: TOML + YAML

**Decision**: TOML for config, YAML for policies

**Rationale**:
- TOML: Simple, unambiguous, easy to parse
- YAML: Expressive for complex policy rules
- Both human-readable and machine-editable
- Industry-standard formats

**Trade-offs**:
- Two parsers to maintain
- YAML can be ambiguous (mitigated with strict subset)

**Alternative Considered**: Single format (JSON)
- Rejected: JSON too verbose for hand-editing
- Rejected: JSON lacks comments

### 6. Context Injection for AI

**Decision**: Automatically inject relevant context into AI queries

**Rationale**:
- Improves AI response quality
- Reduces user burden (don't need to manually provide context)
- Security policies can limit what context is shared

**Trade-offs**:
- Privacy concerns (sending code to cloud APIs)
- Token usage for API-based models
- Need careful filtering of secrets

**Implementation Notes**:
- Context injection is policy-controlled
- Secrets filtered using regex patterns
- Local models have relaxed filtering (since offline)
- Context size limited by policy (default 32K tokens)

### 7. Credential Vault

**Decision**: Pluggable vault backend (file, TPM, hardware dongle)

**Rationale**:
- Different environments have different security requirements
- Hardware-backed storage for production
- Simple file-based for development
- Unified API regardless of backend

**Trade-offs**:
- Complex implementation (multiple backends)
- Key rotation strategies differ per backend

**Implementation Notes**:
- All credentials encrypted at rest (AES-256-GCM)
- File vault uses scrypt for key derivation
- TPM vault uses sealed storage
- Hardware dongle vault uses secure element

### 8. Power Management

**Decision**: Explicit power states with plugin suspension

**Rationale**:
- Battery-powered devices need aggressive power saving
- Industrial controllers may have thermal constraints
- Idle detection allows automatic power reduction

**Trade-offs**:
- Wake latency when resuming from sleep
- Plugins need to support suspend/resume

**Implementation Notes**:
- Idle timeout configurable (default 5 minutes)
- Plugins notified before suspension
- File descriptors kept open (just stop polling)
- Wake on command, filesystem change, or hardware event

## Alternative Designs Considered

### Alternative 1: Shell Wrapper

**Considered**: Implement as bash script wrapper around tools

**Rejected**:
- Can't enforce security reliably (easy to bypass)
- No good way to maintain session state
- AI integration would be clunky
- Hardware access awkward from shell

### Alternative 2: Emacs/Vim Plugin

**Considered**: Implement as editor plugin (like TRAMP mode)

**Rejected**:
- Limited to single editor
- Can't orchestrate non-editor tools seamlessly
- Hardware integration doesn't fit editor model
- Startup overhead (full editor for simple tasks)

### Alternative 3: Jupyter-Style Notebook

**Considered**: Web-based notebook interface

**Rejected**:
- Requires browser (not suitable for headless embedded)
- Network stack overhead
- Security surface area too large
- Not natural for CLI-heavy workflows

### Alternative 4: Container Orchestration

**Considered**: Run each tool in Docker/Podman container

**Rejected**:
- Too heavyweight for Alpine/embedded
- Slow startup times
- Complexity of container management
- Difficult to share state between containers

## Open Questions

### 1. Multi-User Collaboration

**Question**: How should multi-user sessions work?

**Options**:
- Shared workspace with CRDT-based conflict resolution
- Leader/follower model (one user drives, others observe)
- Full multi-master with operational transforms

**Status**: Deferred to Phase 5 (not critical for initial release)

### 2. Remote Access

**Question**: Should Warrior support remote access?

**Concerns**:
- Security implications of remote shell
- VPN vs built-in auth
- Latency for AI queries over network

**Proposal**: Support SSH tunneling, don't build custom protocol

### 3. Plugin Sandboxing

**Question**: How aggressively should plugins be sandboxed?

**Options**:
- Namespace only (current plan)
- Full container per plugin (heavier)
- seccomp-bpf filtering (complex but effective)

**Current Approach**: Namespaces + policy enforcement
**Future**: Add seccomp-bpf for production environments

### 4. AI Model Selection Strategy

**Question**: How to choose between local and cloud AI?

**Heuristics Being Considered**:
- Query complexity (simple = local, complex = cloud)
- Privacy level (sensitive code = local only)
- Network availability (offline = local only)
- Cost constraints (limit cloud API calls)

**Status**: Implement simple policy-based switching first, ML-based selection later

### 5. Audit Log Integrity

**Question**: How to ensure audit logs aren't tampered with?

**Options**:
- Sign each log entry (Ed25519)
- Write to append-only storage (WORM)
- Real-time forwarding to SIEM
- Blockchain-style hash chain

**Current Approach**: Sign each entry + optional WORM device

## Performance Targets

### Latency Goals

- Tool invocation overhead: <1ms
- Policy check: <100μs
- Vault credential retrieval: <10ms (file), <50ms (hardware)
- Context injection: <50ms
- Snapshot creation: <100ms
- Snapshot restore: <500ms

### Throughput Goals

- Commands/second: 1000+ (limited by tool execution, not Warrior)
- Audit log writes/second: 10,000+
- Concurrent plugins: 50+

### Resource Goals

- Binary size: <1MB
- Idle RAM: <10MB
- Active RAM (no AI): <50MB
- Startup time: <100ms

## Security Threat Model

### In Scope

1. **Malicious Plugin**: Plugin tries to escalate privileges or exfiltrate data
   - Mitigation: Namespace isolation, policy enforcement, audit logging

2. **Credential Theft**: Attacker tries to steal API keys or hardware auth tokens
   - Mitigation: Encrypted vault, hardware-backed storage, memory protection

3. **Audit Log Tampering**: Attacker modifies logs to hide tracks
   - Mitigation: Cryptographic signatures, append-only storage

4. **Policy Bypass**: Plugin circumvents security policy
   - Mitigation: All operations mediated through core, mandatory access control

5. **AI Data Exfiltration**: Sensitive code sent to cloud AI
   - Mitigation: Secret filtering, policy-controlled context injection, air-gap mode

### Out of Scope

1. **Kernel Exploits**: Privilege escalation via kernel bugs
   - Rationale: OS-level concern, not application-level

2. **Physical Attacks**: Hardware modification, side-channel attacks
   - Rationale: Physical security is operator responsibility

3. **Social Engineering**: Tricking user into weakening policies
   - Rationale: User education, not technical control

## Future Directions

### Near-Term (Months)

- Complete Phase 1-3 implementation
- Alpine Linux APK packaging
- Documentation and examples
- Community plugin development

### Medium-Term (6-12 Months)

- Hardware integration (USB dongles, TPM)
- Industrial protocol support (Modbus, OPC UA)
- Advanced AI features (tool-use, multi-modal)
- Performance optimization

### Long-Term (1+ Years)

- Multi-user collaboration
- Distributed sync and backup
- Web UI for monitoring
- Mobile companion app
- Integration with CI/CD pipelines

## Lessons from Similar Projects

### tmux/screen
- Lesson: Keyboard shortcuts critical for productivity
- Applied: Rich key binding support planned

### Jupyter Notebooks
- Lesson: Mixing code and documentation is powerful
- Applied: Session transcripts include AI explanations

### Docker
- Lesson: Layered filesystem helps with rollback
- Applied: Snapshot-based state management

### Nix
- Lesson: Reproducibility requires strict environment control
- Applied: Environment variables tracked in session state

## Acknowledgments

Design influenced by:
- Plan 9's unified namespace concept
- Unix philosophy of composable tools
- Defense-in-depth security principles
- Embedded systems resource constraints
- Modern AI-assisted development workflows
