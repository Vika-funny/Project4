#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <iomanip>

using namespace std;

bool isUpperLatin(char c) {
    return c >= 'A' && c <= 'Z';
}

bool isLowerLatin(char c) {
    return c >= 'a' && c <= 'z';
}

bool isLatinLetter(char c) {
    return isUpperLatin(c) || isLowerLatin(c);
}

bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

char toLowerLatin(char c) {
    if (isUpperLatin(c)) return c + ('a' - 'A');
    return c;
}

char toUpperLatin(char c) {
    if (isLowerLatin(c)) return c - ('a' - 'A');
    return c;
}

bool isPunctuationChar(char c) {
    string punct = ".,!?;:-()\"'";
    for (int i = 0; i < (int)punct.length(); ++i) {
        if (punct[i] == c) return true;
    }
    return false;
}

vector<string> splitWordsManual(const string& text) {
    vector<string> words;
    string current = "";
    for (int i = 0; i < (int)text.length(); ++i) {
        char c = text[i];
        if (isLatinLetter(c) || isDigitChar(c)) {
            current += c;
        }
        else {
            if (!current.empty()) {
                words.push_back(current);
                current = "";
            }
        }
    }
    if (!current.empty()) {
        words.push_back(current);
    }
    return words;
}

void printWords(const vector<string>& words) {
    if (words.empty()) {
        cout << "(список слов пуст)" << endl;
        return;
    }
    for (int i = 0; i < (int)words.size(); ++i) {
        cout << words[i] << (i + 1 < (int)words.size() ? " " : "");
    }
    cout << endl;
}

string cleanSpaces(const string& text) {
    string res = "";
    int i = 0;
    int n = (int)text.length();

    while (i < n && text[i] == ' ') i++;

    bool prevSpace = false;
    for (; i < n; ++i) {
        char c = text[i];
        if (c == ' ') {
            prevSpace = true;
        }
        else {
            if (prevSpace && !isPunctuationChar(c)) {
                res += ' ';
            }
            res += c;
            prevSpace = false;
        }
    }
    return res;
}

string cleanPunctuation(const string& text) {
    string res = "";
    int n = (int)text.length();
    int i = 0;
    while (i < n) {
        if (i + 2 < n && text[i] == '.' && text[i + 1] == '.' && text[i + 2] == '.') {
            res += "...";
            i += 3;
            while (i < n && text[i] == '.') i++;
        }
        else if (isPunctuationChar(text[i])) {
            char p = text[i];
            res += p;
            i++;
            while (i < n && text[i] == p) i++;
        }
        else {
            res += text[i];
            i++;
        }
    }
    return res;
}

string fixTextCase(const string& text) {
    string res = text;
    bool inWord = false;
    for (int i = 0; i < (int)res.length(); ++i) {
        char c = res[i];
        if (isLatinLetter(c) || isDigitChar(c)) {
            if (!inWord) {
                if (isLowerLatin(c)) {
                    res[i] = toUpperLatin(c);
                }
                inWord = true;
            }
            else {
                if (isUpperLatin(c)) {
                    res[i] = toLowerLatin(c);
                }
            }
        }
        else {
            inWord = false;
        }
    }
    return res;
}

string editTextFull(const string& text) {
    string step1 = cleanSpaces(text);
    string step2 = cleanPunctuation(step1);
    string step3 = fixTextCase(step2);
    return step3;
}

vector<string> task3_1_reverseOrder(const vector<string>& words) {
    vector<string> res;
    for (int i = (int)words.size() - 1; i >= 0; --i) {
        res.push_back(words[i]);
    }
    return res;
}

string wordToLower(const string& w) {
    string res = w;
    for (int i = 0; i < (int)res.length(); ++i) {
        res[i] = toLowerLatin(res[i]);
    }
    return res;
}

vector<string> task3_2_alphabetical(const vector<string>& words) {
    vector<string> res = words;
    for (int i = 1; i < (int)res.size(); ++i) {
        string key = res[i];
        string keyLow = wordToLower(key);
        int j = i - 1;
        while (j >= 0 && wordToLower(res[j]) > keyLow) {
            res[j + 1] = res[j];
            j--;
        }
        res[j + 1] = key;
    }
    return res;
}

