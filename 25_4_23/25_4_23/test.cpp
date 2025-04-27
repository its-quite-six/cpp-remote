#include<iostream>
#include<vector>
#include<queue>

using namespace std;

//class Solution {
//public:
//    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
//        vector<vector<bool>> matrix(numCourses, vector<bool>(numCourses, false));
//        //入边，构建图
//        for (size_t i = 0; i < prerequisites.size(); ++i)
//        {
//            matrix[prerequisites[i][0]][prerequisites[i][1]] = true;
//        }
//        for (size_t i = 0; i < numCourses; i++)
//        {
//            for (size_t j = 0; j < numCourses; j++)
//            {
//                cout << matrix[i][j] << " ";
//            }
//            cout << endl;
//        }
//        cout << endl;
//
//        int n = numCourses;
//        vector<bool> selected(numCourses, false);
//        while (n--)
//        {
//            bool select = false;
//            //遍历顶点集选点
//            for (size_t i = 0; i < numCourses; ++i)
//            {
//                if (selected[i] == false)
//                {
//                    //查看一列，有无入边
//                    size_t j = 0;
//                    for (; j < numCourses; ++j)
//                    {
//                        //有入边
//                        if (matrix[j][i] == true)
//                        {
//                            break;
//                        }
//                    }
//                    //无入边，选择这个点
//                    if (j == numCourses)
//                    {
//                        selected[i] = true;
//                        select = true;
//                        for (size_t k = 0; k < numCourses; ++k)
//                        {
//                            matrix[i][k] = false;
//                        }
//                        break;
//                    }
//                }
//            }
//            //没有选出点，图中有环
//            if (select == false)
//            {
//                return false;
//            }
//        }
//        return true;
//    }
//};

//int main()
//{
//    Solution s;
//    int numCourses = 2;
//    vector<vector<int>> prerequisites = { {1,0} };
//    bool ret = s.canFinish(numCourses, prerequisites);
//    cout << ret << endl;
//    return 0;
//}


//class Solution {
//public:
//    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
//        vector<vector<bool>> matrix(numCourses, vector<bool>(numCourses, false));
//        //定义入度数组，相对映射
//        vector<int> indeg(numCourses, 0);
//        //构建图，增加入度
//        for (size_t i = 0; i < prerequisites.size(); ++i)
//        {
//            matrix[prerequisites[i][0]][prerequisites[i][1]] = true;
//            //入度加1
//            ++indeg[prerequisites[i][1]];
//        }
//        queue<int> q;
//        //选出读入为0的顶点
//        for (size_t i = 0; i < numCourses; ++i)
//        {
//            if (indeg[i] == 0)
//            {
//                q.push(i);
//            }
//        }
//        //一来就选不出
//        if (q.empty())
//        {
//            return false;
//        }
//        //BFS
//        while (!q.empty())
//        {
//            int vi = q.front();
//            q.pop();
//            //删除出边，--对应的入边
//            for (size_t j = 0; j < numCourses; j++)
//            {
//                if (matrix[vi][j] == true)
//                {
//                    matrix[vi][j] = false;
//                    --indeg[j];
//                    if (indeg[j] == 0)
//                    {
//                        q.push(j);
//                    }
//                }
//            }
//            //选出读入为0的顶点
//            for (size_t i = 0; i < numCourses; ++i)
//            {
//                if (indeg[i] == 0)
//                {
//                    q.push(i);
//                }
//            }
//        }
//        //如果入边表中还有入边的，有环
//        for (size_t i = 0; i < numCourses; ++i)
//        {
//            if (indeg[i] > 0)
//            {
//                return false;
//            }
//        }
//        return true;
//    }
//};

//class Solution {
//private:
//    vector<vector<int>> edges;
//    vector<int> indeg;
//
//public:
//    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
//        edges.resize(numCourses);
//        indeg.resize(numCourses);
//        for (const auto& info : prerequisites) {
//            edges[info[1]].push_back(info[0]);
//            ++indeg[info[0]];
//        }
//
//        queue<int> q;
//        for (int i = 0; i < numCourses; ++i) {
//            if (indeg[i] == 0) {
//                q.push(i);
//            }
//        }
//
//        int visited = 0;
//        while (!q.empty()) {
//            ++visited;
//            int u = q.front();
//            q.pop();
//            for (int v : edges[u]) {
//                --indeg[v];
//                if (indeg[v] == 0) {
//                    q.push(v);
//                }
//            }
//        }
//
//        return visited == numCourses;
//    }
//};


class Solution {
private:
    vector<vector<int>> matrix_list;
    vector<int> indeg;
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        ////用二维数组模拟邻接表
        //vector<vector<int>> matrix_list(numCourses, vector<int>());
        ////定义入度数组，相对映射
        //vector<int> indeg(numCourses, 0);
        matrix_list.resize(numCourses, vector<int>());
        indeg.resize(numCourses, 0);
        //构建图，增加入度
        //图的权值存 （行顶点下标） 连接出去的 （列顶点下标）
        for (size_t i = 0; i < prerequisites.size(); ++i)
        {
            matrix_list[prerequisites[i][1]].emplace_back(prerequisites[i][0]);
            //入度加1
            ++indeg[prerequisites[i][0]];
        }
        queue<int> q;
        //选出读入为0的顶点
        for (size_t i = 0; i < numCourses; ++i)
        {
            if (indeg[i] == 0)
            {
                q.push(i);
            }
        }
        int num = 0;
        //BFS
        while (!q.empty())
        {
            int vi = q.front();
            q.pop();
            ++num;
            //删除出边（可不删，只需--对应的入边），
            //matrix_list存的就是出边，没有存无边（邻接表）
            //vi到matrix[vi][j]，为顶点到顶点
            for (size_t j = 0; j < matrix_list[vi].size(); j++)
            {
                if (--indeg[matrix_list[vi][j]] == 0)
                {
                    q.push(matrix_list[vi][j]);
                }
            }
        }
        return num == numCourses;
    }
};

int main()
{
    Solution s;
    int numCourses = 5;
    vector<vector<int>> prerequisites = { {1, 4} ,{2, 4},{3, 1},{3, 2} };
    bool ret = s.canFinish(numCourses, prerequisites);
    cout << ret << endl;
    return 0;
}