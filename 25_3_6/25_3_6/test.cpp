#include <iostream>
#include<string>
using namespace std;

class Solution {
public:
    //s为n位数，ch，n代表：10^n
    string _multiply(string s, char ch, size_t n)
    {
        if (ch == '0')
        {
            return "";
        }
        string tmp;
        size_t next = 0;
        for (size_t i = 0; i < s.size(); ++i)
        {
            size_t res = (s[i] - '0') * (ch - '0') + next;
            size_t val = res % 10;
            next = res / 10;
            tmp += val + '0';
        }
        //处理进位
        if (next != 0)
        {
            tmp += next + '0';
        }
        //原先是尾插，逆置一下
        reverse(tmp.begin(), tmp.end());
        for (size_t i = 0; i < n; i++)
        {
            tmp += '0';
        }
        return tmp;
    }

    string addStrings(string num1, string num2) {
        int begin1 = num1.size() - 1, begin2 = num2.size() - 1;
        string s;
        int next = 0;
        //一直加，直到两段都结束
        while (begin1 >= 0 || begin2 >= 0)
        {
            int val1 = begin1 >= 0 ? num1[begin1--] - '0' : 0;
            int val2 = begin2 >= 0 ? num2[begin2--] - '0' : 0;
            //总结果
            int result = val1 + val2 + next;
            //结果除10是进位，%10是本位
            next = result / 10;
            int ch = result % 10;
            //尾插
            s += ch + '0';
        }
        if (next == 1)
        {
            s += '1';
        }
        //算法库里的函数模板，传迭代器
        reverse(s.begin(), s.end());
        return s;
    }

    string multiply(string num1, string num2) {
        if (num1[0] == '0' || num2[0] == '0')
        {
            return "0";
        }
        size_t len = num1.size();
        string* max = &num1;
        string* min = &num2;
        if (num1.size() < num2.size())
        {
            max = &num2;
            min = &num1;
        }
        string res;
        for (size_t i = 0; i < min->size(); i++)
        {
            string num = _multiply(*max, (*min)[min->size() - 1 - i], i);
            res = addStrings(res, num);
        }
        return res;
    }
};

int main()
{
    Solution s;
    string s1("123");
    string s2("456");
    string res = s.multiply(s1, s2);

    cout << res << endl;
    return 0;
}