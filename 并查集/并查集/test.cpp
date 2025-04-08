#include<iostream>
using namespace std;
#include"UnionFindSet.h"


void test1()
{
	union_find_set<int> ufs(10);
	ufs.Union(0, 6);
	ufs.Union(0, 7);
	ufs.Union(0, 8);

	ufs.Union(1, 3);
	ufs.Union(1, 5);

	ufs.Union(2, 4);
	ufs.Union(2, 9);

	int n = 10;
}


class Solution {
public:
    bool equationsPossible(vector<string>& equations) {
        vector<int> ufs(26, -1);
        auto findRoot = [&ufs](int x) {
            while (ufs[x] >= 0)
            {
                x = ufs[x];
            }
            return x;
            };
        //先遍历一遍，处理==
        for (auto& e : equations)
        {
            if (e[1] == '=')
            {
                int root1 = findRoot(e[0] - 'a');
                int root2 = findRoot(e[3] - 'a');
                if (root1 != root2)
                {
                    ufs[root1] += ufs[root2];
                    ufs[root2] = root1;
                }
            }
            else
            {
                int root1 = findRoot(e[0] - 'a');
                int root2 = findRoot(e[3] - 'a');
                if (root1 == root2)
                {
                    return false;
                }
            }
        }
        return true;
    }
};


int main()
{
    Solution s;
    vector<string> v;
    v.emplace_back("a==b");
    v.emplace_back("b!=c");
    v.emplace_back("c==a");

    cout << s.equationsPossible(v) << endl;


	return 0;
}