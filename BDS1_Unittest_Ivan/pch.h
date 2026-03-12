#pragma once
#include <string>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <vector>
#include <iomanip>

namespace BaseConvert {

    inline double toDecimal(const std::string& numStr, int base) {
        if (base < 2 || base > 16) throw std::invalid_argument("Base must be between 2 and 16");
        size_t dotPos = numStr.find('.');
        double result = 0.0;
        std::string intPart = (dotPos == std::string::npos) ? numStr : numStr.substr(0, dotPos);
        int power = 0;
        for (int i = intPart.size() - 1; i >= 0; --i) {
            char c = intPart[i];
            int val = 0;
            if (c >= '0' && c <= '9') val = c - '0';
            else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
            else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
            else throw std::invalid_argument("Invalid character in number string");
            if (val >= base) throw std::invalid_argument("Digit out of range for base");
            result += val * std::pow(base, power++);
        }
        if (dotPos != std::string::npos) {
            std::string fracPart = numStr.substr(dotPos + 1);
            double baseFactor = base;
            for (char c : fracPart) {
                int val = 0;
                if (c >= '0' && c <= '9') val = c - '0';
                else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
                else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
                else throw std::invalid_argument("Invalid character in number string");
                if (val >= base) throw std::invalid_argument("Digit out of range for base");
                result += val / baseFactor;
                baseFactor *= base;
            }
        }
        return result;
    }

    inline std::string fromDecimal(double num, int base) {
        if (base < 2 || base > 16) throw std::invalid_argument("Base must be between 2 and 16");
        long long intPart = static_cast<long long>(num);
        double fracPart = num - intPart;

        std::string intStr;
        if (intPart == 0) intStr = "0";
        while (intPart > 0) {
            int rem = intPart % base;
            intStr += (rem < 10) ? ('0' + rem) : ('A' + rem - 10);
            intPart /= base;
        }
        std::reverse(intStr.begin(), intStr.end());

        std::stringstream ss;
        ss << std::fixed << std::setprecision(3);

        if (fracPart > 1e-12) {
            int digits = 3;
            while (digits-- > 0) {
                fracPart *= base;
                int digit = static_cast<int>(fracPart);
                ss << ((digit < 10) ? ('0' + digit) : ('A' + digit - 10));
                fracPart -= digit;
            }
            return intStr + "." + ss.str();
        }
        else {
            return intStr;
        }
    }

    inline double calc(double a, char op, double b) {
        switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) throw std::runtime_error("Division by zero");
            return a / b;
        default: throw std::invalid_argument("Invalid operator");
        }
    }
}