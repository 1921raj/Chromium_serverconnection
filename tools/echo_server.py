import asyncio
import websockets
from websockets.exceptions import ConnectionClosed

async def echo(websocket):
    try:
        async for message in websocket:
            if isinstance(message, bytes):
                print(f"Received binary: {len(message)} bytes")
                await websocket.send(message)  # Echo binary
            else:
                print(f"Received text: {message}")
                await websocket.send(message)  # Echo text
    except ConnectionClosed:
        print("Connection closed gracefully")

async def main():
    async with websockets.serve(echo, "localhost", 8765):
        print("Echo server started on ws://localhost:8765")
        print("Supports both text and binary messages")
        await asyncio.get_running_loop().create_future()  # run forever

if __name__ == "__main__":
    asyncio.run(main())
