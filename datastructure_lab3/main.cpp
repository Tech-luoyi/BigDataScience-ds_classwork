#include <iostream>
#include <fstream>
#include "json.hpp"
#include "BaseConvert.h"

using json = nlohmann::json;
using namespace std;

// 判断输入是否"规范"：只含ASCII可打印字符，无全角、无中文
bool isCleanInput(const string& s) {
    for (unsigned char c : s) {
        if (c > 127) return false;  // 非ASCII
    }
    // 不允许连续空格夹在数字中（允许操作符间空格）
    // 简单判断：去掉首尾空白后，中间不能有连续两个空格
    // 更严格：数字和操作符之间最多一个空格
    return true;
}

int main() {
    ifstream f("all_cases.json");
    if (!f.is_open()) {
        cout << "Cannot open all_cases.json\n";
        return 1;
    }

    json data;
    try {
        f >> data;
    } catch (const exception& e) {
        cout << "JSON parse error: " << e.what() << "\n";
        return 1;
    }

    int pass = 0, total = 0;

    for (int i = 0; i < (int)data.size(); i++) {
        try {
            auto& test = data[i];

            string type     = test["type"].get<string>();
            int    inBase   = test["input_base"].get<int>();
            string input    = test["input_number"].get<string>();
            int    outBase  = test["output_base"].get<int>();
            string expected = test["output_number"].get<string>();

            total++;
            if (!isCleanInput(input)) continue;

            
            bool expectError = (expected == "ERROR");

            try {
                double val;
                if (type == "EXPRESSION") {
                    val = bc::eval(input, inBase);
                } else if (type == "TRANSLATION") {
                    val = bc::toD(input, inBase);
                } else {
                    continue;
                }

                string out = bc::fromD(val, outBase);

                if (expectError) {
                    cout << "[FAIL #" << i << "] expected ERROR but got: " << out
                         << "  (input=" << input << ")\n";
                } else if (out == expected) {
                    pass++;
                } else {
                    cout << "[FAIL #" << i << "] "
                         << input << " (base " << inBase << " -> " << outBase << ")"
                         << " => " << out
                         << "  (expected " << expected << ")\n";
                }

            } catch (const exception& e) {
                if (expectError) {
                    pass++;
                } else {
                    cout << "[ERR  #" << i << "] "
                         << input << " base" << inBase << "->base" << outBase
                         << "  expected=" << expected
                         << "  what=" << e.what() << "\n";
                }
            }

        } catch (const exception& e) {
            cout << "[JSON_ERR #" << i << "] " << e.what() << "\n";
        }
    }

    cout << "\n====================\n";
    cout << "Passed: " << pass << " / " << total << endl;
    cout << "====================\n";
    system("Pause");
    return 0;
}