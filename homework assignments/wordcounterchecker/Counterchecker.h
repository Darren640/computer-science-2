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
};

