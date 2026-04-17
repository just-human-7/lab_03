#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
// 1.3 - считаем предложения
int maxWords(vector<string> sentences) {
    int maxCount = 0;

    for (string s : sentences) {
        int count = 1;
        for (char c : s) {
            if (c == ' ') {
                count++;
            }
        }
        maxCount = max(maxCount, count);
    }
    return maxCount;
}

// 2.1 палиндромы
bool isPalindrome(string s) {
    string cleaned = "";
    // зачищаем пробелы
    for (char c : s) {
        if (c != ' ') {
            cleaned += c;
        }
    }

    int left = 0;
    int right = cleaned.size() - 1;
    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

// 3 пипяо
// Подсчёт очков слова
// сопоставление буквы с индексом происходит как "с - 'a'" потому что в ascii буква друг за другом
int getScore(string word, vector<int>& score) {
    int total = 0;
    for (char c : word) {
        total += score[c - 'a'];
    }
    return total;
}

// Проверка: можно ли составить слово из букв
bool canForm(string word, vector<int> lettersCount) {
    for (char c : word) {
        if (lettersCount[c - 'a'] == 0) {
            return false;
        }
        lettersCount[c - 'a']--;
    }
    return true;
}

// Основная функция: максимальный score
int maxScoreWords(vector<string> words, vector<char> letters, vector<int> score) {
    // Подсчёт доступных букв
    vector<int> lettersCount(26, 0);
    for (char c : letters) {
        lettersCount[c - 'a']++;
    }

    int maxScore = 0;

    // Перебор всех слов (по одному, без сложных комбинаций)
    for (string word : words) {
        if (canForm(word, lettersCount)) {
            int sc = getScore(word, score);
            maxScore = max(maxScore, sc);
        }
    }

    return maxScore;
}

// ================= MAIN =================
int main() {

    // -------- БЛОК 1 --------
    vector<string> sentences = {
        "lets count",
        "how many words",
        "are there actually hidden"
    };

    cout << "Max words in sentences: " << maxWords(sentences) << endl;


    // -------- БЛОК 2 --------
    string s = "never odd or even";

    if (isPalindrome(s)) {
        cout << "Palindrome: true" << endl;
    } else {
        cout << "Palindrome: false" << endl;
    }


    // -------- БЛОК 3 --------
    vector<string> words = {"dog", "cat", "dad", "good"};
    vector<char> letters = {'a','a','c','d','d','d','g','o','o'};
    vector<int> score(26, 1); // каждая буква = 1 очко, можно ввести любую ценность

    cout << "Max score: " << maxScoreWords(words, letters, score) << endl;

    return 0;
}