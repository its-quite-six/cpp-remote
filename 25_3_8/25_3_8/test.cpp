#include <iostream>
#include<vector>
#include<string>

using namespace std;

//class Solution {
//public:
//    int MoreThanHalfNum_Solution(vector<int> numbers) {
//        int cond = -1;
//        int cnt = 0;
//        for (int i = 0; i < numbers.size(); ++i) {
//            if (cnt == 0) {
//                cond = numbers[i];
//                ++cnt;
//            }
//            else {
//                if (cond == numbers[i]) ++cnt;
//                else --cnt;
//            }
//
//        }
//        return cond;
//    }
//};
//
//int main()
//{
//    Solution s;
//    vector<int> v = { 1,2,3,2,2,2,5,4,2 };
//    int ret = s.MoreThanHalfNum_Solution(v);
//    cout << ret << endl;
//    return 0;
//}


class Solution {
public:
    //一个字符串数组的排列与num对应的字符串组合
    void _letter(vector<string>& co, const string& s)
    {
        vector<string> tmp = co;
        //提前开空间
        co.reserve(tmp.size() * s.size());
        int k = 0;
        for (size_t i = 0; i < s.size(); ++i)
        {
            for (size_t j = 0; j < tmp.size(); ++j)
            {
                //出入字符串组合和先字符的拼接
                //{"a","b","c"} + {'d','e','f'}
                //  co[0] = "a" + 'd';
                if (i == 0)
                {
                    co[k++] = tmp[j] + s[i];
                }
                else
                {
                    co.push_back(tmp[j] + s[i]);
                }
            }
        }
    }

    vector<string> letterCombinations(string digits) {
        vector<string> v;
        static string s[] = { "0","0","abc","def","ghi","jkl","mno"
                            ,"pqrs","tuv","wxyz" };
        if (digits.size() == 0)
        {
            return v;
        }
        //先读入一个组合
        for (char ch : s[digits[0] - '0'])
        {
            v.push_back(string(1, ch));
        }
        for (size_t i = 1; i < digits.size(); ++i)
        {
            _letter(v, s[digits[i] - '0']);
        }
        return v;
    }
};



int main()
{
    Solution s;
    string s1("23");
    vector<string> v = s.letterCombinations(s1);
    for (auto& ch : v)
    {
        cout << ch << " ";
    }
    cout << endl;
    return 0;
}