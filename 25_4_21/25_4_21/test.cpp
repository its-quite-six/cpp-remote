#include<iostream>
#include<unordered_map>
#include<stack>
#include<vector>
#include<map>
using namespace std;


// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (node == nullptr)
        {
            return nullptr;
        }
        //存放待复制的节点
        stack<Node*> st;
        //用来标识复制过的{原节点，复制节点}
        unordered_map<Node*, Node*> um;

        st.push(node);
        um.insert({ node,new Node(node->val) });
        //栈非空，还要复制
        while (!st.empty())
        {
            Node* src = st.top();
            st.pop();
            //复制邻居节点
            for (auto& cur : src->neighbors)
            {
                //还没有被访问过，要入栈，并new复制节点
                //保证了栈里面的节点对应的复制节点一定存在
                if (um.find(cur) == um.end())
                {
                    st.push(cur);
                    um[cur] = new Node(cur->val);
                }
                //原src待复制节点的neighbors插入对应cur的待复制节点
                um[src]->neighbors.emplace_back(um[cur]);
            }
        }
        return um[node];
    }
};

int main()
{
    Solution s;
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    Node* node3 = new Node(3);
    Node* node4 = new Node(4);

    node1->neighbors.emplace_back(node2);
    node1->neighbors.emplace_back(node4);

    node2->neighbors.emplace_back(node1);
    node2->neighbors.emplace_back(node3);

    node3->neighbors.emplace_back(node2);
    node3->neighbors.emplace_back(node4);

    node4->neighbors.emplace_back(node1);
    node4->neighbors.emplace_back(node3);

    Node* ret = s.cloneGraph(node1);

    int n = 10;

	return 0;
}