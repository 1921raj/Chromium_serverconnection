import subprocess
import time

def run_client_reconnect_test():
    client_path = "out\\\\Debug\\\\websocket_client.exe"
    ws_url = "ws://localhost:8765"

    # Start client process
    proc = subprocess.Popen(
        [client_path, "--url", ws_url],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        universal_newlines=True,
        bufsize=1
    )

    time.sleep(2)

    # Send a text message
    if proc.stdin:
        proc.stdin.write("Hello for reconnect test\\n")
        proc.stdin.flush()

    time.sleep(3)

    # Simulate connection close by sending "exit"
    if proc.stdin:
        proc.stdin.write("exit\n")
        proc.stdin.flush()

    # Wait a bit then restart the client to simulate reconnect
    time.sleep(5)
    proc.terminate()
    proc.wait()

    print("Restarting client to test reconnection...")

    proc2 = subprocess.Popen(
        [client_path, "--url", ws_url],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        universal_newlines=True,
        bufsize=1
    )

    time.sleep(2)

    if proc2.stdin:
        proc2.stdin.write("Reconnected message\\n")
        proc2.stdin.flush()

    time.sleep(3)

    if proc2.stdin:
        proc2.stdin.write("exit\n")
        proc2.stdin.flush()

    output = []
    if proc2.stdout:
        while True:
            line = proc2.stdout.readline()
            if not line:
                break
            output.append(line.strip())
    proc2.wait()

    print("Client Reconnect Test Output:")
    print("-----------------------------")
    for line in output:
        print(line)

if __name__ == "__main__":
    run_client_reconnect_test()
