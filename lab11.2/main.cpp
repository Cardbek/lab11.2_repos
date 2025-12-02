#include <iostream>
#include "functions.h"

using namespace std;

int main() {
    system("chcp 1251 > nul");

    const string fileIn = "t1.txt";
    const string fileOut = "t2.txt";

    // 1. Створюємо файл з текстом
    // Багато пробілів на початку, всередині та в кінці
    CreateFile(fileIn, "   Hello    1     23     World   ");

    cout << "Original file created: '" << fileIn << "'" << endl;

    // 2. Виконуємо обробку
    if (ProcessAndTrimSpaces(fileIn, fileOut)) {
        cout << "Processing complete. Check '" << fileOut << "'" << endl;

        // 3. Перевіряємо результат
        string result = ReadFileContent(fileOut);
        cout << "Result content: [" << result << "]" << endl;
        // Дужки [] допоможуть побачити, чи немає зайвих пробілів по краях
    }
    else {
        cerr << "Error processing files!" << endl;
    }

    return 0;
}