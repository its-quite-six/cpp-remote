#include<iostream>
#include<vector>
using namespace std;
#include"BinarySearchTree.h"

namespace key_value
{
	void test1()
	{
		int a[] = { 8,4,3,6,5,7,10,12,11,13 };
		BSTree<int, int> bst;
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Insert(a[i], i);
		}
		bst.InOrder();
		BSTreeNode<int,int>* ret = bst.Find(8);
		ret->_value = 666;
		bst.InOrder();
	}
	void test2()
	{
		int a[] = { 8,4,3,6,5,7,10,12,11,13 };
		BSTree<int, int> bst;
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Insert(a[i], a[i]);
		}
		bst.InOrder();
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Erase(a[i]);
			cout << "É¾³ý£º" << a[i] << endl;
			bst.InOrder();
		}

		bst.InOrder();
	}
	void test3()
	{
		vector<int> v({ 1,2,3,4,5,6,7,8,9,10 });
		BSTree<int, int> bst;
		for (size_t i = 0; i < v.size(); ++i)
		{
			bst.Insert(v[i], v[i]);
		}
		for (size_t i = 0; i < v.size(); ++i)
		{
			bst.Erase(10-v[i]+1);
			cout << "É¾³ý£º" << 10-v[i]+1 << endl;
			bst.InOrder();
		}
		bst.InOrder();
	}
	void TestBSTree()
	{
		BSTree<string, string> dict;
		dict.Insert("insert", "²åÈë");
		dict.Insert("erase", "É¾³ý");
		dict.Insert("left", "×ó±ß");
		dict.Insert("string", "×Ö·û´®");

		string str;
		while (cin >> str)
		{
			auto ret = dict.Find(str);
			if (ret)
			{
				cout << str << ":" << ret->_value << endl;
			}
			else
			{
				cout << "µ¥´ÊÆ´Ð´´íÎó" << endl;
			}
		}

		string strs[] = { "Æ»¹û", "Î÷¹Ï", "Æ»¹û", "Ó£ÌÒ", "Æ»¹û", "Ó£ÌÒ", "Æ»¹û", "Ó£ÌÒ", "Æ»¹û" };
		// Í³¼ÆË®¹û³öÏÖµÄ´Î
		BSTree<string, int> countTree;
		for (auto str : strs)
		{
			auto ret = countTree.Find(str);
			if (ret == nullptr)
			{
				countTree.Insert(str, 1);
			}
			else
			{
				ret->_value++;
			}
		}
		countTree.InOrder();
	}
	void test4()
	{
		int a[] = { 8,4,3,6,5,7,10,12,11,13 };
		BSTree<int, int> bst;
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Insert(a[i], a[i]);
		}
		bst.InOrder();
		BSTree<int,int> bst1 = bst;
		bst1.InOrder();
	}
}

namespace key
{
	void test1()
	{
		BSTree<int> bst;
		int a[] = { 1,2,3,4,5,6,7,8,9,10 };
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Insert(a[i]);
		}
		bst.InOrder();
		for (size_t i = 0; i < 10; ++i)
		{
			bst.Erase(a[i]);
			bst.InOrder();
		}
		bst.InOrder();
	}
}

int main()
{
	//key_value::test4();
	key::test1();
	return 0;
}