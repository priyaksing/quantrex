#pragma once
#include "../network/NetworkClient.h"
#include "OrderManager.h"
#include "ResponseHandler.h"
using namespace std;

struct ServerConfig {
    string api_key;
    string api_secret;
    string host = "test.deribit.com";
    string path = "/ws/api/v2";
};

class TradingServer {
    private:
        ServerConfig config;
        Metrics metrics;
        unique_ptr<NetworkClient> network_client;
        unique_ptr<OrderManager> order_manager;
        unique_ptr<ResponseHandler> response_handler;
        thread networkThread;

        void authenticate();
        
    public:
        TradingServer();
        ~TradingServer();

        void initialize();
        void runInteractive();
        void shutdown();
    };
