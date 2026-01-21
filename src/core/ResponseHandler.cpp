#include "ResponseHandler.h"

using json = nlohmann::json;

void ResponseHandler::display(const json& response) {
    try {    
        if (response.contains("result") && response["result"].is_array()){

            if(response["result"][0].contains("order_id")){
                
                cout << left << setw(20) << "\nOrder ID" 
                 << left << setw(20) << "State" 
                 << left << setw(20) << "Instrument" 
                 << left << setw(20) << "Direction" 
                 << left << setw(20) << "Amount" 
                 << left << setw(20) << "Price" << endl;

                for(const auto& result : response["result"]){
                    cout << left << setw(20) << result["order_id"].get<string>() 
                         << left << setw(20) << result["order_state"].get<string>() 
                         << left << setw(20) << result["instrument_name"].get<string>() 
                         << left << setw(20) << result["direction"].get<string>()  
                         << left << setw(20) << result["amount"].get<double>() 
                         << left << setw(20) << result["price"].get<double>()  << endl;
                }
            } else {
                for(const auto& result : response["result"]){
                    cout << result.dump(4) << endl;  
                }
            }
            
        } else if (response.contains("result") && response["result"].is_object()){

            if (response["result"].contains("order")) {
                
                cout << left << setw(20) << "\nOrder ID" 
                 << left << setw(20) << "State" 
                 << left << setw(20) << "Instrument" 
                 << left << setw(20) << "Direction" 
                 << left << setw(20) << "Amount" 
                 << left << setw(20) << "Price" << endl;
                    
                const auto& result = response["result"]["order"];
                cout << left << setw(20) << result["order_id"].get<string>() 
                    << left << setw(20) << result["order_state"].get<string>()
                    << left << setw(20) << result["instrument_name"].get<string>()
                    << left << setw(20) << result["direction"].get<string>() 
                    << left << setw(20) << result["amount"].get<double>() 
                    << left << setw(20) << result["price"].get<double>() << endl;

            } else if(response["result"].contains("order_id")) {
                    
                cout << left << setw(20) << "\nOrder ID" 
                     << left << setw(20) << "State" 
                     << left << setw(20) << "Instrument" 
                     << left << setw(20) << "Direction" 
                     << left << setw(20) << "Amount" 
                     << left << setw(20) << "Price" << endl;

                const auto& result = response["result"];
                cout << left << setw(20) << result["order_id"].get<string>() 
                    << left << setw(20) << result["order_state"].get<string>() 
                    << left << setw(20) << result["instrument_name"].get<string>() 
                    << left << setw(20) << result["direction"].get<string>() 
                    << left << setw(20) << result["amount"].get<double>()  
                    << left << setw(20) << result["price"].get<double>()  << endl;  
            } else {
                // Print Order Book
                // cout << response["result"].dump(4);
                cout << left << setw(10) << "\nBids: " << endl;
                if(response["result"].contains("bids") && !response["result"]["bids"].is_null()){
                    cout << left << setw(20) << "Price"
                         << left << setw(20) << "Amount" << endl;
                    const auto& bids = response["result"]["bids"];
                    for (const auto& bid : bids){
                        cout << left << setw(20) << bid[0].get<double>()
                             << left << setw(20) << bid[1].get<double>() << endl;
                }
                }

                cout << left << setw(10) << "\nAsks: " << endl;
                if(response["result"].contains("asks") && !response["result"]["asks"].is_null()){
                    cout << left << setw(20) << "Price"
                         << left << setw(20) << "Amount" << endl;
                    const auto& asks = response["result"]["asks"];
                    for (const auto& ask : asks){
                        cout << left << setw(20) << ask[0].get<double>()
                             << left << setw(20) << ask[1].get<double>() << endl;
                }
                }
                
            }
        
        } else if(response.contains("params") && response["params"].contains("data")) {
                cout << "\nOrderbook update: " << endl;
                if(response["params"]["data"].contains("asks")){
                    cout << "Asks: \t" << endl;
                    for(const auto& ask : response["params"]["data"]["asks"]){
                        cout << left << setw(20) << ask[0].get<string>()
                            << left << setw(20) << ask[1].get<double>()
                            << left << setw(20) << ask[1].get<double>() << endl;
                    }
                }
                if(response["params"]["data"].contains("bids")){
                    cout << "Bids: \t" << endl;
                    for(const auto& bid : response["params"]["data"]["bids"]){
                        cout << left << setw(20) << bid[0].get<string>()
                            << left << setw(20) << bid[1].get<double>()
                            << left << setw(20) << bid[1].get<double>() << endl;
                    }
                }
                
        } else if(response.contains("error") && !response["error"].is_null()){
            auto code = response["error"]["code"];
            cerr << "[API Error] " << code << "\t" << response["error"]["message"] << endl;

        } else {
            cerr << response.dump(2) << endl;
            return;
        }

    } catch(const json::exception& e){
        throw runtime_error("JSON parsing error: " + string(e.what()));

    } catch(const std::exception& e){
        throw runtime_error("Error displaying response: " + string(e.what()));
    } 
}