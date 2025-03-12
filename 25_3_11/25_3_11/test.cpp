#include <iostream>
#include<deque>
#include<vector>
#include<time.h>
#include<algorithm>
using namespace std;

void test_sort1()
{
	srand((unsigned)time(nullptr));
	vector<int> v;
	deque<int> d;
	const size_t N = 1000000;
	for (size_t i = 0; i < N; ++i)
	{
		int tmp = rand() + i;
		v.push_back(tmp);
		d.push_back(tmp);
	}
	unsigned int begin1 = clock();
	sort(v.begin(), v.end());
	unsigned int end1 = clock();

	unsigned int begin2 = clock();
	sort(d.begin(), d.end());
	unsigned int end2 = clock();

	cout << "vector:" << end1 - begin1 << "ms" << endl;
	cout << "deque:" << end2 - begin2 << "ms" << endl;
}

void test_sort2()
{
	srand((unsigned)time(nullptr));
	deque<int> d;
	const size_t N = 1000000;
	for (size_t i = 0; i < N; ++i)
	{
		int tmp = rand() + i;
		d.push_back(tmp);
	}
	unsigned int begin1 = clock();
	vector<int> v(d.begin(), d.end());
	sort(v.begin(), v.end());
	deque<int> d2(v.begin(), v.end());
	unsigned int end1 = clock();

	unsigned int begin2 = clock();
	sort(d.begin(), d.end());
	unsigned int end2 = clock();

	cout << "vector copy deque,vector sort,deque copy vector:" << end1 - begin1 << "ms" << endl;
	cout << "deque:" << end2 - begin2 << "ms" << endl;
}

int main()
{
	test_sort2();
	return 0;
}