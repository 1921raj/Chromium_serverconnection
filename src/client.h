#ifndef CLIENT_H_
#define CLIENT_H_

#include <bits/stdc++.h>
#include <websocketpp/client.hpp>
#include <websocketpp/config/asio_no_tls_client.hpp>


using namespace std;

typedef websocketpp::client<websocketpp::config::asio_client> client;

class WebSocketClient {
public:
  WebSocketClient();
  ~WebSocketClient();

  void Connect(const string &uri);
  void Close();
  void Send(const string &message);
  void SendBinary(const vector<uint8_t> &data);

  void SetOnOpen(function<void()> on_open);
  void SetOnMessage(function<void(const string &)> on_message);
  void
  SetOnBinaryMessage(function<void(const vector<uint8_t> &)> on_binary_message);
  void SetOnFail(function<void(const string &)> on_fail);
  void SetOnClose(function<void(const string &)> on_close);

  void Run();
  void Stop();

private:
  client m_endpoint;
  websocketpp::connection_hdl m_hdl;
  thread m_thread;

  function<void()> m_on_open;
  function<void(const string &)> m_on_message;
  function<void(const vector<uint8_t> &)> m_on_binary_message;
  function<void(const string &)> m_on_fail;
  function<void(const string &)> m_on_close;
};

#endif // CLIENT_H_
