#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>
#include <locale>
#include <cwctype>

using namespace std;

wstring alphabet = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

wstring utf8ToWide(string text)
{
    if (text.empty())
        return L"";

    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(),
        static_cast<int>(text.length()), NULL, 0);

    wstring result(size, L'\0');

    MultiByteToWideChar(CP_UTF8, 0, text.c_str(),
        static_cast<int>(text.length()), &result[0], size);

    return result;
}

string wideToUtf8(wstring text)
{
    if (text.empty())
        return "";

    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(),
        static_cast<int>(text.length()), NULL, 0, NULL, NULL);

    string result(size, '\0');

    WideCharToMultiByte(CP_UTF8, 0, text.c_str(),
        static_cast<int>(text.length()), &result[0], size, NULL, NULL);

    return result;
}

int findLetter(wchar_t c)
{
    for (size_t i = 0; i < alphabet.length(); i++)
    {
        if (alphabet[i] == towupper(c))
            return static_cast<int>(i);
    }

    return -1;
}

wstring vigenere(wstring text, wstring key, bool decrypt)
{
    size_t keyPos = 0;
    int alphabetSize = static_cast<int>(alphabet.length());

    for (size_t i = 0; i < text.length(); i++)
    {
        int pos = findLetter(text[i]);

        if (pos == -1)
            continue;

        int keyIndex = findLetter(key[keyPos % key.length()]);

        int newPos;

        if (decrypt)
            newPos = (pos - keyIndex + alphabetSize) % alphabetSize;
        else
            newPos = (pos + keyIndex) % alphabetSize;

        bool lower = (text[i] == towlower(text[i]));

        text[i] = alphabet[newPos];

        if (lower)
            text[i] = towlower(text[i]);

        keyPos++;
    }

    return text;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    locale::global(locale(""));

    wcout << L"Метод Виженера\n";
    wcout << L"1. Зашифровать файл\n";
    wcout << L"2. Расшифровать файл\n";

    int choice;
    wcin >> choice;
    wcin.ignore();

    string inputFile, outputFile, keyText;

    cout << "Введите имя исходного файла: ";
    getline(cin, inputFile);

    cout << "Введите имя выходного файла: ";
    getline(cin, outputFile);

    cout << "Введите ключ: ";
    getline(cin, keyText);

    wstring key = utf8ToWide(keyText);

    if (key.empty())
    {
        wcout << L"Ключ не может быть пустым!\n";
        return 0;
    }

    for (size_t i = 0; i < key.length(); i++)
    {
        if (findLetter(key[i]) == -1)
        {
            wcout << L"Ключ должен содержать только русские буквы!\n";
            return 0;
        }
    }

    if (choice != 1 && choice != 2)
    {
        wcout << L"Неверный выбор!\n";
        return 0;
    }

    ifstream file(inputFile, ios::binary);

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return 0;
    }

    string fileText((istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    file.close();

    wstring text = utf8ToWide(fileText);

    if (choice == 1)
        text = vigenere(text, key, false);
    else
        text = vigenere(text, key, true);

    ofstream outFile(outputFile, ios::binary);

    if (!outFile.is_open())
    {
        cout << "Ошибка создания файла!\n";
        return 0;
    }

    outFile << wideToUtf8(text);
    outFile.close();

    wcout << L"Готово! Результат сохранен.\n";

    return 0;
}