vector<string> task3_3_noDigits(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        bool hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); ++j) {
            if (isDigitChar(words[i][j])) {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) res.push_back(words[i]);
    }
    return res;
}

vector<string> task3_4_duplicateLetters(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        bool hasDup = false;
        const string& w = words[i];
        for (int a = 0; a < (int)w.length(); ++a) {
            if (!isLatinLetter(w[a])) continue;
            for (int b = a + 1; b < (int)w.length(); ++b) {
                if (toLowerLatin(w[a]) == toLowerLatin(w[b])) {
                    hasDup = true;
                    break;
                }
            }
            if (hasDup) break;
        }
        if (hasDup) res.push_back(w);
    }
    return res;
}

vector<string> task3_5_firstLetterRepeats(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        const string& w = words[i];
        int firstLetterIdx = -1;
        for (int j = 0; j < (int)w.length(); ++j) {
            if (isLatinLetter(w[j])) {
                firstLetterIdx = j;
                break;
            }
        }
        if (firstLetterIdx == -1) continue;

        char first = toLowerLatin(w[firstLetterIdx]);
        bool repeats = false;
        for (int j = firstLetterIdx + 1; j < (int)w.length(); ++j) {
            if (toLowerLatin(w[j]) == first) {
                repeats = true;
                break;
            }
        }
        if (repeats) res.push_back(w);
    }
    return res;
}

vector<string> task3_6_groupByType(const vector<string>& words) {
    vector<string> onlyLetters, onlyDigits, mixed;
    for (int i = 0; i < (int)words.size(); ++i) {
        bool hasL = false, hasD = false;
        for (int j = 0; j < (int)words[i].length(); ++j) {
            if (isLatinLetter(words[i][j])) hasL = true;
            if (isDigitChar(words[i][j])) hasD = true;
        }
        if (hasL && !hasD) onlyLetters.push_back(words[i]);
        else if (!hasL && hasD) onlyDigits.push_back(words[i]);
        else mixed.push_back(words[i]);
    }
    vector<string> res;
    for (int i = 0; i < (int)onlyLetters.size(); ++i) res.push_back(onlyLetters[i]);
    for (int i = 0; i < (int)onlyDigits.size(); ++i) res.push_back(onlyDigits[i]);
    for (int i = 0; i < (int)mixed.size(); ++i) res.push_back(mixed[i]);
    return res;
}

vector<string> task4_1_capitalizeFirst(vector<string> words) {
    for (int i = 0; i < (int)words.size(); ++i) {
        if (!words[i].empty() && isLowerLatin(words[i][0])) {
            words[i][0] = toUpperLatin(words[i][0]);
        }
    }
    return words;
}

void task4_2_wordLengths(const vector<string>& words) {
    for (int i = 0; i < (int)words.size(); ++i) {
        cout << words[i] << " (" << words[i].length() << ")  ";
    }
    cout << endl;
}

vector<string> task4_3_removeChars(vector<string> words, const string& charsToRemove) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        string cleaned = "";
        for (int j = 0; j < (int)words[i].length(); ++j) {
            char c = words[i][j];
            bool found = false;
            for (int k = 0; k < (int)charsToRemove.length(); ++k) {
                if (c == charsToRemove[k]) {
                    found = true;
                    break;
                }
            }
            if (!found) cleaned += c;
        }
        if (!cleaned.empty()) res.push_back(cleaned);
    }
    return res;
}

vector<string> task4_4_digitsToLetters(vector<string> words) {
    for (int i = 0; i < (int)words.size(); ++i) {
        for (int j = 0; j < (int)words[i].length(); ++j) {
            char c = words[i][j];
            if (c >= '1' && c <= '9') {
                words[i][j] = 'a' + (c - '1');
            }
        }
    }
    return words;
}

