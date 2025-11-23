#ifndef CLI_H_
#define CLI_H_

#include <CLI11.hpp>
#include <bits/stdc++.h>

using namespace std;

struct AppConfig {
  string url;
  bool help = false;
};

class CommandLineInterface {
public:
  CommandLineInterface(int argc, char **argv);
  bool Parse(AppConfig &config);
  void RunInputLoop(function<void(const string &)> on_input);

private:
  int m_argc;
  char **m_argv;
  CLI::App m_app;
};

#endif // CLI_H_
