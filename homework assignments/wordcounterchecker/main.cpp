#include "Counterchecker.h"
#include "Dictionary.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

int main()
{
    dictionary dict;
    if (!dict.load("largedictionary.txt"))
    {
        cout << "Could not open largedictionary.txt" << endl;
        return 1;
    }

    ifstream inFile("whale.txt");
    if (!inFile)
    {
        cout << "Could not open whale.txt" << endl;
        return 1;
    }

    counterChecker T;
    string word;

    while (inFile >> word)
    {
        for (int i = 0; i < (int)word.length(); i++)
        {
            char c = word[i];
            bool letter = (c >= 'a' && c <= 'z') ||
                          (c >= 'A' && c <= 'Z') ||
                          c == '\'';

            if (!letter)
                word[i] = ' ';
        }

        stringstream pieces(word);
        string piece;

        while (pieces >> piece)
        {
            piece = dictionary::clean(piece);

            if (piece != "")
                T.insert(piece);
        }
    }

    inFile.close();

    ofstream outFile("wordCounts.txt");
    T.writeInOrder(outFile, dict);
    outFile.close();

    ofstream topFile("topMistakes.txt");
    T.writeTopMistakes(topFile, dict, 100);
    topFile.close();

    cout << "Word counts written to wordCounts.txt" << endl;
    cout << "Top 100 mistakes written to topMistakes.txt" << endl;

    return 0;
}