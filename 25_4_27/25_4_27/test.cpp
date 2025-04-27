#include<iostream>
#include<vector>
#include<queue>
using namespace std;

//class Solution {
//public:
//    //广度优先遍历，若有更矮树或相等，返回这个值，否则返回INT_MAX
//    int DFS(const int vi, const vector<vector<int>>& matrix_list, const int minHeight)
//    {
//        vector<bool> visited(matrix_list.size(), false);
//        queue<int> q;
//        q.push(vi);
//        int levelSize = q.size();
//        int curHeight = 0;
//        while (!q.empty())
//        {
//            bool update = false;
//            while (levelSize--)
//            {
//                int curi = q.front();
//                q.pop();
//                visited[curi] = true;
//                //以curi为起点出
//                for (int i = 0; i < matrix_list[curi].size(); ++i)
//                {
//                    //未访问过，入队列
//                    if (visited[matrix_list[curi][i]] == false)
//                    {
//                        q.push(matrix_list[curi][i]);
//                        update = true;
//                    }
//                }
//            }
//            levelSize = q.size();
//            if (update)
//            {
//                ++curHeight;
//                if (curHeight > minHeight)
//                {
//                    return INT_MAX;
//                }
//            }
//        }
//        return curHeight;
//    }
//    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
//        //用不到权值，创建二维数组的邻接表,matrix_list[i][j]存放出边顶点下标
//        vector<vector<int>> matrix_list(n, vector<int>());
//        for (int i = 0; i < edges.size(); ++i)
//        {
//            matrix_list[edges[i][1]].emplace_back(edges[i][0]);
//            matrix_list[edges[i][0]].emplace_back(edges[i][1]);
//        }
//        //定义最小树高
//        int minHeight = INT_MAX;
//        vector<int> minV(n, INT_MAX);
//        for (int i = 0; i < n; ++i)
//        {
//            int ret = DFS(i, matrix_list, minHeight);
//            if (ret != INT_MAX)
//            {
//                minV[i] = ret;
//                minHeight = ret;
//            }
//        }
//        vector<int> minVE;
//        for (int i = 0; i < minV.size(); ++i)
//        {
//            if (minV[i] == minHeight)
//            {
//                minVE.emplace_back(i);
//            }
//        }
//        return minVE;
//    }
//};


//class Solution {
//public:
//    void FloydWarshall(vector<vector<int>>& dist, vector<vector<bool>>& matrix_list)
//    {
//        //初始化，入边
//        for (int i = 0; i < matrix_list.size(); i++)
//        {
//            for (int j = 0; j < matrix_list[i].size(); j++)
//            {
//                if(matrix_list[i][j])
//                    dist[i][j] = 1;
//            }
//        }
//        for (int k = 0; k < matrix_list.size(); k++)
//        {
//            for (int i = 0; i < matrix_list.size(); i++)
//            {
//                if (i == k)
//                    continue;
//                for (int j = 0; j < matrix_list[i].size(); j++)
//                {
//                    if (i == j || k==j)
//                        continue;
//                    //更新路径，原来无边，通过中间边相连
//                    //i->k + k->j > i->j
//                    if (dist[i][k]!=INT_MAX && dist[k][j]!=INT_MAX && dist[i][k] + dist[k][j] < dist[i][j])
//                    {
//                        dist[i][j] = dist[i][k] + dist[k][j];
//                    }
//                }
//            }
//        }
//    }
//    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
//        //用到权值，但权值都为1，不需要存，创建二维数组的邻接表,matrix_list[i][j]存放出边顶点下标
//        vector<vector<bool>> matrix_list(n, vector<bool>(n, false));
//        for (int i = 0; i < edges.size(); ++i)
//        {
//            matrix_list[edges[i][1]][edges[i][0]] = true;
//            matrix_list[edges[i][0]][edges[i][1]] = true;
//        }
//        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
//        FloydWarshall(dist, matrix_list);
//        int minHeight = INT_MAX;
//        vector<int> max(n, 0);
//        for (int i = 0; i < n; ++i)
//        {
//            int maxHeight = -1;
//            for (int j = 0; j < n; ++j)
//            {
//                if (dist[i][j]!=INT_MAX && dist[i][j] > maxHeight)
//                {
//                    max[i] = dist[i][j];
//                    maxHeight = dist[i][j];
//                }
//            }
//            if (maxHeight < minHeight)
//            {
//                minHeight = maxHeight;
//            }
//        }
//        vector<int> minV;
//        for (int i = 0; i < max.size(); ++i)
//        {
//            if (max[i] == minHeight)
//            {
//                minV.emplace_back(i);
//            }
//        }
//        return minV;
//    }
//};


