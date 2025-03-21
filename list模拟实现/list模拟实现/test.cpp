


//namespace quiteSix
//{
//    void test_list1()
//    {
//        list<int> lt;
//        lt.push_back(1);
//        lt.push_back(2);
//        lt.push_back(3);
//        lt.push_back(4);
//        lt.push_back(5);
//        lt.push_back(6);
//
//        lt.pop_back();
//        lt.pop_back();
//        lt.pop_back();
//        lt.pop_back();
//
//        list<int>::iterator it = lt.begin();
//        while (it != lt.end())
//        {
//            cout << *it << " ";
//            ++it;
//        }
//        cout << endl;
//    }
//    void test_list2()
//    {
//        list<int> lt1(5, 1);
//        list<int> lt2(lt1.begin(), lt1.end());
//        list<int> lt3 = lt1;
//        list<int> lt4;
//        lt4 = lt1;
//
//        for (auto& ch : lt1)
//        {
//            cout << ch << " ";
//        }
//        cout << endl;
//
//        for (auto& ch : lt2)
//        {
//            cout << ch << " ";
//        }
//        cout << endl;
//
//        for (auto& ch : lt3)
//        {
//            cout << ch << " ";
//        }
//        cout << endl;
//
//        for (auto& ch : lt4)
//        {
//            cout << ch << " ";
//        }
//        cout << endl;
//    }
//}
//
//int main()
//{
//	qutieSix::test_list2();
//	return 0;
//}

#include<iostream>
#include<assert.h>
#include<algorithm>
using namespace std;
#include"list.h"

namespace quiteSix
{
	void test1()
	{
		list<int> lt = { 1,2,3,4,5,6,7,8,9,10 };
		list<int>::const_iterator cit = lt.begin();
		list<int>::const_iterator cit2 = cit;
		while (cit2!=lt.end())
		{
			cout << *cit2 << " ";
			++cit2;
		}
		cout << endl;
	}
}

int main()
{
	quiteSix::test1();
	return 0;
}