vector<string> task4_5_digitsToEnd(vector<string> words) {
    for (int i = 0; i < (int)words.size(); ++i) {
        string letters = "";
        string digits = "";
        for (int j = 0; j < (int)words[i].length(); ++j) {
            if (isDigitChar(words[i][j])) digits += words[i][j];
            else letters += words[i][j];
        }
        words[i] = letters + digits;
    }
    return words;
}

void task4_6_printVertical(const vector<string>& words) {
    for (int i = 0; i < (int)words.size(); ++i) {
        for (int j = 0; j < (int)words[i].length(); ++j) {
            cout << words[i][j] << endl;
        }
        if (i + 1 < (int)words.size()) cout << endl;
    }
}

void task4_7_printColumns(const vector<string>& words) {
    if (words.empty()) return;
    int maxLen = 0;
    for (int i = 0; i < (int)words.size(); ++i) {
        if ((int)words[i].length() > maxLen) maxLen = (int)words[i].length();
    }
    int cols = (words.size() >= 9) ? 3 : 2;
    int colWidth = maxLen + 3;
    for (int i = 0; i < (int)words.size(); ++i) {
        cout << setw(colWidth) << right << words[i];
        if ((i + 1) % cols == 0 || i + 1 == (int)words.size()) {
            cout << endl;
        }
    }
}

vector<int> naiveSearch(const string& txt, const string& pat) {
    vector<int> positions;
    int n = (int)txt.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return positions;

    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && txt[i + j] == pat[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i);
        }
    }
    return positions;
}

vector<int> computeLPSArray(const string& pat) {
    int m = (int)pat.size();
    vector<int> lps(m, 0);
    int len = 0;
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

vector<int> KMPSearch(const string& txt, const string& pat) {
    vector<int> positions;
    int n = (int)txt.size();
    int m = (int)pat.size();
    if (m == 0 || m > n) return positions;

    vector<int> lps = computeLPSArray(pat);
    int i = 0;
    int j = 0;

    while (i < n) {
        if (pat[j] == txt[i]) {
            i++;
            j++;
        }
        if (j == m) {
            positions.push_back(i - j);
            j = lps[j - 1];
        }
        else if (i < n && pat[j] != txt[i]) {
            if (j != 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }
    return positions;
}

vector<int> buildBadCharTable(const string& pattern) {
    vector<int> badChar(256, -1);
    for (int i = 0; i < (int)pattern.size(); i++) {
        badChar[(unsigned char)pattern[i]] = i;
    }
    return badChar;
}

vector<int> boyerMooreSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = (int)text.size();
    int m = (int)pattern.size();
    if (m == 0 || m > n) return positions;

    vector<int> badChar = buildBadCharTable(pattern);

    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) {
            j--;
        }
        if (j < 0) {
            positions.push_back(s);
            s += 1;
        }
        else {
            int shift = max(1, j - badChar[(unsigned char)text[s + j]]);
            s += shift;
        }
    }
    return positions;
}

void printPositions(const string& name, const vector<int>& pos) {
    cout << name << ": ";
    if (pos.empty()) {
        cout << "совпадений нет";
    }
    else {
        for (int i = 0; i < (int)pos.size(); ++i) {
            cout << pos[i] << (i + 1 < (int)pos.size() ? ", " : "");
        }
    }
    cout << endl;
}

bool isPalindromeIgnoreSigns(const string& str) {
    string clean = "";
    for (int i = 0; i < (int)str.length(); ++i) {
        char c = str[i];
        if (isLatinLetter(c) || isDigitChar(c)) {
            clean += toLowerLatin(c);
        }
    }
    int left = 0;
    int right = (int)clean.length() - 1;
    while (left < right) {
        if (clean[left] != clean[right]) return false;
        left++;
        right--;
    }
    return true;
}

