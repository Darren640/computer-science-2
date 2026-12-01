#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;


class dictionary
{
private:
	string* words;     //dynamic array of words
	int numWords;      //how many words are stored
	int capacity;      //size of the array

	//make the array twice as big when it fills up
	void grow()
	{
		capacity = capacity * 2;
		string* bigger = new string[capacity];
		for (int i = 0; i < numWords; i++)
			bigger[i] = words[i];
		delete[] words;
		words = bigger;
	}

	//merge the two sorted halves words[start..mid] and words[mid+1..end]
	void merge(int start, int mid, int end)
	{
		string* temp = new string[end - start + 1];
		int i = start;
		int j = mid + 1;
		int k = 0;

		while (i <= mid && j <= end)
		{
			if (words[i] <= words[j])
				temp[k++] = words[i++];
			else
				temp[k++] = words[j++];
		}
		while (i <= mid)
			temp[k++] = words[i++];
		while (j <= end)
			temp[k++] = words[j++];

		for (k = 0; k < end - start + 1; k++)
			words[start + k] = temp[k];

		delete[] temp;
	}

	//mergeSort: O(n log n), in case the dictionary file isn't perfectly sorted
	void mergeSort(int start, int end)
	{
		if (start >= end)          //base case: 0 or 1 item
			return;
		int mid = (start + end) / 2;
		mergeSort(start, mid);
		mergeSort(mid + 1, end);
		merge(start, mid, end);
	}

	//recursive binary search: O(log n)
	bool binarySearch(string key, int start, int end)
	{
		if (start > end)           //base case: nothing left to search
			return false;

		int m = (start + end) / 2;

		if (key == words[m])
			return true;
		if (key < words[m])
			return binarySearch(key, start, m - 1);   //search left half
		return binarySearch(key, m + 1, end);         //search right half
	}

public:
	dictionary()
	{
		capacity = 1000;
		numWords = 0;
		words = new string[capacity];
	}

	~dictionary()
	{
		delete[] words;
	}

	//read every word from the file, then sort them
	bool load(string fileName)
	{
		ifstream inFile(fileName);
		if (!inFile)
			return false;

		string w;
		while (inFile >> w)
		{
			w = clean(w);
			if (w == "")
				continue;
			if (numWords == capacity)
				grow();
			words[numWords] = w;
			numWords++;
		}
		inFile.close();

		mergeSort(0, numWords - 1);
		return true;
	}

	//true if w is a real (dictionary) word
	bool contains(string w)
	{
		return binarySearch(w, 0, numWords - 1);
	}

	int size()
	{
		return numWords;
	}

	//lowercase the word and remove punctuation (keeps letters and apostrophes)
	static string clean(string w)
	{
		string result = "";
		for (int i = 0; i < (int)w.length(); i++)
		{
			char c = w[i];
			if (c >= 'A' && c <= 'Z')
				c = c - 'A' + 'a';
			if ((c >= 'a' && c <= 'z') || c == '\'')
				result += c;
		}
		//remove apostrophes at the start or end (like quotes)
		while (result.length() > 0 && result[0] == '\'')
			result = result.substr(1);
		while (result.length() > 0 && result[result.length() - 1] == '\'')
			result = result.substr(0, result.length() - 1);
		return result;
	}
};