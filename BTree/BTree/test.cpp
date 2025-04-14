#include<iostream>
#include<vector>
#include"BTree.h"



void test1()
{
	//size=9
	vector<int> v = { 53,139,75,49,145,36,50,47,101 };
	BTree<int, 3> bt;
	for (size_t i = 0; i < 5; i++)
	{
		bt.insert(v[i]);
	}
	bt.insert(36);
	bt.insert(50);
	bt.insert(47);

	bt.insert(101);

	bt.inorder();

	int n = 10;
}


int main()
{
	test1();

	return 0;
}