# Warrior

**Security-Aware Orchestration Layer for Alpine Linux**

Warrior is a unified framework that orchestrates CLI tools, AI assistants, and hardware security controls into a coherent, policy-enforced workspace.

## Key Features

- **🔒 Security First**: All operations enforced through policy engine
- **🧠 AI Integration**: Context-aware AI assistance (local & cloud)
- **🔧 Hardware Control**: Direct access to security elements and industrial protocols
- **⚡ Power Efficient**: Event-driven architecture optimized for Alpine Linux
- **✈️ Air-Gap Capable**: Full offline operation with local AI models
- **📝 Complete Audit**: Immutable logging of all operations

## Quick Start

```bash
# Install on Alpine Linux
apk add warrior

# Start interactive session
warrior

# Or run single command
warrior ai "explain this error message"
```

## Architecture

Warrior sits between your shell and the tools you use, providing:

1. **Context Management**: Session state that persists across tool transitions
2. **Security Broker**: Policy enforcement and credential management
3. **Plugin System**: Adapters for CLI tools, AI backends, and hardware
4. **Event Engine**: Power-efficient operation with intelligent sleeping

See [ARCHITECTURE.md](ARCHITECTURE.md) for detailed design.

## Use Cases

### Embedded Systems Development

```bash
warrior> edit firmware.asm
warrior> ai "optimize this interrupt handler for latency"
warrior> compile --target cortex-m4
warrior> flash --device /dev/ttyUSB0 --verify
```

### Industrial Automation

```bash
warrior> hardware modbus-read --device /dev/ttyUSB0 --register 40001
warrior> ai "analyze this sensor data for anomalies"
warrior> hardware modbus-write --device /dev/ttyUSB0 --register 40002 --value 1
```

### Secure Development

```bash
warrior> policy show
warrior> vault store --key api-token --secure-element
warrior> git commit --sign-with-dongle
warrior> sync --encrypt --destination /mnt/backup
```

## Documentation

- [ARCHITECTURE.md](ARCHITECTURE.md) - Complete system design
- [docs/getting-started.md](docs/getting-started.md) - Setup and basic usage
- [docs/plugins.md](docs/plugins.md) - Plugin development guide
- [docs/security.md](docs/security.md) - Security model and policies
- [docs/hardware.md](docs/hardware.md) - Hardware integration

## Project Structure

```
warrior/
├── src/                    # Core C implementation
│   ├── core/              # Main orchestrator
│   ├── context/           # Context management
│   ├── security/          # Security broker
│   ├── plugins/           # Plugin system
│   └── event/             # Event engine
├── plugins/               # Plugin implementations
│   ├── cli/              # CLI tool adapters
│   ├── ai/               # AI backend integrations
│   └── hardware/         # Hardware interfaces
├── configs/              # Configuration schemas and examples
├── policies/             # Security policy definitions
├── docs/                 # Documentation
└── tests/                # Test suite
```

## Development Status

**Current Phase**: Architecture and Design (Milestone 1)

- [x] Architecture document
- [ ] Core event engine
- [ ] Context manager
- [ ] Plugin loader
- [ ] Security policy engine

See [ARCHITECTURE.md](ARCHITECTURE.md) for complete roadmap.

## Building from Source

```bash
# Install dependencies (Alpine Linux)
apk add gcc musl-dev make libevent-dev

# Clone repository
git clone https://github.com/yourorg/warrior.git
cd warrior

# Build
make

# Install
make install
```

## Configuration

System configuration: `/etc/warrior/config.toml`
User configuration: `~/.warrior/config.toml`

Example configuration:

```toml
[session]
default_context = "development"

[ai]
default_backend = "local"
local_model = "/opt/warrior/models/codellama-7b-q4.gguf"

[security]
policy_file = "~/.warrior/policies/development.yaml"
vault_backend = "usb_dongle"

[hardware]
dongle_path = "/dev/hidraw0"
```

## Security

Warrior implements defense-in-depth security:

- **Namespace Isolation**: Each plugin runs in isolated environment
- **Policy Enforcement**: Declarative YAML security policies
- **Hardware Root of Trust**: Critical operations require hardware authentication
- **Immutable Audit**: All operations logged with cryptographic integrity
- **Credential Vault**: Integration with TPM, secure elements, HSMs

See [docs/security.md](docs/security.md) for threat model and security analysis.

## Hardware Support

- **TPM 2.0**: Hardware-backed key storage
- **USB Security Dongles**: Secure element integration
- **Industrial Protocols**: Modbus RTU/TCP, OPC UA
- **Serial Interfaces**: Generic UART, USB-CDC

## AI Integration

Warrior supports multiple AI backends:

- **Local**: llama.cpp with quantized models (air-gap capable)
- **Claude**: Anthropic Claude API
- **OpenAI**: GPT-4 and other OpenAI models
- **Custom**: Plugin interface for proprietary models

Context automatically injected:
- Working directory and file contents
- Recent command history
- Hardware state
- Security constraints

## Contributing

We welcome contributions! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

Key areas:
- Plugin development (new tools, AI backends, hardware)
- Security policy definitions
- Documentation and examples
- Testing and validation

## License

[License TBD]

## Contact

- Issues: [GitHub Issues](https://github.com/yourorg/warrior/issues)
- Discussions: [GitHub Discussions](https://github.com/yourorg/warrior/discussions)
- Security: security@yourorg.com

## Acknowledgments

Built for Alpine Linux embedded systems and industrial automation. Inspired by the need for secure, context-aware development environments in safety-critical applications.
