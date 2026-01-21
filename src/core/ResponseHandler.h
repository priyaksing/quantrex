#pragma once
#include <nlohmann/json.hpp>
#include <iostream>

using namespace std;
using json = nlohmann::json;

class ResponseHandler {
    public:
        void display(const json& response);
};