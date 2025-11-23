import subprocess
import time

def run_client_with_text_message():
    # Start echo server first (requires separate terminal or manually started)
    # This script assumes echo server is already running on ws://localhost:8765

    client_path = "out\\\\Debug\\\\websocket_client.exe"
    ws_url = "ws://localhost:8765"

    # Start client process with pipes for stdin and stdout
    proc = subprocess.Popen(
        [client_path, "--url", ws_url],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        universal_newlines=True,
        bufsize=1
    )

    # Wait for connection to establish
    time.sleep(2)

    # Send text message command "how are you"
    text_message = "how are you\\n"
    if proc.stdin:
        proc.stdin.write(text_message)
        proc.stdin.flush()

    # Wait for server to respond and display output
    time.sleep(4)

    # Send exit command to close client
    if proc.stdin:
        proc.stdin.write("exit\n")
        proc.stdin.flush()

    # Read all output
    output = []
    if proc.stdout:
        while True:
            line = proc.stdout.readline()
            if not line:
                break
            output.append(line.strip())

    proc.wait()

    # Print the full conversation output
    print("Client Conversation Output:")
    print("---------------------------")
    for line in output:
        print(line)

if __name__ == "__main__":
    run_client_with_text_message()
