# quantrex

Quantrex is a C++ trading client built on top of the Deribit WebSocket API. It connects to crypto exchange via websockets and allows users to authenticate, place orders and query market and account data through a CLI. The project focuses on low-latency message handling, non-blocking networking, and thread-safe request/response processing.

## Tech stack
C++17, Boost.Asio / Boost.Beast, OpenSSL, nlohmann/json

## About
* Implemented non-blocking websocket communication using Boost.Asio and Boost.Beast. All network I/O is handled through an event loop (io_context), avoiding blocking calls.
* Handled network reads and writes through asynchronous callbacks. Incoming messages trigger response handlers.
* Concurrency\
  Network event loop runs on a separate dedicated thread while user interaction runs on the main thread. Network writes are serialized to prevent race conditions and Boost protocol violation.
  
* Used std::unique_ptr for explicit ownership and proper cleanup, ensuring safe object lifetimes in async concurrent system.
* Object-oriented design
  - NetworkClient: Handles websocket network
  - TradingServer: Application lifecycle
  - OrderManager: Trading API interaction
  - ResponseHandler: Formats and displays result

<img width="1302" height="880" alt="quantrex architecture" src="https://github.com/user-attachments/assets/43ca3706-70b8-4d1c-8832-d1f06c42fd03" />
