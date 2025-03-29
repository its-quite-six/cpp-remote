#include<iostream>
#include<time.h>

#include"MyUnorderedMap.h"
#include"MyUnorderedSet.h"

//void test1()
//{
//	srand((unsigned)time(nullptr));
//	quiteSix::unordered_map<int, int> m;
//	const size_t N = 100;
//	for (size_t i = 0; i < N; ++i)
//	{
//		//int num = rand() + i;
//		//m.insert({ num,num });
//		m.insert({ i,i });
//	}
//	for (size_t i = 0; i < N; ++i)
//	{
//		//int num = rand() + i;
//		//m.insert({ num,num });
//		m.erase(i);
//	}
//	int n = 10;
//}

void test2()
{
	quiteSix::unordered_map<int, int> m;
	const size_t N = 100;
	for (size_t i = 0; i < N; ++i)
	{
		m.insert({ i,i });
	}
	for (size_t i = 0; i < N; ++i)
	{
		m[i] = 666;
	}
	for (auto e : m)
	{
		//e.first = 100;
		e.second = 100;
		cout << e.first << ":" << e.second << endl;
	}
	cout << endl;
}

int main()
{
	test2();
	return 0;
}