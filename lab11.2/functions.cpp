#include <iostream>
#include <fstream>
#include <string>
#include "functions.h"

using namespace std;

void CreateFile(const string& fileName, const string& content) {
    ofstream file(fileName);
    if (file.is_open()) {
        file << content;
        file.close();
    }
}

string ReadFileContent(const string& fileName) {
    ifstream file(fileName);
    if (!file.is_open()) return "";

    // «читуЇмо весь вм≥ст файлу у р€док (через ≥тератори)
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());

    file.close();
    return content;
}

bool ProcessAndTrimSpaces(const string& inputFile, const string& outputFile) {
    ifstream in(inputFile);
    if (!in.is_open()) return false;

    ofstream out(outputFile);
    if (!out.is_open()) {
        in.close();
        return false;
    }

    char ch;
    bool foundFirstChar = false; // „и зустр≥ли вже першу л≥теру (щоб ≥гнорувати проб≥ли на початку)
    bool spacePending = false;   // „и потр≥бно поставити проб≥л перед наступним словом


    while (in.get(ch)) {
        if (ch == ' ') {
            // якщо це проб≥л, ми не пишемо його одразу.
            // якщо ми вже почали писати слова (foundFirstChar == true), 
            // то запам'€товуЇмо, що треба буде поставити розд≥льник.
            if (foundFirstChar) {
                spacePending = true;
            }
        }
        else {
            // ÷е не проб≥л (буква, цифра тощо)

            // 1. якщо вис≥в "борг" по проб≥лу - пишемо його зараз
            if (spacePending) {
                out.put(' ');
                spacePending = false;
            }

            // 2. ѕишемо сам символ
            out.put(ch);
            foundFirstChar = true;
        }
    }

    // якщо файл зак≥нчивс€, а spacePending == true, ми н≥чого не дописуЇмо.
    // ÷е автоматично видал€Ї проб≥ли в к≥нц≥ файлу.

    in.close();
    out.close();
    return true;
}