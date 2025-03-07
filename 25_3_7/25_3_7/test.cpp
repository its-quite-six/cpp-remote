#include<iostream>
#include<vector>
#include<list>
#include<time.h>
#include<algorithm>
using namespace std;


//class Solution {
//public:
//    //返回res倒数二进制的第一个1的位置，给出这个1左移这个数的值
//    int b1(int res)
//    {
//        int n = 1;
//        int ch = res & n;
//        while (ch != n)
//        {
//            n = n << 1;
//            ch = res & n;
//        }
//        return n;
//    }
//    vector<int> singleNumber(vector<int>& nums) {
//        int res = 0;
//        for (auto& ch : nums)
//        {
//            res ^= ch;
//        }
//        //根据与n的二进制的不同来区分出两组
//        int n = b1(res);
//        vector<int> v1;
//        vector<int> v2;
//        for (size_t i = 0; i < nums.size(); ++i)
//        {
//            if ((nums[i] & n) == n)
//            {
//                v1.push_back(nums[i]);
//            }
//            else
//            {
//                v2.push_back(nums[i]);
//            }
//        }
//        int res1 = res;
//        for (size_t i = 0; i < v1.size(); ++i)
//        {
//            res1 ^= v1[i];
//        }
//        int res2 = res;
//        for (size_t i = 0; i < v2.size(); ++i)
//        {
//            res2 ^= v2[i];
//        }
//        vector<int> v3;
//        v3.push_back(res1);
//        v3.push_back(res2);
//        return v3;
//    }
//};
//
//int main()
//{
//    Solution s;
//    vector<int> v1 = { 1,2,1,3,2,5 };
//    vector<int> v2 = s.singleNumber(v1);
//    for (auto& ch : v2)
//    {
//        cout << ch << " ";
//    }
//    cout << endl;
//    return 0;
//}

//void test_sort()
//{
//	srand((unsigned int)time(nullptr));
//	const size_t N = 10000000;
//	list<int> lt;
//	vector<int> v;
//	for (size_t i = 0; i < N; i++)
//	{
//		int n = rand() + i;
//		lt.push_back(n);
//		v.push_back(n);
//	}
//	int begin1 = clock();
//	lt.sort();
//	int end1 = clock();
//
//	int begin2 = clock();
//	sort(v.begin(), v.end());
//	int end2 = clock();
//
//	cout << "list:" << end1 - begin1 << endl;
//	cout << "vector:" << end2 - begin2 << endl;
//}
//
//void test_sort2()
//{
//	srand((unsigned int)time(nullptr));
//	const size_t N = 10000000;
//	list<int> lt;
//	
//	for (size_t i = 0; i < N; i++)
//	{
//		int n = rand() + i;
//		lt.push_back(n);
//	}
//	int begin1 = clock();
//	lt.sort();
//	int end1 = clock();
//
//	int begin2 = clock();
//	vector<int> v(lt.begin(),lt.end());
//	sort(v.begin(), v.end());
//	list<int> lt2(v.begin(), v.end());
//	int end2 = clock();
//
//	cout << "list:" << end1 - begin1 << endl;
//	cout << "vector copy list,vector sort,list copy vector:" << end2 - begin2 << endl;
//}
//
//
//int main()
//{
//	test_sort();
//	return 0;
//}

//void solution()
//{
//	list<int> lt = { 1,2,3,4,5,6 };
//	int n = 2;
//	list<int>::iterator it = lt.end();
//	while (n--)
//	{
//		--it;
//	}
//	lt.splice(lt.begin(), lt, it);
//	for (auto& e : lt)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//}
//
//
//int main()
//{
//	solution();
//	return 0;
//}



class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int prev = 0, next = 0;
        //prev指向坑,tmp存储现存元素
        while (next < nums.size())
        {
            int tmp = nums[next];
            while (next < nums.size() && nums[next] == tmp)
            {
                ++next;
            }
            if (next < nums.size())
            {
                nums[++prev] = nums[next];
            }
        }
        return prev + 1;
    }
};


int main()
{
    Solution s;
    vector<int> v = { 1,1,2 };
    int k = s.removeDuplicates(v);
    for (int i = 0; i < k; i++)
    {
        cout << v[i] << " ";
    }
    cout << endl;
    return 0;
}