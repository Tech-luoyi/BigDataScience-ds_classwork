#include "pch.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        if (line == "TRANSLATION") {
            int base_from, base_to;
            std::string number;
            std::cin >> base_from >> number >> base_to;
            try {
                double dec = BaseConvert::toDecimal(number, base_from);
                std::string res = BaseConvert::fromDecimal(dec, base_to);
                std::cout << res << std::endl;
            }
            catch (...) {
                std::cout << "ERROR" << std::endl;
            }
            std::cin.ignore(); 
        }
        else if (line == "EXPRESSION") {
            int base;
            std::cin >> base;  
            std::cin.ignore(); 

            std::vector<std::string> tokens;
            while (std::getline(std::cin, line) && !line.empty()) {
                tokens.push_back(line);  
            }

            try {
                // 先处理 * /
                std::vector<std::string> temp;
                for (size_t i = 0; i < tokens.size(); ++i) {
                    if (tokens[i] == "*" || tokens[i] == "/") {
                        double left = BaseConvert::toDecimal(temp.back(), base);
                        temp.pop_back();
                        double right = BaseConvert::toDecimal(tokens[i + 1], base);
                        double val = BaseConvert::calc(left, tokens[i][0], right);
                        temp.push_back(BaseConvert::fromDecimal(val, base));
                        ++i;
                    }
                    else {
                        temp.push_back(tokens[i]);
                    }
                }

                // 再处理 + -
                double result = BaseConvert::toDecimal(temp[0], base);
                for (size_t j = 1; j + 1 < temp.size(); j += 2) {
                    char op = temp[j][0];
                    double num = BaseConvert::toDecimal(temp[j + 1], base);
                    result = BaseConvert::calc(result, op, num);
                }

                std::string out = BaseConvert::fromDecimal(result, base);
                std::cout << out << std::endl;
            }
            catch (...) {
                std::cout << "ERROR" << std::endl;
            }
        }
    }
    return 0;
}