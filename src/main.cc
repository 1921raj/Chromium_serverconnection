#include "cli.h"
#include "client.h"
#include <bits/stdc++.h>


using namespace std;

int main(int argc, char *argv[]) {
  CommandLineInterface cli(argc, argv);
  AppConfig config;

  if (!cli.Parse(config)) {
    return 1;
  }

  WebSocketClient client;

  client.SetOnOpen([]() {
    cout << "[Connected] Type 'exit' to quit, 'binary:' prefix for binary "
            "messages."
         << endl;
  });

  client.SetOnMessage([](const string &message) {
    cout << "[Received Text]: " << message << endl;
  });

  client.SetOnBinaryMessage([](const vector<uint8_t> &data) {
    cout << "[Received Binary]: " << data.size() << " bytes" << endl;
    // Print first few bytes as hex
    cout << "  Data (hex): ";
    for (size_t i = 0; i < min(data.size(), size_t(16)); ++i) {
      printf("%02x ", data[i]);
    }
    if (data.size() > 16)
      cout << "...";
    cout << endl;
  });

  client.SetOnFail(
      [](const string &reason) { cerr << "[Error]: " << reason << endl; });

  client.SetOnClose(
      [](const string &reason) { cout << "[Closed]: " << reason << endl; });

  cout << "Connecting to: " << config.url << endl;
  client.Connect(config.url);

  // Wait for connection (simple timeout)
  this_thread::sleep_for(chrono::seconds(1));

  cli.RunInputLoop([&client](const string &input) {
    if (input.substr(0, 7) == "binary:") {
      // Send as binary
      string data = input.substr(7);
      vector<uint8_t> binary_data(data.begin(), data.end());
      client.SendBinary(binary_data);
      cout << "[Sent Binary]: " << binary_data.size() << " bytes" << endl;
    } else {
      // Send as text
      client.Send(input);
    }
  });

  client.Close();
  client.Stop();

  return 0;
}
