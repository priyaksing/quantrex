#include "OrderManager.h"
#include <iostream>
using namespace std;

OrderManager::OrderManager(NetworkClient& network_client, ResponseHandler& response_handler) : network_client(network_client), response_handler(response_handler) {}

// void OrderManager::fetch_response() {
//     network_client.read_message([this](const json& response) {
//         response_handler.display(response);
//     });
// }

void OrderManager::onInboundMessage(const json& msg) {
    if(msg.contains("id")) {
        metrics.stop(msg["id"]);
    }
    response_handler.display(msg);
}

void OrderManager::place_order(string& instrument, string& direction, double amount, double price) {
    int requestId = nextRequestId++;

    json request = {
        {"jsonrpc", "2.0"},
        {"id", requestId},
        {"method",  direction == "buy" ? "/private/buy" : "/private/sell"},
        {"params", {
            {"instrument_name", instrument},
            {"amount", amount},
            {"price", price}
    }}};

    metrics.begin(requestId, "Order Placement");
    network_client.send_message(request);
    // fetch_response();
}

void OrderManager::modify_order(string& order_id, double amount, double price){
    json request = {
        {"jsonrpc", "2.0"},
        {"method",  "/private/edit"},
        {"params", {
            {"order_id", order_id},
            {"amount", amount},
            {"price", price}
    }}};

    network_client.send_message(request);
    // fetch_response();
}

void OrderManager::cancel_order(string& order_id){
    json request = {
        {"jsonrpc", "2.0"},
        {"method",  "/private/cancel"},
        {"params", {
            {"order_id", order_id},
    }}};

    network_client.send_message(request);
    // fetch_response();
}

void OrderManager::get_orderbook(string& instrument) {
    json request = {
        {"jsonrpc", "2.0"},
        {"method",  "/public/get_order_book"},
        {"params", {
            {"instrument_name", instrument},
    }}};

    network_client.send_message(request);
    // fetch_response();
}

void OrderManager::view_current_positions() {
    int requestId = nextRequestId++;

    json request = {
        {"jsonrpc", "2.0"},
        {"id", requestId},
        {"method",  "/private/get_positions"}
    };

    metrics.begin(requestId, "Market Data Processing");
    network_client.send_message(request);
}

void OrderManager::get_open_orders() {
    json request = {
            {"jsonrpc", "2.0"},
            {"method",  "/private/get_open_orders"}
    };

    network_client.send_message(request);
}

void OrderManager::stream_orderbook(string& instrument) {
    char input;
    json request = {
        {"jsonrpc", "2.0"},
        {"id", 5},
        {"method", "public/subscribe"},
        {"params", { {"channels", {"book." + instrument + ".raw"} } }}
    };

    network_client.send_message(request);
}