//class Solution {
//public:
//    int getLongestIndex(const int vi, const vector<vector<int>>& matrix_list,
//        vector<int>& pPath) {
//        queue<int> q;
//        vector<bool> visited(matrix_list.size(), false);
//        q.push(vi);
//        int index = -1;
//        while (!q.empty()) {
//            int curi = q.front();
//            q.pop();
//            index = curi;
//            visited[curi] = true;
//            for (int i = 0; i < matrix_list[curi].size(); i++) {
//                if (visited[matrix_list[curi][i]] == false) {
//                    q.push(matrix_list[curi][i]);
//                    pPath[matrix_list[curi][i]] = curi;
//                }
//            }
//        }
//        pPath[vi] = -1;
//        return index;
//    }
//    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
//        vector<vector<int>> matrix_list(n, vector<int>());
//        for (size_t i = 0; i < edges.size(); i++) {
//            matrix_list[edges[i][0]].emplace_back(edges[i][1]);
//            matrix_list[edges[i][1]].emplace_back(edges[i][0]);
//        }
//        vector<int> pPath(n, -1);
//        int x = getLongestIndex(0, matrix_list, pPath);
//        int y = getLongestIndex(x, matrix_list, pPath);
//        int length = 0;
//
//        int index = y;
//        while (pPath[index] != -1) {
//            index = pPath[index];
//            ++length;
//        }
//
//        // 高度为奇数
//        int mid = length >> 1;
//        if (length % 2 == 1) {
//            int r1 = -1;
//            int r2 = -1;
//            while (mid--) {
//                r1 = r1 == -1 ? pPath[y] : pPath[r1];
//            }
//            if (r1 != -1)
//                r2 = pPath[r1];
//            else {
//                r1 = 0;
//                r2 = 1;
//            }
//            return { r1, r2 };
//        }
//        else {
//            int r = -1;
//            while (mid--) {
//                r = r == -1 ? pPath[y] : pPath[r];
//            }
//            return { r == -1 ? 0 : r };
//        }
//    }
//};


//int main()
//{
//    Solution s;
//    int n = 6;
//    vector<vector<int>> edges = { {3,0} ,{3,1},{3,2},{3,4},{5,4} };
//    vector<int> ret = s.findMinHeightTrees(n, edges);
//    for (auto& e : ret)
//    {
//        cout << e << " ";
//    }
//    cout << endl;
//	return 0;
//}


//int main()
//{
//    Solution s;
//    int n = 4;
//    vector<vector<int>> edges = { {1, 0},{1, 2},{1, 3} };
//    vector<int> ret = s.findMinHeightTrees(n, edges);
//    for (auto& e : ret)
//    {
//        cout << e << " ";
//    }
//    cout << endl;
//	return 0;
//}

class Solution {
public:
    int getLongestIndex(const int vi, const vector<vector<int>>& matrix_list,
        vector<int>& pPath) {
        queue<int> q;
        vector<bool> visited(matrix_list.size(), false);
        q.push(vi);
        int index = -1;
        while (!q.empty()) {
            int curi = q.front();
            q.pop();
            index = curi;
            visited[curi] = true;
            for (int i = 0; i < matrix_list[curi].size(); i++) {
                if (visited[matrix_list[curi][i]] == false) {
                    q.push(matrix_list[curi][i]);
                    pPath[matrix_list[curi][i]] = curi;
                }
            }
        }
        pPath[vi] = -1;
        return index;
    }
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1)
            return { 0 };
        vector<vector<int>> matrix_list(n, vector<int>());
        for (size_t i = 0; i < edges.size(); i++) {
            matrix_list[edges[i][0]].emplace_back(edges[i][1]);
            matrix_list[edges[i][1]].emplace_back(edges[i][0]);
        }
        vector<int> pPath(n, -1);
        int x = getLongestIndex(0, matrix_list, pPath);
        int y = getLongestIndex(x, matrix_list, pPath);

        vector<int> longestPath;
        while (pPath[y] != -1) {
            longestPath.emplace_back(y);
            y = pPath[y];
        }
        int length = longestPath.size();
        longestPath.emplace_back(y);
        if (length % 2 == 1) {
            return { longestPath[length / 2],longestPath[length / 2 + 1] };
        }
        else
            return { longestPath[length / 2] };
    }
};


int main()
{
    Solution s;
    int n = 2;
    vector<vector<int>> edges = { {0, 1} };
    vector<int> ret = s.findMinHeightTrees(n, edges);
    for (auto& e : ret)
    {
        cout << e << " ";
    }
    cout << endl;
	return 0;
}