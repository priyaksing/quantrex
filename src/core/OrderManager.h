#pragma once
#include "../network/NetworkClient.h"
#include "../utils/Metrics.h"
#include "ResponseHandler.h"
using namespace std;

class OrderManager {
    private:
        NetworkClient& network_client;
        ResponseHandler& response_handler;
        Metrics metrics;
        int nextRequestId = 0;

        void fetch_response();

    public:
        OrderManager(NetworkClient& network_client, ResponseHandler& response_handler);
        void onInboundMessage(const json& msg);

        void place_order(string& instrument, string& direction, double amount, double price);
        void modify_order(string& order_id, double amount, double price);
        void cancel_order(string& order_id);
        void get_orderbook(string& instrument);
        void view_current_positions();
        void get_open_orders();
        void stream_orderbook(string& instrument);
};