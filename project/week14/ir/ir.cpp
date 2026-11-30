#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
#include <cctype>
#include <windows.h>
using namespace std;

//문자열을 모두 소문자로 바꾸는 함수
string toLower(const string& str) {
    string result = str;
    for (char& c : result) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

vector<string> tokenize(string text) {
    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

class Document {
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    void load() {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text);
        file.close();
    }
};

int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

vector<string> buildVocabulary(const vector<Document>& documents, int selectNum) {
    vector<string> vocabulary;
    if(selectNum == 1){
        for (const Document& doc : documents) {
            for (string word : doc.words) {
                if (findWord(vocabulary, word) == -1)
                    vocabulary.push_back(word);
            }
        }
    }
    //소문자화
    else if (selectNum == 2){
        for (const Document& doc : documents) {
            for (string word : doc.words) {
                string lowerWord = toLower(word);
                if (findWord(vocabulary, lowerWord) == -1)
                    vocabulary.push_back(lowerWord);
            }
        }
    }    
    //++예외처리
    return vocabulary;
}

// 문서(words)에서 특정 단어가 몇 번 등장했는지 세는 보조 함수
int countTermInWords(const vector<string>& words, const string& target, int selectNum) {
    int count = 0;

    if (selectNum == 1) {
        for (const string& word : words) {
            if (word == target)
                count++;
        }
    }
    else if (selectNum == 2) {
        for (const string& word : words) {
            string lowerWord = toLower(word);
            if (lowerWord == target)
                count++;
        }
    }

    return count;
}

// 전체 문서 중 target 단어가 1번 이상 등장한 문서 수(DF) 계산
int countDocumentFrequency(const vector<Document>& documents, const string& target, int selectNum) {
    int df = 0;
    for (const Document& doc : documents) {
        if (countTermInWords(doc.words, target, selectNum) > 0)
            df++;
    }
    return df;
}

vector<double> makeTFVector(
    const vector<string>& words, 
    const vector<string>& vocabulary, 
    const vector<Document>& documents, 
    int selectNum, 
    int type
) {
    vector<double> vec(vocabulary.size(), 0.0);
    int totalDocs = static_cast<int>(documents.size());
    int totalWords = static_cast<int>(words.size());

    for (size_t i = 0; i < vocabulary.size(); i++) {
        const string& vocabWord = vocabulary[i];
        int count = countTermInWords(words, vocabWord, selectNum);

        if (type == 1) {
            // 1. Simple Term Frequency (Count-vector)
            vec[i] = static_cast<double>(count);
        }
        else if (type == 2) {
            // 2. Binary Vector
            if (count > 0)
                vec[i] = 1.0;
            else
                vec[i] = 0.0;
        }
        else if (type == 3) {
            // 3. Smoothing TF Vector: (문서 내 특정 단어 출현 횟수 / 문서 내 총 단어 수)
            if (totalWords > 0)
                vec[i] = static_cast<double>(count) / static_cast<double>(totalWords);
            else
                vec[i] = 0.0;
        }
        else if (type == 4) {
            // 4. TF-IDF Vector: TF * log(총 문서 수 / 단어가 출현한 문서 수)
            double tf = 0.0;
            if (totalWords > 0)
                tf = static_cast<double>(count) / static_cast<double>(totalWords);

            int df = countDocumentFrequency(documents, vocabWord, selectNum);
            double idf = 0.0;
            if (df > 0)
                idf = log(static_cast<double>(totalDocs) / static_cast<double>(df));

            vec[i] = tf * idf;
        }
    }
    return vec;
}

double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    //사용자에게 전처리 방식을 묻고, 선택된 것에 따라 계산
    int sel1;
    cout << "전처리 방식을 고르십시오 1.그대로  2.소문자화" << endl;
    cin >> sel1;

    int sel2;
    cout << "벡터 표현 방식을 고르십시오 1.Simple TF  2.Binary  3.Smoothing TF  4.TF-IDF" << endl;
    cin >> sel2;
    cin.ignore(); // cin >> sel1 이후 남은 개행 문자 제거

    try {
        vector<Document> documents;

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document& doc : documents)
            doc.load();

        vector<string> vocabulary = buildVocabulary(documents, sel1);

        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        for (Document& doc : documents)
            doc.tfVector = makeTFVector(doc.words, vocabulary, documents, sel1, sel2);

        cout << endl;
        cout << "Document TF Vectors" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }

        //추가 1.Binary Vector (1 or 0)



        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        vector<string> queryWords = tokenize(query);

        vector<double> queryVector = makeTFVector(queryWords, vocabulary, documents, sel1, sel2);

        cout << "Query TF Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (int i = 1; i < documents.size(); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = static_cast<int>(i);;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}