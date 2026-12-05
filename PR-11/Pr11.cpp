#include <iostream>
#include <string>
#include <vector>
#include <windows.h> // For UTF-8 Support

using namespace std;


vector<string> splitText(string str, string delimiter) {

    vector<string> words;

    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != string::npos) {
        words.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end = str.find(delimiter, start);
    }
    
    words.push_back(str.substr(start));
    return words;
}


int SubstringCounter(string word, string target) {
    int count = 0;
    size_t pos = word.find(target, 0); // Шукаємо перше входження з 0-го індексу

    while (pos != string::npos) {
        count++; // Збільшуємо лічильник знайдених літер
        // Шукаємо далі, зсунувшись на довжину знайденого символу (1 для латиниці, 2 для кирилиці)
        pos = word.find(target, pos + target.length()); 
    }
    
    return count;
}


int main() {

    // For UTF-8 Support
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    string text;
    //string s3(5, '*');        // Рядок "*****"

    cout << "Enter text: " << endl;
    //cin >> text;    //input letters till " " or "\n"
    getline(cin, text);

    //task1(text);

    auto words = splitText(text, " ");

    cout << "\n";

    vector<string> a_words = {};

    for (auto word : words) {
        //cout << word << "\n";

        //int a_counter = 0;

        /*for (auto letter : word) {
            //cout << letter << "\n";

            if (letter == 'a' || letter == 'а') {
                a_counter++;
            }

        }*/
        //cout << "\n";

        //auto word_length = word.length();
        //cout << word_length << endl;

        
        /*if (word.find("a") != string::npos || word.find("A") != string::npos || word.find("а") != string::npos || word.find("А") != string::npos) {
            a_counter++;    // a_counter maximum = 1, when needed 2
        }*/

        int a_counter = SubstringCounter(word, "a") + SubstringCounter(word, "A") + SubstringCounter(word, "а") + SubstringCounter(word, "А");


        if (a_counter >= 2) {
            //cout << word << ", ";
            a_words.push_back(word);
        }

    }


    size_t arr_length = a_words.size();


    if (!a_words.empty()) {
        cout << "All words, that contains letter \"a\" at least 2 times: ";

        for (auto word : a_words) {
            if (word != a_words[arr_length-1]) {
                cout << word << ", ";
            }
            //char last = *str.rbegin(); //Обратный итератор — полезно при работе со стандартными алгоритмами
            else {
                char lastSymbol = word.back();

                if (lastSymbol == '.') {
                    cout << word;
                }
                else if (lastSymbol == ',' || lastSymbol == '!' || lastSymbol == '?' || lastSymbol == ' ' || lastSymbol == '\n' || lastSymbol == '\r' || lastSymbol == '\t') {
                    word.back() = '.';
                    cout << word;
                }
                else {
                    cout << word << ".";
                }
                
            }
        }
    }
    else {
        cout << "That is no words, that contains letter \"a\" at least 2 times";
    }


    return 0;
}
