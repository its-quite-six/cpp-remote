#pragma once
#include<iostream>
#include<assert.h>
using namespace std;


template<class K, class V>
struct AVLTreeNode
{
	// 需要parent指针，后续更新平衡因子可以看到
	pair<K, V> _kv;
	AVLTreeNode<K, V>* _left;
	AVLTreeNode<K, V>* _right;
	AVLTreeNode<K, V>* _parent;
	int _bf; // balance factor
	AVLTreeNode(const pair<K, V>& kv)
		:_kv(kv)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
		, _bf(0)
	{}
};


// AVL: 二叉搜索树 + 平衡因子的限制
template<class K,class V>
class AVLTree
{
public:
	typedef AVLTreeNode<K,V> Node;
public:
	AVLTree()
		: _root(nullptr)
	{}

	// 在AVL树中插入值为data的节点
	bool Insert(const pair<K, V>& data)
	{
		//空树
		if (_root == nullptr)
		{
			_root = new Node(data);
			return true;
		}
		Node* cur = _root;
		Node* parent = nullptr;
		while (cur)
		{
			//小于根结点，往左走
			if (data.first < cur->_kv.first)
			{
				parent = cur;
				cur = parent->_left;
			}
			//大于根结点，往右走
			else if (data.first > cur->_kv.first)
			{
				parent = cur;
				cur = parent->_right;
			}
			//相等不插入，返回false
			else
			{
				return false;
			}
		}
		cur = new Node(data);
		cur->_parent = parent;
		//比parent小，插入左边
		if (data.first < parent->_kv.first)
		{
			parent->_left = cur;
		}
		//比parent大，插入右边
		else if (data.first > parent->_kv.first)
		{
			parent->_right = cur;
		}

		//调整平衡因子
		//循环条件parent非空
		while (parent)
		{
			if (cur == parent->_left)
			{
				parent->_bf--;
			}
			else
			{
				parent->_bf++;
			}
			//parent的平衡因子变为0，
			// 说明树现在已经平衡了，不需要向上调整
			if (parent->_bf == 0)
			{
				break;
			}
			//现在调整为一边高一边低，高度增加了，要向上调整
			else if (parent->_bf == -1 || parent->_bf == 1)
			{
				//parent已经是根了，不用调整
				if (parent == _root)
				{
					break;
				}
				//parent不是根，需要往上调整
				else
				{
					cur = parent;
					parent = cur->_parent;
				}
			}
			//需要旋转解决
			else if (parent->_bf == -2 || parent->_bf == 2)
			{
				//纯粹左边高，右单旋
				if (parent->_bf == -2 && cur->_bf == -1)
				{
					rotateR(parent);
					break;
				}
				//单纯右边高，左单旋
				else if (parent->_bf == 2 && cur->_bf == 1)
				{
					rotateL(parent);
					break;
				}
				else if (parent->_bf == -2 && cur->_bf == 1)
				{
					rotateLR(parent);
					break;
				}
				else if (parent->_bf == 2 && cur->_bf == -1)
				{
					rotateRL(parent);
					break;
				}
				else
				{
					cout << "balance fator error!" << endl;
					assert(false);
				}
			}
			else
			{
				cout << "Tree is not AVLTree!" << endl;
				assert(false);
			}
		}
		return true;
	}

	// 平衡树的验证
	bool IsBalanceTree()
	{
		return _IsBalanceTree(_root);
	}

	//中序遍历
	void InOrder()
	{
		_inOrder(_root);
		cout << endl;
	}

	//查找
	Node* find(const K& x)
	{
		Node* cur = _root;
		while (cur)
		{
			if (x < cur->_kv.first)
			{
				cur = cur->_left;
			}
			else if (x > cur->_kv.first)
			{
				cur = cur->_right;
			}
			else
			{
				return cur;
			}
		}
		return nullptr;
	}

