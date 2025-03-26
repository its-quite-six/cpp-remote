#pragma once
#include<assert.h>

// 枚举值表示颜色
enum Colour
{
	RED,
	BLACK
};

//T为节点的数据类型
template<class T>
struct RBTreeNode
{
	// 这里更新控制平衡也要加入parent指针
	T _data;
	RBTreeNode<T>* _left;
	RBTreeNode<T>* _right;
	RBTreeNode<T>* _parent;
	Colour _col;
	RBTreeNode(const T& data)
		:_data(data)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
		, _col(RED)
	{}
};

template<class T,class Ref,class Ptr>
class RBTree_iterator
{
	typedef RBTreeNode<T> Node;
	typedef RBTree_iterator<T, Ref, Ptr> Self;
public:
	RBTree_iterator(Node* cur, Node* root)
		:_cur(cur)
		, _root(root)
	{}
	Ref operator*()
	{
		return _cur->_data;
	}
	Ptr operator->()
	{
		return &(_cur->_data);
	}

	bool operator==(const Self& it) const
	{
		return _cur == it._cur;
	}
	bool operator!=(const Self& it) const
	{
		return _cur != it._cur;
	}

	Self& operator++()
	{
		assert(_cur);
		Node* cur = _cur;
		//cur的右不为空，左 根 右，
		// 说明左和根已经访问完了
		//现在要访问右子树的最左节点(最小节点)
		if (cur->_right)
		{
			Node* minRight = cur->_right;
			while (minRight->_left)
			{
				minRight = minRight->_left;
			}
			_cur = minRight;
		}
		else
		{
			Node* parent = cur->_parent;
			//如果当前节点是父亲的右
			// 说明父亲的左子树 父亲的根 父亲的右子树 都访问完了
			//此时还要继续向上找，直到cur为父亲的左
			//cur为父亲的左代表父亲的左子树访问完了，访问父亲的根
			while (parent && parent->_right == cur)
			{
				cur = parent;
				parent = cur->_parent;
			}
			//不论是 空 或是 非空，都是_cur等于parent
			_cur = parent;
		}
		return *this;
	}

	//中序左 根 右
	//与++逻辑类似，不过是右 根 左
	Self& operator--()
	{
		//若要实现能反向遍历，
		//--到中序的最后一个，即根的最右节点
		if (_cur == nullptr)
		{
			Node* cur = _root;
			while (cur && cur->_right)
			{
				cur = cur->_right;
			}
			_cur = cur;
			return *this;
		}
		Node* cur = _cur;
		// 右 根 左
		//cur的左不为空，
		// 说明右访问完了，根也访问完了，
		// 上一个需要访问的就是左子树的最右节点
		if (cur->_left)
		{
			Node* maxLeft = cur->_left;
			while (maxLeft->_right)
			{
				maxLeft = maxLeft->_right;
			}
			_cur = maxLeft;
		}
		else
		{
			//--也会走到空，与++走到空含义不同
			//--是右根左的空，++是左根右的空
			Node* parent = cur->_parent;
			//右 根 左
			//如果cur是parent的左，
			// 说明parent已经访问完了，要向上找
			//直到cur为parent的右
			while (parent && parent->_left == cur)
			{
				cur = parent;
				parent = cur->_parent;
			}
			//不论是 空 或是 非空，都是_cur等于parent
			_cur = parent;
		}
		return *this;
	}
private:
	Node* _cur;
	Node* _root;
};


//第一个参数传key，第二个参数传节点的数据类型
//第三个参数传仿函数，以便插入时获取节点的Key进行比较
template<class Key, class T,class KeyOfT>
class RBTree
{
public:
	typedef RBTreeNode<T> Node;
	typedef RBTree_iterator<T, T&, T*> iterator;
	typedef RBTree_iterator<T, const T&, const T*> const_iterator;
public:
	iterator Begin()
	{
		Node* cur = _root;
		while (cur && cur->_left)
		{
			cur = cur->_left;
		}
		return iterator(cur, _root);
	}
	iterator End()
	{
		return iterator(nullptr, _root);
	}

	~RBTree()
	{
		destory(_root);
	}
	
	pair<iterator,bool> Insert(const T& data)
	{
		if (_root == nullptr)
		{
			_root = new Node(data);
			_root->_col = BLACK;
			return { iterator(_root,_root),true };
		}
		KeyOfT kot;
		Node* parent = nullptr;
		Node* cur = _root;
		while (cur)
		{
			//比cur小，往左走
			if (kot(cur->_data)> kot(data))
			{
				parent = cur;
				cur = parent->_left;
			}
			//比cur大，往右走
			else if (kot(cur->_data) < kot(data))
			{
				parent = cur;
				cur = parent->_right;
			}
			else
			{
				return { iterator(cur,_root),false };
			}
		}
	    Node* newnode = new Node(data);
		cur = newnode;
		//比parent小，链接在左边,否则链接在右边
		if (kot(data) < kot(parent->_data))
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
		return { iterator(newnode, _root), true };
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

	void destory(Node* root)
	{
		if (root == nullptr)
			return;
		destory(root->_left);
		destory(root->_right);
		delete root;
		root = nullptr;
	}
private:
	Node* _root = nullptr;
};