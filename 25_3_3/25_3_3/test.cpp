#include <iostream>
using namespace std;

//int main()
//{
//	string s("xxxx");
//	cout << s << endl;
//	return 0;
//}


class Solution {
public:
    bool isPalindrome(string s) {
        string str;
        for (char ch : s)
        {
            if (ch >= 'a' && ch <= 'z')
            {
                str += ch;
            }
            else if (ch >= 'A' && ch <= 'Z')
            {
                str += ch + 32;
            }
        }
        int left = 0, right = str.size() - 1;
        while (left < right)
        {
            //一处不相等，不是回文
            if (str[left] != str[right])
            {
                return false;
            }
            ++left;
            --right;
        }
        return true;
    }
};


int main()
{
    string s("0P");
    Solution sol;
    bool result = sol.isPalindrome(s);
    cout << result << endl;
    return 0;
}