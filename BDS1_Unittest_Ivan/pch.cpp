#include "pch.h"
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest_BaseConvert
{
    TEST_CLASS(UnitTest_BaseConvert)
    {
    public:

        // ---------------- TRANSLATION 单数字测试 ----------------
        TEST_METHOD(TestNumber_101) {
            double d = BaseConvert::toDecimal("101", 2);
            Logger::WriteMessage(("TRANSLATION: 101 base2 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(5.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_1A) {
            double d = BaseConvert::toDecimal("1A", 16);
            Logger::WriteMessage(("TRANSLATION: 1A base16 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(26.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_17) {
            double d = BaseConvert::toDecimal("17", 8);
            Logger::WriteMessage(("TRANSLATION: 17 base8 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(15.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_3_25) {
            double d = BaseConvert::toDecimal("3.25", 10);
            Logger::WriteMessage(("TRANSLATION: 3.25 base10 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(3.25, d, 1e-3);
        }

        TEST_METHOD(TestNumber_FF) {
            double d = BaseConvert::toDecimal("FF", 16);
            Logger::WriteMessage(("TRANSLATION: FF base16 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(255.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_7F) {
            double d = BaseConvert::toDecimal("7F", 16);
            Logger::WriteMessage(("TRANSLATION: 7F base16 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(127.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_100) {
            double d = BaseConvert::toDecimal("100", 10);
            Logger::WriteMessage(("TRANSLATION: 100 base10 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(100.0, d, 1e-3);
        }

        TEST_METHOD(TestNumber_12_5) {
            double d = BaseConvert::toDecimal("12.5", 10);
            Logger::WriteMessage(("TRANSLATION: 12.5 base10 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(12.5, d, 1e-3);
        }

        TEST_METHOD(TestNumber_1F_8) {
            double d = BaseConvert::toDecimal("1F.8", 16);
            Logger::WriteMessage(("TRANSLATION: 1F.8 base16 -> " + std::to_string(d)).c_str());
            Assert::AreEqual(31.5, d, 1e-3);
        }

        // 超出进制 ERROR 测试
        TEST_METHOD(TestNumber_Error_15_base3) {
            try {
                double d = BaseConvert::toDecimal("15", 3);
                Logger::WriteMessage("ERROR: 15 in base3 did not throw");
                Assert::Fail();
            }
            catch (...) {
                Logger::WriteMessage("正确捕获 ERROR: 15 in base3");
            }
        }

        // ---------------- EXPRESSION 测试（目标进制非10） ----------------
        TEST_METHOD(TestExpr_4_plus_4_plus_4_base16) {
            int base = 16;
            double result = BaseConvert::calc(4, '+', BaseConvert::calc(4, '+', 4));
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: 4+4+4 base16 -> " + resStr).c_str());
            Assert::AreEqual(std::string("C"), resStr);
        }

        TEST_METHOD(TestExpr_3_plus_4_mul_2_base2) {
            int base = 2;
            double result = BaseConvert::calc(3, '+', BaseConvert::calc(4, '*', 2));
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: 3+4*2 base2 -> " + resStr).c_str());
            Assert::AreEqual(std::string("1011"), resStr);
        }

        TEST_METHOD(TestExpr_A_plus_5_base16) {
            int base = 16;
            double result = BaseConvert::calc(10, '+', 5);
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: A+5 base16 -> " + resStr).c_str());
            Assert::AreEqual(std::string("F"), resStr);
        }

        TEST_METHOD(TestExpr_7_minus_3_base8) {
            int base = 8;
            double result = BaseConvert::calc(7, '-', 3);
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: 7-3 base8 -> " + resStr).c_str());
            Assert::AreEqual(std::string("4"), resStr);
        }

        TEST_METHOD(TestExpr_101_plus_10_base2) {
            int base = 2;
            double result = BaseConvert::calc(5, '+', 2);
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: 101+10 base2 -> " + resStr).c_str());
            Assert::AreEqual(std::string("111"), resStr);
        }

        TEST_METHOD(TestExpr_3_mul_7_plus_14_base16) {
            int base = 16;
            double result = BaseConvert::calc(BaseConvert::calc(3, '*', 7), '+', 14);
            std::string resStr = BaseConvert::fromDecimal(result, base);
            Logger::WriteMessage(("EXPRESSION: 3*7+14 base16 -> " + resStr).c_str());
            Assert::AreEqual(std::string("23"), resStr);
        }
    };
}