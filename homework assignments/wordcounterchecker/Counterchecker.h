#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include "Dictionary.h"

using namespace std;

class counterChecker
{
private:
    class node
    {
    public:
        string word;
        int count;
        node* left;
        node* right;

        node(string w)
        {
            word = w;
            count = 1;
            left = nullptr;
            right = nullptr;
        }
    };

    node* root;

    void insert(string w, node*& p)
    {
        if (p == nullptr)
            p = new node(w);
        else if (w == p->word)
            p->count++;
        else if (w < p->word)
            insert(w, p->left);
        else
            insert(w, p->right);
    }

    void writeInOrder(node* p, ofstream& out, dictionary& dict)
    {
        if (p == nullptr)
            return;

        writeInOrder(p->left, out, dict);

        if (!dict.contains(p->word))
            out << "(fake word) ";

        out << p->word << " " << p->count << endl;

        writeInOrder(p->right, out, dict);
    }

    void clear(node* p)
    {
        if (p == nullptr)
            return;

        clear(p->left);
        clear(p->right);
        delete p;
    }

    class mistake
    {
    public:
        string word;
        int count;
    };

    void collectFakes(node* p, dictionary& dict, mistake*& arr, int& n, int& cap)
    {
        if (p == nullptr)
            return;

        collectFakes(p->left, dict, arr, n, cap);

        if (!dict.contains(p->word))
        {
            if (n == cap)
            {
                cap = cap * 2;
                mistake* bigger = new mistake[cap];

                for (int i = 0; i < n; i++)
                    bigger[i] = arr[i];

                delete[] arr;
                arr = bigger;
            }

            arr[n].word = p->word;
            arr[n].count = p->count;
            n++;
        }

        collectFakes(p->right, dict, arr, n, cap);
    }

    void mergeByCount(mistake* arr, int start, int mid, int end)
    {
        mistake* temp = new mistake[end - start + 1];
        int i = start, j = mid + 1, k = 0;

        while (i <= mid && j <= end)
        {
            if (arr[i].count >= arr[j].count)
                temp[k++] = arr[i++];
            else
                temp[k++] = arr[j++];
        }

        while (i <= mid)
            temp[k++] = arr[i++];

        while (j <= end)
            temp[k++] = arr[j++];

        for (k = 0; k < end - start + 1; k++)
            arr[start + k] = temp[k];

        delete[] temp;
    }

    void mergeSortByCount(mistake* arr, int start, int end)
    {
        if (start >= end)
            return;

        int mid = (start + end) / 2;
        mergeSortByCount(arr, start, mid);
        mergeSortByCount(arr, mid + 1, end);
        mergeByCount(arr, start, mid, end);
    }

public:
    counterChecker()
    {
        root = nullptr;
    }

    ~counterChecker()
    {
        clear(root);
    }

    void insert(string w)
    {
        insert(w, root);
    }

    void writeInOrder(ofstream& out, dictionary& dict)
    {
        writeInOrder(root, out, dict);
    }

    void writeTopMistakes(ofstream& out, dictionary& dict, int howMany)
    {
        int cap = 1000;
        int n = 0;
        mistake* arr = new mistake[cap];

        collectFakes(root, dict, arr, n, cap);
        mergeSortByCount(arr, 0, n - 1);

        for (int i = 0; i < n && i < howMany; i++)
            out << arr[i].word << " " << arr[i].count << endl;

        delete[] arr;
    }
};
