#include "client.h"

using namespace std;

WebSocketClient::WebSocketClient() {
  m_endpoint.clear_access_channels(websocketpp::log::alevel::all);
  m_endpoint.clear_error_channels(websocketpp::log::elevel::all);

  m_endpoint.init_asio();
  m_endpoint.start_perpetual();

  m_thread = thread(&client::run, &m_endpoint);
}

WebSocketClient::~WebSocketClient() {
  m_endpoint.stop_perpetual();

  if (m_hdl.lock()) {
    websocketpp::lib::error_code ec;
    m_endpoint.close(m_hdl, websocketpp::close::status::going_away, "", ec);
  }

  if (m_thread.joinable()) {
    m_thread.join();
  }
}

void WebSocketClient::Connect(const string &uri) {
  websocketpp::lib::error_code ec;
  client::connection_ptr con = m_endpoint.get_connection(uri, ec);

  if (ec) {
    if (m_on_fail)
      m_on_fail("Connect initialization error: " + ec.message());
    return;
  }

  m_hdl = con->get_handle();

  con->set_open_handler([this](websocketpp::connection_hdl hdl) {
    if (m_on_open)
      m_on_open();
  });

  con->set_fail_handler([this](websocketpp::connection_hdl hdl) {
    client::connection_ptr con = m_endpoint.get_con_from_hdl(hdl);
    if (m_on_fail)
      m_on_fail("Connection failed: " + con->get_ec().message());
  });

  con->set_message_handler(
      [this](websocketpp::connection_hdl hdl, client::message_ptr msg) {
        if (msg->get_opcode() == websocketpp::frame::opcode::binary) {
          if (m_on_binary_message) {
            const string &payload = msg->get_payload();
            vector<uint8_t> data(payload.begin(), payload.end());
            m_on_binary_message(data);
          }
        } else {
          if (m_on_message)
            m_on_message(msg->get_payload());
        }
      });

  con->set_close_handler([this](websocketpp::connection_hdl hdl) {
    if (m_on_close)
      m_on_close("Connection closed");
  });

  m_endpoint.connect(con);
}

void WebSocketClient::Close() {
  websocketpp::lib::error_code ec;
  m_endpoint.close(m_hdl, websocketpp::close::status::normal, "", ec);
  if (ec) {
    if (m_on_fail)
      m_on_fail("Error closing connection: " + ec.message());
  }
}

void WebSocketClient::Send(const string &message) {
  websocketpp::lib::error_code ec;
  m_endpoint.send(m_hdl, message, websocketpp::frame::opcode::text, ec);
  if (ec) {
    if (m_on_fail)
      m_on_fail("Error sending message: " + ec.message());
  }
}

void WebSocketClient::SendBinary(const vector<uint8_t> &data) {
  websocketpp::lib::error_code ec;
  string binary_str(data.begin(), data.end());
  m_endpoint.send(m_hdl, binary_str, websocketpp::frame::opcode::binary, ec);
  if (ec) {
    if (m_on_fail)
      m_on_fail("Error sending binary message: " + ec.message());
  }
}

void WebSocketClient::SetOnOpen(function<void()> on_open) {
  m_on_open = on_open;
}

void WebSocketClient::SetOnMessage(function<void(const string &)> on_message) {
  m_on_message = on_message;
}

void WebSocketClient::SetOnBinaryMessage(
    function<void(const vector<uint8_t> &)> on_binary_message) {
  m_on_binary_message = on_binary_message;
}

void WebSocketClient::SetOnFail(function<void(const string &)> on_fail) {
  m_on_fail = on_fail;
}

void WebSocketClient::SetOnClose(function<void(const string &)> on_close) {
  m_on_close = on_close;
}

void WebSocketClient::Run() {
  // Already running in thread
}

void WebSocketClient::Stop() { m_endpoint.stop_perpetual(); }
