# Qt TCP Server/Client Test

## Build (Qt 6 + CMake, macOS)
Open each `CMakeLists.txt` in Qt Creator, select Desktop kit, Build.

## Run
1) Start server:
   - Run TCPServer and click “Start server (port 5555)”.
2) Start clients:
   - Run TCPClient and click “Connect to 127.0.0.1:5555”.

Each time a client connects, the server sends a struct:
  - userName: QString
  - clientId: quint64 (server socket descriptor)
  - serverTime: QDateTime
  - connectedClients: quint32  ← current number of connected clients

Client deserializes via QDataStream and displays values in the UI.

## Protocol
Frame = [quint32 length][QDataStream payload of MyPacket]
Both apps use the same QDataStream version.

## Notes
- Server listens on 0.0.0.0:5555 (AnyIPv4).
- Multiple clients can run; ‘connectedClients’ reflects the current count.
- Optional: broadcast() updates all clients on any connect/disconnect.












