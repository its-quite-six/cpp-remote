#pragma once

// 枚举值表示颜色
enum Colour
{
	RED,
	BLACK
};

// 这里我们默认按key/value结构实现
template<class K, class V>
struct RBTreeNode
{
	// 这里更新控制平衡也要加入parent指针
	pair<K, V> _kv;
	RBTreeNode<K, V>* _left;
	RBTreeNode<K, V>* _right;
	RBTreeNode<K, V>* _parent;
	Colour _col;
	RBTreeNode(const pair<K, V>& kv)
		:_kv(kv)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
		, _col(RED)
	{}
};

template<class K, class V>
class RBTree
{
	typedef RBTreeNode<K, V> Node;
public:
	bool insert(const pair<K,V>& data)
	{
		if (_root == nullptr)
		{
			_root = new Node(data);
			_root->_col = BLACK;
			return true;
		}
		Node* parent = nullptr;
		Node* cur = _root;
		while (cur)
		{
			//比cur小，往左走
			if (cur->_kv.first > data.first)
			{
				parent = cur;
				cur = parent->_left;
			}
			//比cur大，往右走
			else if (cur->_kv.first < data.first)
			{
				parent = cur;
				cur = parent->_right;
			}
			else
			{
				return false;
			}
		}
		cur = new Node(data);
		//比parent小，链接在左边,否则链接在右边
		if (data.first < parent->_kv.first)
		{
			parent->_left = cur;
		}
		else
		{
			parent->_right = cur;
		}
		cur->_parent = parent;

		//调整部分
		//parent不为空 且 parent的颜色为红色就还要继续调整
		while (parent && parent->_col==RED)
		{
			//grandparent一定非NULL，
			// 因为如果parent如果是根节点，parent就是黑色的
			//parent是黑色的进不来循环
			Node* grandparent = parent->_parent;
			if (parent == grandparent->_left)
			{
				//     g              g
				//   p   u    或    p   u
				// c                 c
				Node* uncle = grandparent->_right;
				//无论cur在左还是右都不影响
				//uncle存在且为红
				if (uncle && uncle->_col == RED)
				{
					parent->_col = uncle->_col = BLACK;
					grandparent->_col = RED;
					//还要向上处理
					cur = grandparent;
					parent = cur->_parent;
				}
				//uncle不存在 或者 uncle存在且为黑
				else
				{
					//     g
					//   p   u
					// c
					//cur为parent的左
					if (cur == parent->_left)
					{
						rotateR(grandparent);
						parent->_col = BLACK;
						grandparent->_col = RED;
						//旧的parent现在的grandparent
						// 已经为黑色了，不需要向上处理
						break;
					}
					//cur为parent的右，不是单纯一边高
					//双旋加变色
					else
					{
						//    g
						//  p   u
						//   c
						rotateL(parent);
						rotateR(grandparent);
						cur->_col = BLACK;
						grandparent->_col = RED;
						//旧的cur现在的grandparent
						//已经变为黑色了，不需要向上处理
						break;
					}
				}
			}
			else
			{
				//     g
				//   u   p
				//		   c
				Node* grandparent = parent->_parent;
				Node* uncle = grandparent->_left;
				//无论cur在左还是右，不影响
				if (uncle && uncle->_col == RED)
				{
					grandparent->_col = RED;
					uncle->_col = parent->_col = BLACK;
					//此时grandparent为红色，需要向上更新
					cur = grandparent;
					parent = cur->_parent;
				}
				// uncle存在且为黑 或者 uncle为空
				else
				{
					//     g
					//   u   p
					//		   c
					//单纯一边高，单旋加变色
					if (cur == parent->_right)
					{
						rotateL(grandparent);
						parent->_col = BLACK;
						grandparent->_col = RED;
						//旧parent新grandparent
						//此时已经为黑，停止更新
						break;
					}
					//    g
					//  u   p
					//    c
					//不是单纯一边高，双旋加变色
					else
					{
						rotateR(parent);
						rotateL(grandparent);
						cur->_col = BLACK;
						grandparent->_col = RED;
						//旧cur新grandparent
						//此时已经为黑，停止更新
						break;
					}
				}
			}
		}
		_root->_col = BLACK;
		return true;
	}

	bool IsBalance()
	{
		if (_root == nullptr)
			return true;
		if (_root->_col == RED)
			return false;
		// 参考值
		int refNum = 0;
		Node* cur = _root;
		while (cur)
		{
			if (cur->_col == BLACK)
			{
				++refNum;
			}
			cur = cur->_left;
		}
		return Check(_root, 0, refNum);
	}

	size_t size()
	{
		return _size(_root);
	}

	void inorder()
	{
		_inorder(_root);
	}
private:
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
		if (subLR)
			subLR->_parent = parent;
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
		if (subRL)
			subRL->_parent = parent;
	}

	size_t _size(Node* root)
	{
		if (root == nullptr)
			return 0;
		return 1 + _size(root->_left) + _size(root->_right);
	}

	bool Check(Node* root, int blackNum, const int refNum)
	{
		if (root == nullptr)
		{
			// 前序遍历走到空时，意味着一条路径就走完了
			//cout << blackNum << endl;
			if (refNum != blackNum)
			{
				cout << "存在黑色结点的数量不相等的路径" << endl;
				return false;
			}
			return true;
		}
		// 检查孩子不太方便，因为孩子有两个，且不?定存在，反过来检查父亲就方便多了
		if (root->_col == RED && root->_parent->_col == RED)
		{
			cout << root->_kv.first << "存在连续的红色结点" << endl;
			return false;
		}
		if (root->_col == BLACK)
		{
			blackNum++;
		}
		return Check(root->_left, blackNum, refNum)
			&& Check(root->_right, blackNum, refNum);
	}

	void _inorder(Node* root)
	{
		if (root == nullptr)
			return;
		_inorder(root->_left);
		cout << root->_kv.first << ":" << root->_kv.second << endl;
		_inorder(root->_right);
	}
private:
	Node* _root = nullptr;
};