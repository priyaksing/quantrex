#include "TradingServer.h"
#include <iostream>
using namespace std;

TradingServer::TradingServer() {
    config.api_key = string(getenv("DERIBIT_API_KEY"));
    config.api_secret = string(getenv("DERIBIT_API_SECRET"));
    response_handler = make_unique<ResponseHandler>();
}

TradingServer::~TradingServer(){
    if(network_client) {
        network_client->close();
    }

    if(networkThread.joinable()) {
        networkThread.join();
    }
}

void TradingServer::initialize(){
    network_client = make_unique<NetworkClient>(config.host, config.path);
    network_client->connect();
    order_manager = make_unique<OrderManager>(*network_client, *response_handler);

    network_client->setMessageHandler(
        [this](const json& msg) {
            order_manager->onInboundMessage(msg);
        }
    );

    networkThread = thread([this]() {
        network_client->run();
    });

    network_client->get_message();
    authenticate();
}

void TradingServer::shutdown() {
    if(network_client) {
        network_client->close();
    }

    if(networkThread.joinable()) {
        networkThread.join();
    }
}

void TradingServer::authenticate()
{
    // cerr << "[TRADING] Authenticate" << endl;

    json auth = {
        {"jsonrpc", "2.0"},
        {"method", "public/auth"},
        {"params", {
            {"grant_type", "client_credentials"},
            {"client_id", config.api_key},
            {"client_secret", config.api_secret}
        }}
    };

    network_client->send_message(auth);
}

void TradingServer::runInteractive() {
    string instrument, direction, order_id;
    double amount, price;
    int choice;

    do {
        cout << "\nEnter your choice:" << endl;
        cout << "1. Place order" << endl;
        cout << "2. Modify order" << endl;
        cout << "3. Cancel order" << endl;
        cout << "4. Get Orderbook" << endl;
        cout << "5. View Current Positions" << endl;
        cout << "6. Stream Orderbook/Subscribe" << endl;
        cout << "7. Exit" << endl;
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Instrument: \t";
            cin >> instrument;
            cout << "Enter direction (Buy/Sell): \t";
            cin >> direction;
            cout << "Enter amount of instruments: \t";
            cin >> amount;
            cout << "Enter price: \t";
            cin >> price;
            order_manager->place_order(instrument, direction, amount, price);
            break;

        case 2: {
            order_manager->get_open_orders();
            cout << "Enter the Order ID: \t";
            cin >> order_id;
            cout << "Enter modified amount: \t";
            cin >> amount;
            cout << "Enter modified price: \t";
            cin >> price;

            order_manager->modify_order(order_id, amount, price);
            break;
        }

        case 3: {
            order_manager->get_open_orders();
            cout << endl << "Enter Order ID: \t";
            cin >> order_id;
            order_manager->cancel_order(order_id);
            break;
        }

        case 4:
            cout << "Enter Instrument: \t";
            cin >> instrument;
            order_manager->get_orderbook(instrument);
            break;

        case 5:
            order_manager->view_current_positions();
            break;

        case 6:
            cout << "\n Enter the instrument you want to subscribe: " << endl;
            cin >> instrument;
            cout << "\n Press C or Space to stop streaming..." << endl;
            order_manager->stream_orderbook(instrument);
            break;
        
        case 7:
            cout << "\nExiting.." << endl;
            shutdown();
            break;
        
        default:
            cout << "Invalid choice, try again." << endl;
        }
    } while(choice != 7);

}
