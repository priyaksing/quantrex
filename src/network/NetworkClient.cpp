#include "NetworkClient.h"
#include<iostream>
#include<string>
using namespace std;

NetworkClient::NetworkClient(const string& host, const string& path)
 :  ssl_context(ssl::context::tlsv12_client),
    ws(io_context, ssl_context), 
    host(host), 
    path(path) {
    ssl_context.set_default_verify_paths();
    ssl_context.set_verify_mode(ssl::verify_peer);
}   

NetworkClient::~NetworkClient(){
    close();
}

bool NetworkClient::connect(){
    try {
        if(host.empty() || path.empty()) {
            cout << "[ERROR] Host or path is empty" << endl;
        }
        tcp::resolver resolver{io_context};
        auto const results = resolver.resolve(host, "443");
        
        // Connect
        beast::get_lowest_layer(ws).connect(*results.begin(), error);
        if(error){
            throw runtime_error(error.value() + " Connection error: \n" + error.message());
        }
        
        SSL_set_tlsext_host_name(ws.next_layer().native_handle(), host.c_str());

        // SSL handshake
        ws.next_layer().handshake(ssl::stream_base::client, error);
        if(error){
            throw runtime_error(error.value() + " SSL Handshake error: \n" + error.message());
        }
        
        // Websocket handshake
        ws.handshake(host, path, error);
        if(error){
            throw runtime_error(error.value() + " Websocket handshake error: \n" + error.message());
        }
        return true;

    } catch(const exception& e) {      
        cerr << "[NetworkClient] Connection error: " << e.what() << endl;
        return false;
    }
}

void NetworkClient::send_message(const json& msg){
    {
        lock_guard<mutex> lock(outboundMutex);
        outboundQueue.push(msg.dump());
    }

    if(!writeInProgress) {
        writeInProgress = true;
        start_write();
    }     
}

void NetworkClient::start_write() {
    try 
    {
        string message;
        {
            lock_guard<mutex> lock(outboundMutex);
            if(outboundQueue.empty()) {
                writeInProgress = false;
                return;
            }
            message = move(outboundQueue.front());
            outboundQueue.pop();
        }
        // cerr << "[SEND] " << message << endl;
        ws.async_write(net::buffer(message), 
            [this](error_code error, size_t){
                if(error) {
                    cerr << "[Send Error] " << error.message() << endl;
                };
                start_write();
        });

    } catch(const exception& e){
        cerr << "[NetworkClient] Send error: " << e.what() << endl;
    } 
}

void NetworkClient::setMessageHandler(function<void (const json&)> handler) {
    messageHandler = handler;
}

void NetworkClient::get_message() {
    // cerr << "[ASYNC READ STARTED]" << endl;
    ws.async_read(buffer, [this](error_code ec, size_t) {
        if(!error) 
        {
            auto text = beast::buffers_to_string(buffer.data());
            buffer.consume(buffer.size());
            json msg = json::parse(text, nullptr, false);

            if(msg.is_discarded()) {
                cerr << "[WARN] Discarded message" << text << endl;
                get_message();
                return;
            }
            if(!msg.is_null()) {
                messageHandler(msg);
            }
            // cerr << "[READ RECEIVED] " << msg << endl;
            get_message();
        }
        else {
            cerr << "[Read Error] " << error.message() << endl;
        }
    });
}

// void NetworkClient::onRead(){
//     cerr << "[READ WAITING]" << endl;
    
//     ws.async_read(buffer, [this](error_code error, size_t) {
//         if(!error) {
//             auto text = beast::buffers_to_string(buffer.data());
//             buffer.consume(buffer.size());
//             json msg = json::parse(text, nullptr, false);
//             if(!msg.is_null()) {
//                 messageHandler(msg);
//             }
//             cerr << "[READ RECEIVED] " << msg << endl;
//             get_message();
//         }
//         else {
//             cerr << "[Read Error] " << error.message() << endl;
//         }
//     });
// }

void NetworkClient::run() {
    // cerr << "[NETWORK] Running io_context" << endl;
    io_context.run();
}

void NetworkClient::close(){
    ws.close(websocket::close_code::normal);
    io_context.stop();
}