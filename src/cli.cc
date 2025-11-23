#include "cli.h"

using namespace std;

CommandLineInterface::CommandLineInterface(int argc, char **argv)
    : m_argc(argc), m_argv(argv), m_app("WebSocket Client") {}

bool CommandLineInterface::Parse(AppConfig &config) {
  m_app.add_option("-u,--url", config.url, "WebSocket URL to connect to")
      ->required();

  try {
    m_app.parse(m_argc, m_argv);
  } catch (const CLI::ParseError &e) {
    m_app.exit(e);
    return false;
  }
  return true;
}

void CommandLineInterface::RunInputLoop(
    function<void(const string &)> on_input) {
  string input;
  while (true) {
    getline(cin, input);
    if (input == "exit") {
      break;
    }
    if (!input.empty()) {
      on_input(input);
    }
  }
}
