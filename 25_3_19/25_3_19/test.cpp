#include<iostream>
#include<vector>
#include<stack>
using namespace std;

struct TreeNode {
     int val;
     TreeNode *left;
     TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class BinaryTree
{
    typedef TreeNode Node;
public:
    Node* CreateTree(vector<int>& v,int& i)
    {
        if (v[i] == -1)
        {
            ++i;
            return nullptr;
        }
        TreeNode* root = new Node(v[i]);
        ++i;
        root->left = CreateTree(v, i);
        root->right = CreateTree(v, i);
        return root;
    }
    BinaryTree(vector<int>& v,int& i)
    {
        _root = CreateTree(v, i);
    }
    Node* _root;
};


class Solution {
public:
    bool getPath(TreeNode* root, stack<TreeNode*>& st,TreeNode* x)
    {
        if (root == nullptr)
            return false;
        st.push(root);
        //找到了节点，路径完整了
        if (st.top() == x)
            return true;
        //在左子树或右子树找到了，路径完整了
        if (getPath(root->left, st,x) || getPath(root->right, st,x))
            return true;
        //没有找到，回退root
        st.pop();
        return false;
    }
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        stack<TreeNode*> pst;
        stack<TreeNode*> qst;
        getPath(root, pst, p);
        getPath(root, qst, q);
        //让长的栈和短的栈一样长
        while (pst.size() != qst.size())
        {
            if (pst.size() > qst.size())
            {
                pst.pop();
            }
            else
            {
                qst.pop();
            }
        }
        //找交点
        while (pst.top() != qst.top())
        {
            pst.pop();
            qst.pop();
        }
        return pst.top();
    }
};


void test()
{
    Solution s;
    vector<int> v({ 3,5,6,-1,-1,2,7,-1,-1,4,-1,-1,1,0,-1,-1,8,-1,-1 });
    int i = 0;
    BinaryTree bt(v, i);
    TreeNode* ret = s.lowestCommonAncestor(bt._root, bt._root->left, bt._root->right);
    cout << ret->val << endl;
}

int main()
{
    test();
	return 0;
}



//class Solution {
//public:
//    bool find(TreeNode* root, TreeNode* x)
//    {
//        if (root == nullptr)
//            return false;
//        if (root == x)
//            return true;
//        return find(root->left, x) || find(root->right, x);
//    }
//    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
//        if (root == nullptr)
//            return nullptr;
//        if (root == p || root == q)
//            return root;
//        bool pInLeft = find(root->left, p);
//        bool pInRight = !pInLeft;
//        bool qInLeft = find(root->left, q);
//        bool qInRight = !qInLeft;
//        //1.p,q在不同的左右子树,root就是最近公共祖先
//        //2.p,q都在左子树，递归左子树
//        //3.p,q都在右子树，递归右子树
//        if ((pInLeft && qInRight) || (pInRight && qInLeft))
//        {
//            return root;
//        }
//        else if (pInLeft && qInLeft)
//        {
//            return lowestCommonAncestor(root->left, p, q);
//        }
//        else
//        {
//            return lowestCommonAncestor(root->right, p, q);
//        }
//    }
//};