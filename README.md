# C++ WebSocket Client with GN Build System

A comprehensive C++ WebSocket client with binary message support and multi-compiler compatibility.

## Features
- ✅ **WebSocket Support**: Connect to `ws://` servers
- ✅ **Binary Messages**: Send and receive binary data
- ✅ **Interactive CLI**: Real-time message sending
- ✅ **Multi-Compiler**: MSVC, GCC, and Clang support
- ✅ **Modern C++**: Uses `#include <bits/stdc++.h>` and `using namespace std`
- 📝 **SSL/TLS Ready**: Architecture prepared for OpenSSL integration

## Quick Start

### Build
```cmd
.\tools\gn.exe gen out/Debug
.\tools\ninja.exe -C out/Debug
```

### Run
```cmd
# Terminal 1: Start echo server
python tools/echo_server.py

# Terminal 2: Run client
out\Debug\websocket_client.exe --url ws://localhost:8765
```

## Usage

### Text Messages
Simply type your message and press Enter:
```
Hello World!
[Received Text]: Hello World!
```

### Binary Messages
Prefix your message with `binary:`:
```
binary:Test Binary Data
[Sent Binary]: 15 bytes
[Received Binary]: 15 bytes
  Data (hex): 54 65 73 74 20 42 69 6e 61 72 79 20 44 61 74 ...
```

### Exit
Type `exit` to close the connection.

## Multi-Compiler Support

### Windows (MSVC) - Default
```cmd
.\tools\gn.exe gen out/Debug
.\tools\ninja.exe -C out/Debug
```

### Linux (GCC)
```bash
gn gen out/Debug --args='use_gcc=true'
ninja -C out/Debug
```

### macOS (Clang)
```bash
gn gen out/Debug --args='use_clang=true'
ninja -C out/Debug
```

## SSL/TLS Support (Future)

To enable `wss://` support:

1. **Install OpenSSL**:
   ```cmd
   # Windows (vcpkg)
   vcpkg install openssl:x64-windows
   
   # Linux
   sudo apt-get install libssl-dev
   
   # macOS
   brew install openssl
   ```

2. **Update BUILD.gn**:
   ```gn
   libs = [ "ssl", "crypto" ]
   ```

3. **Uncomment TLS code** in `src/client.h` and `src/client.cc`

## API Reference

### WebSocketClient Class

```cpp
// Constructor
WebSocketClient();

// Connection
void Connect(const string& uri);
void Close();

// Messaging
void Send(const string& message);           // Text message
void SendBinary(const vector<uint8_t>& data); // Binary message

// Callbacks
void SetOnOpen(function<void()> callback);
void SetOnMessage(function<void(const string&)> callback);
void SetOnBinaryMessage(function<void(const vector<uint8_t>&)> callback);
void SetOnFail(function<void(const string&)> callback);
void SetOnClose(function<void(const string&)> callback);
```

## Project Structure
```
/
├── src/
│   ├── bits/stdc++.h       # Standard library header
│   ├── client.h/cc         # WebSocket client
│   ├── cli.h/cc            # CLI interface
│   └── main.cc             # Application entry
├── build/
│   ├── toolchain/
│   │   ├── BUILD.gn        # MSVC toolchain
│   │   ├── gcc_toolchain.gni
│   │   └── clang_toolchain.gni
│   └── config/BUILD.gn     # Compiler flags
├── third_party/
│   ├── asio/               # Asio library
│   ├── cli11/              # CLI11 library
│   └── websocketpp/        # WebSocket++ library
└── tools/
    ├── gn.exe              # Build generator
    ├── ninja.exe           # Build tool
    └── echo_server.py      # Test server
```

## Dependencies
- **Websocket++**: Header-only WebSocket library
- **Asio**: Asynchronous I/O library (standalone)
- **CLI11**: Command-line parser
- **OpenSSL**: (Optional) For SSL/TLS support

## Troubleshooting

### Build Fails
- Ensure VS2022 Build Tools are installed
- Check that `run_with_env.bat` can find vcvarsall.bat

### Connection Failed
- Verify the server is running
- Check firewall settings
- Ensure the URL format is correct (`ws://host:port`)

### Binary Messages Not Working
- Ensure server supports binary frames
- Check that data is properly converted to `vector<uint8_t>`

## Technical Details
- **C++ Standard**: C++17
- **Build System**: GN + Ninja
- **Compiler**: MSVC 2022 (primary), GCC/Clang (configured)
- **Threading**: Asio event loop in separate thread
- **Message Types**: Text (UTF-8) and Binary (raw bytes)

## License
This project uses header-only libraries and is provided as-is for educational purposes.
