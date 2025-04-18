#include<iostream>
#include<vector>
using namespace std;
#include "RBTree.h"

void test1()
{
	RBTree<int, int> rbt;
	rbt.insert({ 1,1 });
	rbt.insert({ 2,1 });
	rbt.insert({ 3,1 });
	rbt.insert({ 4,1 });
	rbt.insert({ 5,1 });
	rbt.insert({ 6,1 });
	rbt.insert({ 7,1 });

	rbt.inorder();
}

void test2()
{
	srand((unsigned)time(nullptr));
	const int N = 100000;
	RBTree<int, int> rbt;
	vector<pair<int, int>> v;
	for (size_t i = 0; i < N; ++i)
	{
		int a = rand() + i;
		rbt.insert({ a,a });
		v.push_back({ a,a });
	}
	cout << "isBalance:" << rbt.IsBalance() << endl;
	cout << "size:" << rbt.size() << endl << endl;

	for (size_t i = 0; i < N; ++i)
	{
		rbt.erase(v[i].first);
		if (!rbt.IsBalance())
		{
			cout << i << endl;
		}
	}
	cout << "isBalance:" << rbt.IsBalance() << endl;
	cout << "size:" << rbt.size() << endl << endl;
}

// 测试代码
void test3()
{
	RBTree<int, int> t;
	////常规的测试用例
	//int a[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
	// //特殊的带有双旋场景的测试用例
	//int a[] = { 4, 2, 6, 1, 3, 5, 15, 7, 16, 14 };
	int a[] = { 16,3,7,11,9,26,18 };
	for (auto e : a)
	{
		t.insert({ e, e });
	}
	int a2[] = { 14 };
	for (auto e : a2)
	{
		t.insert({ e,e });
	}
	t.inorder();
	cout << t.IsBalance() << endl;
}

void test4()
{
	 RBTree<int, int> t;
	 //特殊的带有双旋场景的测试用例
	 int a[] = { 4, 2, 6, 1, 3, 5, 15, 7, 16, 14 };
	 for (auto e : a)
	 {
		 t.insert({ e, e });
	 }
	 cout << t.IsBalance() << endl;
	 for (size_t i = 0; i < 10; ++i)
	 {
		 t.erase(a[i]);
	 }
	 cout << t.IsBalance() << endl;
}

int main()
{
	test2();
	return 0;
}