#pragma once

#include <iostream>
#include <string>
#include <queue>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <chrono>
#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/stream.hpp>

using namespace std;
using json = nlohmann::json;
namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = boost::asio::ip::tcp;

class NetworkClient {
    private:
        net::io_context io_context;
        ssl::context ssl_context;
        websocket::stream<beast::ssl_stream<tcp::socket>> ws;
        beast::flat_buffer buffer;
        
        string host;
        string path;
        boost::system::error_code error;
        function<void (const json&)> messageHandler;
        queue<string> outboundQueue;
        queue<json> inboundQueue;
        mutex outboundMutex, inboundMutex;
        bool writeInProgress = false;

    public:
        NetworkClient(const string& host, const string& path);
        ~NetworkClient();
        bool connect();
        void run();
        void send_message(const json& msg);
        void start_read();
        void get_message();
        void start_write();
        void setMessageHandler(function<void (const json&)> handler);
        void close();
};