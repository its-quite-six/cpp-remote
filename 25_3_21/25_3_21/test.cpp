#include<iostream>
#include<set>
using namespace std;

void test_set1()
{
	set<int> s({ 10,20,30,40,50,60,70,80,90,100 });
	//若要得到[20,55]区间的值
	//lower_bound闭区间，upper_bound开区间
	set<int>::iterator bit = s.lower_bound(20);
	set<int>::iterator eit = s.upper_bound(50);
	while(bit != eit)
	{
		cout << *bit << " ";
		++bit;
	}
	cout << endl;
}

void test_mutiset1()
{
	multiset<int> ms({ 1,2,3,3,3,3,4,5,6,7,7,8,9 });
	int key = 3;
	multiset<int>::iterator mit = ms.find(key);
	//++mit是按中序遍历走，不会错过
	while (mit != ms.end() && *mit == key)
	{
		cout << *mit << " ";
		++mit;
	}
	cout << endl;
}


int main()
{
	//test_set1();
	test_mutiset1();
	return 0;
}