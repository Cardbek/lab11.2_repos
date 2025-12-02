#pragma once
#include <string>

using namespace std;

// Створює файл із заданим вмістом (для підготовки даних)
void CreateFile(const string& fileName, const string& content);

// Зчитує весь файл у рядок (допоміжна функція для перевірки результату)
string ReadFileContent(const string& fileName);

// Основна функція: читає t1, форматує пробіли, записує у t2
// Повертає true, якщо операція успішна
bool ProcessAndTrimSpaces(const string& inputFile, const string& outputFile);