	//高度
	size_t height()
	{
		return _Height(_root);
	}

private:
	//左右双旋
	void rotateLR(Node* parent)
	{
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		//提前记录subLR的bf，以便后续分类
		int bf = subLR->_bf;
		//先对subL进行左单旋，再对parent进行右单旋
		rotateL(subL);
		rotateR(parent);
		//分情况更新平衡因子
		if (bf == -1)
		{
			subL->_bf = 0;
			parent->_bf = 1;
			subLR->_bf = 0;
		}
		else if (bf == 1)
		{
			subL->_bf = -1;
			parent->_bf = 0;
			subLR->_bf = 0;
		}
		else if (bf == 0)
		{
			subL->_bf = 0;
			parent->_bf = 0;
			subLR->_bf = 0;
		}
		else
		{
			cout << "balance factor error!" << endl;
			assert(false);
		}
	}

	//右左双旋
	void rotateRL(Node* parent)
	{
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		int bf = subRL->_bf;
		rotateR(subR);
		rotateL(parent);
		//分情况更新平衡因子
		if (bf == -1)
		{
			subR->_bf = 1;
			parent->_bf = 0;
			subRL->_bf = 0;
		}
		else if (bf == 1)
		{
			subR->_bf = 0;
			parent->_bf = -1;
			subRL->_bf = 0;
		}
		else if (bf == 0)
		{
			subR->_bf = 0;
			parent->_bf = 0;
			subRL->_bf = 0;
		}
		else
		{
			cout << "balance factor error!" << endl;
			assert(false);
		}
	}

	//右单旋
	void rotateR(Node* parent)
	{
		Node* grandparent = parent->_parent;
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		//1.判断parent是否是根，链接grandparent与subL
		if (grandparent == nullptr)
		{
			_root = subL;
		}
		else
		{
			if (grandparent->_left == parent)
			{
				grandparent->_left = subL;
			}
			else
			{
				grandparent->_right = subL;
			}
		}
		subL->_parent = grandparent;
		//2.链接subL和parent
		subL->_right = parent;
		parent->_parent = subL;
		//3.链接subLR和parent,subLR不为空,subLR的parent要链接parent
		parent->_left = subLR;
		if(subLR)
			subLR->_parent = parent;
		//4.修改平衡因子
		subL->_bf = parent->_bf = 0;
	}

	//左单旋
	void rotateL(Node* parent)
	{
		Node* grandparent = parent->_parent;
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		//1.判断parent是否是根，链接grandparent与subR
		if (grandparent == nullptr)
		{
			_root = subR;
		}
		else
		{
			if (grandparent->_left == parent)
			{
				grandparent->_left = subR;
			}
			else
			{
				grandparent->_right = subR;
			}
		}
		subR->_parent = grandparent;
		//2.链接subR和parent
		subR->_left = parent;
		parent->_parent = subR;
		//3.链接subRL和parent
		parent->_right = subRL;
		if(subRL)
			subRL->_parent = parent;
		//4.修改平衡因子
		subR->_bf = parent->_bf = 0;
	}

	void _inOrder(Node* root)
	{
		if (root == nullptr)
			return;
		_inOrder(root->_left);
		cout << root->_kv.first << ":" << root->_kv.second << endl;
		_inOrder(root->_right);
	}

	// 根据AVL树的概念验证root是否为有效的AVL树
	bool _IsBalanceTree(Node* root)
	{
		if (root == nullptr)
			return true;
		int gap = _Height(root->_right) - _Height(root->_left);
		if (abs(gap) >= 2)
		{
			cout << "not balanceTree!" << endl;
			assert(false);
		}
		if (root->_bf != gap)
		{
			cout << "balance factor error!" << endl;
			assert(false);
		}
		return _IsBalanceTree(root->_left) && _IsBalanceTree(root->_right);
	}
	size_t _Height(Node* root)
	{
		if (root == nullptr)
			return 0;
		size_t left = _Height(root->_left);
		size_t right = _Height(root->_right);
		return left > right ? left + 1 : right + 1;
	}
private:
	Node* _root;
};
