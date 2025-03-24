using namespace std;
#include<vector>
#include"AVLTree.h"

// 测试代码
void TestAVLTree1()
{
	AVLTree<int,int> t;
	////常规测试用例
	//int a[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
	//// 特殊的带有双旋场景的测试用例
	//int a[] = { 4, 2, 6, 1, 3, 5, 15, 7, 16, 14 };	
	//int a2[] = { 14 };
	//for (auto e : a2)
	//{
	//	t.Insert(e);
	//}
	int a[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
	for (auto e : a)
	{
		t.Insert({e,e});
	}
	AVLTreeNode<int,int>* ret = t.find(7);
	if (ret)
	{
		cout << ret->_kv.first << endl;
	}
	else
	{
		cout << "not found." << endl;
	}
	t.InOrder();
	cout << t.IsBalanceTree() << endl;
}

// 插入一堆随机值，测试平衡，顺便测试高度和性能等
void TestAVLTree2()
{
	const int N = 1000000;
	vector<int> v;
	v.reserve(N);
	srand(time(0));
	for (size_t i = 0; i < N; i++)
	{
		v.push_back(rand() + i);
	}
	size_t begin2 = clock();
	AVLTree<int,int> t;
	for (auto e : v)
	{
		t.Insert({ e,e });
	}
	size_t end2 = clock();
	cout << "Insert:" << end2 - begin2 << endl;
	cout << "Height:" << t.height() << endl;
	cout << "IsBalanceTree:"<<t.IsBalanceTree() << endl;
	size_t begin1 = clock();
	// 随机值
	for (size_t i = 0; i < N; i++)
	{
		t.find((rand() + i));
	}
	size_t end1 = clock();
	cout << "Find:" << end1 - begin1 << endl;
}


int main()
{
	TestAVLTree2();
	return 0;
}