int main() {
    system("chcp 65001 > nul");
    string rawText = "  heLLo   wOrld123,  aPple   banana   777   test1a   ..  .";
    string editedText = editTextFull(rawText);
    vector<string> words = splitWordsManual(editedText);

    int choice;
    while (true) {
        cout << "\n МЕНЮ " << endl;
        cout << "1. Ввести текст (с клавиатуры или из файла)" << endl;
        cout << "2. Редактировать текст (пробелы, знаки, регистр)" << endl;
        cout << "3. Задания на выборку слов " << endl;
        cout << "4. Задания на преобразование слов " << endl;
        cout << "5. Поиск подстроки (Линейный, КМП, Бойера-Мура + замер)" << endl;
        cout << "6. Сравнение поиска на длинных текстах " << endl;
        cout << "7. Индивидуальное задание (Вариант 7: проверка палиндрома)" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите пункт: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка: введите номер пункта меню." << endl;
            continue;
        }
        cin.ignore(10000, '\n');

        if (choice == 0) break;

        if (choice == 1) {
            int mode;
            cout << "1 - ввод с клавиатуры, 2 - чтение из файла: ";
            if (!(cin >> mode)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Некорректный выбор." << endl;
                continue;
            }
            cin.ignore(10000, '\n');

            string tempInput = "";
            if (mode == 1) {
                cout << "Введите строку (до 50 слов, в конце точка): ";
                getline(cin, tempInput);
            }
            else if (mode == 2) {
                string filename;
                cout << "Введите имя файла (например, input.txt): ";
                getline(cin, filename);
                ifstream fin(filename);
                if (!fin.is_open()) {
                    cout << "Не удалось открыть файл." << endl;
                    continue;
                }
                string line;
                while (getline(fin, line)) {
                    if (!tempInput.empty()) tempInput += " ";
                    tempInput += line;
                }
                fin.close();
            }
            else {
                cout << "Неверный режим." << endl;
                continue;
            }

            if (tempInput.empty()) {
                cout << "Ошибка: введена пустая строка." << endl;
                continue;
            }

            rawText = tempInput;
            editedText = editTextFull(rawText);
            words = splitWordsManual(editedText);
            cout << "Исходная строка: " << rawText << endl;
            cout << "Выделено слов (" << words.size() << "): ";
            printWords(words);
        }
        else if (choice == 2) {
            cout << "До редактирования:    \"" << rawText << "\"" << endl;
            editedText = editTextFull(rawText);
            words = splitWordsManual(editedText);
            cout << "После редактирования: \"" << editedText << "\"" << endl;
            cout << "Слова после разбиения: ";
            printWords(words);
        }
        else if (choice == 3) {
            cout << "Исходные слова: ";
            printWords(words);

            cout << "3.1. В обратном порядке: ";
            printWords(task3_1_reverseOrder(words));

            cout << "3.2. В алфавитном порядке: ";
            printWords(task3_2_alphabetical(words));

            cout << "3.3. Без цифр: ";
            printWords(task3_3_noDigits(words));

            cout << "3.4. С одинаковыми буквами: ";
            printWords(task3_4_duplicateLetters(words));

            cout << "3.5. Первая буква повторяется в слове: ";
            printWords(task3_5_firstLetterRepeats(words));

            cout << "3.6. Группировка (буквы -> цифры -> смешанные): ";
            printWords(task3_6_groupByType(words));
        }
        else if (choice == 4) {
            cout << "Исходные слова: ";
            printWords(words);

            cout << "4.1. Первая буква прописная: ";
            printWords(task4_1_capitalizeFirst(words));

            cout << "4.2. Количество символов в каждом слове: ";
            task4_2_wordLengths(words);

            string badChars;
            cout << "4.3. Введите символы для удаления из слов: ";
            getline(cin, badChars);
            cout << "     Результат удаления: ";
            printWords(task4_3_removeChars(words, badChars));

            cout << "4.4. Замена цифр (1->a ... 9->i): ";
            printWords(task4_4_digitsToLetters(words));

            cout << "4.5. Цифры перенесены в конец слов: ";
            printWords(task4_5_digitsToEnd(words));

            cout << "4.6. Вертикальный вывод (по буквам):\n";
            task4_6_printVertical(words);

            cout << "4.7. Вывод в колонки по правому краю:\n";
            task4_7_printColumns(words);
        }
        else if (choice == 5) {
            string pattern;
            cout << "Текущий текст: " << editedText << endl;
            cout << "Введите подстроку для поиска: ";
            getline(cin, pattern);

            vector<int> posNaive = naiveSearch(editedText, pattern);
            vector<int> posKMP = KMPSearch(editedText, pattern);
            vector<int> posBM = boyerMooreSearch(editedText, pattern);

            printPositions("Линейный поиск", posNaive);
            printPositions("КМП           ", posKMP);
            printPositions("Бойер-Мур     ", posBM);

            const int RUNS = 1000;
            volatile size_t sink = 0;

            auto t1 = chrono::steady_clock::now();
            for (int r = 0; r < RUNS; ++r) sink += naiveSearch(editedText, pattern).size();
            auto t2 = chrono::steady_clock::now();
            double timeNaive = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count() / (double)RUNS;

            t1 = chrono::steady_clock::now();
            for (int r = 0; r < RUNS; ++r) sink += KMPSearch(editedText, pattern).size();
            t2 = chrono::steady_clock::now();
            double timeKMP = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count() / (double)RUNS;

            t1 = chrono::steady_clock::now();
            for (int r = 0; r < RUNS; ++r) sink += boyerMooreSearch(editedText, pattern).size();
            t2 = chrono::steady_clock::now();
            double timeBM = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count() / (double)RUNS;

            cout << "\nСреднее время (на " << RUNS << " прогонов):" << endl;
            cout << "Линейный поиск: " << timeNaive << " нс" << endl;
            cout << "КМП:            " << timeKMP << " нс" << endl;
            cout << "Бойер-Мур:      " << timeBM << " нс" << endl;
        }
        else if (choice == 6) {
            int lengths[2] = { 1000, 100000 };
            string patterns[2] = { "abcde", "abcdefghijklmnopqrst" };

            for (int t = 0; t < 2; ++t) {
                int len = lengths[t];
                string pat = patterns[t];
                string bigText(len, 'a');
                for (int k = 0; k < (int)pat.length(); ++k) {
                    bigText[len / 2 + k] = pat[k];
                    bigText[len - pat.length() + k] = pat[k];
                }

                const int RUNS = (len == 1000) ? 500 : 50;
                volatile size_t sink = 0;

                auto t1 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; ++r) sink += naiveSearch(bigText, pat).size();
                auto t2 = chrono::steady_clock::now();
                double dNaive = chrono::duration_cast<chrono::microseconds>(t2 - t1).count() / (double)RUNS;

                t1 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; ++r) sink += KMPSearch(bigText, pat).size();
                t2 = chrono::steady_clock::now();
                double dKMP = chrono::duration_cast<chrono::microseconds>(t2 - t1).count() / (double)RUNS;

                t1 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; ++r) sink += boyerMooreSearch(bigText, pat).size();
                t2 = chrono::steady_clock::now();
                double dBM = chrono::duration_cast<chrono::microseconds>(t2 - t1).count() / (double)RUNS;

                cout << "\nТест: длина текста = " << len << ", длина образца = " << pat.length() << endl;
                cout << "Линейный:  " << dNaive << " мкс" << endl;
                cout << "КМП:       " << dKMP << " мкс" << endl;
                cout << "Бойер-Мур: " << dBM << " мкс" << endl;
            }
        }
        else if (choice == 7) {
            string testStr;
            cout << "Введите строку для проверки на палиндром (пустой ввод - проверить текущий текст): ";
            getline(cin, testStr);
            if (testStr.empty()) testStr = rawText;

            bool ok = isPalindromeIgnoreSigns(testStr);
            cout << "Строка: \"" << testStr << "\"" << endl;
            cout << "Результат: " << (ok ? "ЭТО ПАЛИНДРОМ" : "НЕ палиндром") << endl;
        }
        else {
            cout << "Неверный пункт меню." << endl;
        }
    }

    return 0;
}
