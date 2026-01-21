#include "./src/core/TradingServer.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

void loadEnv(const string& filepath = ".env") {
    ifstream file(filepath);

    if(!file.is_open()){
        cerr << "Cannot open file" << filepath << endl;
        return;
    }

    string line;
    while(getline(file, line)) {
        if(line.empty() || line[0]=='#') continue;

        size_t pos = line.find('=');
        if(pos == string::npos) continue;

        string key = line.substr(0, pos);
        string value = line.substr(pos + 1);

        if(value.size() > 2 && value.front() == '"' && value.back() == '"') {
            value.substr(1, value.size()-2);
        }

        #ifdef _WIN32
            _putenv_s(key.c_str(), value.c_str());
        #else
            setenv(key.c_str(), value.c_str(), 1);
        #endif
    }
}

int main(){
    loadEnv();
    // ServerConfig config;
    // config.api_key = string(getenv("DERIBIT_API_KEY"));
    // config.api_secret = string(getenv("DERIBIT_API_SECRET"));

    TradingServer trading_server;
    trading_server.initialize();
    trading_server.runInteractive();

    return 0;
}