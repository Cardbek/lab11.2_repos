#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include <cstdio> 
#include "../lab11.2/functions.h"
#include "../lab11.2/functions.cpp"
#include "../lab11.2/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        // Тест 1: Звичайний сценарій (багато пробілів всюди)
        TEST_METHOD(TestNormalProcessing)
        {
            string in = "test1_in.txt";
            string out = "test1_out.txt";

            // Вхід: "   Alpha    Beta   Gamma   "
            CreateFile(in, "   Alpha    Beta   Gamma   ");

            bool res = ProcessAndTrimSpaces(in, out);
            Assert::IsTrue(res);

            string content = ReadFileContent(out);

            // Очікуємо: "Alpha Beta Gamma"
            Assert::AreEqual(string("Alpha Beta Gamma"), content);

            remove(in.c_str()); remove(out.c_str());
        }

        // Тест 2: Файл лише з пробілів (має стати пустим)
        TEST_METHOD(TestOnlySpaces)
        {
            string in = "test2_in.txt";
            string out = "test2_out.txt";

            CreateFile(in, "          ");

            ProcessAndTrimSpaces(in, out);
            string content = ReadFileContent(out);

            Assert::AreEqual(string(""), content);

            remove(in.c_str()); remove(out.c_str());
        }

        // Тест 3: Чистий файл без зайвих пробілів (має не змінитися)
        TEST_METHOD(TestCleanFile)
        {
            string in = "test3_in.txt";
            string out = "test3_out.txt";
            string text = "Simple clean text";

            CreateFile(in, text);

            ProcessAndTrimSpaces(in, out);
            string content = ReadFileContent(out);

            Assert::AreEqual(text, content);

            remove(in.c_str()); remove(out.c_str());
        }

        // Тест 4: Перевірка "Space Pending" логіки
        // (Чи не вставить вона пробіл, якщо після пробілів йде кінець файлу)
        TEST_METHOD(TestTrailingSpaces)
        {
            string in = "test4_in.txt";
            string out = "test4_out.txt";

            // "Word   " -> "Word"
            CreateFile(in, "Word   ");

            ProcessAndTrimSpaces(in, out);
            string content = ReadFileContent(out);

            Assert::AreEqual(string("Word"), content);

            remove(in.c_str()); remove(out.c_str());
        }
    };
}