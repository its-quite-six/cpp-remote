#pragma once

namespace key_value
{
	template<class K,class V>
	struct BSTreeNode
	{
		BSTreeNode(const K& key, const V& value)
			:_key(key)
			, _value(value)
			, _left(nullptr)
			, _right(nullptr)
		{}
		K _key;
		V _value;
		BSTreeNode<K,V>* _left;
		BSTreeNode<K,V>* _right;
	};

	template<class K, class V>
	class BSTree
	{
		typedef BSTreeNode<K, V> Node;
	public:

		BSTree() = default;

		Node* CreateTree(Node* root,Node* src)
		{
			if (src == nullptr)
				return nullptr;
			root = new Node(src->_key,src->_value);
			root->_left = CreateTree(root,src->_left);
			root->_right = CreateTree(root,src->_right);
			return root;
		}

		BSTree(const BSTree<K,V>& bst)
		{
			_root = CreateTree(nullptr,bst._root);
		}

		BSTree& operator=(BSTree<K, V> tmp)
		{
			swap(_root, tmp._root);
			return *this;
		}

		void destory(Node* root)
		{
			if (root == nullptr)
				return;
			destory(root->_left);
			destory(root->_right);
			delete root;
		}

		~BSTree()
		{
			destory(_root);
		}

		bool Insert(const K& key, const V& value)
		{
			Node* newnode = new Node(key, value);
			if (_root == nullptr)
			{
				_root = newnode;
				return true;
			}
			Node* parent = nullptr;
			Node* cur = _root;
			while (cur)
			{
				//比cur的key小，往左边走
				if (cur->_key > key)
				{
					parent = cur;
					cur = parent->_left;
				}
				//比cur的key大，往右边走
				else if (cur->_key<key)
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
			//此时cur在空位置
			//还需判断插在左还是右
			//无需比较相等逻辑，相等不会出来
			if (parent->_key > key)
			{
				parent->_left = newnode;
			}
			else
			{
				parent->_right = newnode;
			}
			return true;
		}
		Node* Find(const K& key)
		{
			Node* cur = _root;
			while (cur)
			{
				//往左走
				if (cur->_key > key)
				{
					cur = cur->_left;
				}
				//往右走
				else if(cur->_key < key)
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
		//1.叶子节点，无需托孤
		//2.左节点为空或右节点为空，托孤,
		// 把1视为2的一种特殊情况，左节点为空或右节点为空
		//3.左右节点均不为空，托给一个节点不行
		//找出替代者
		//左子树的最大值（即左子树最右节点）
		// 或右子树的最小值（即右子树的最左节点）
		bool Erase(const K& key)
		{
			Node* parent = nullptr;
			Node* cur = _root;
			while (cur)
			{
				//往左走
				if (cur->_key > key)
				{
					parent = cur;
					cur = parent->_left;
				}
				//往右走
				else if(cur->_key < key)
				{
					parent = cur;
					cur = parent->_right;
				}
				//找到要被删除的节点了
				else
				{
					//左节点为空,托孤右
					if (cur->_left == nullptr)
					{
						//此时cur为根，父节点为空
						//_root指向cur的右节点
						if (parent == nullptr)
						{
							_root = cur->_right;
						}
						else
						{
							//判断cur是parent的左节点还是右节点
							if (parent->_left == cur)
							{
								parent->_left = cur->_right;
							}
							else
							{
								parent->_right = cur->_right;
							}
						}
						delete cur;
					}
					//右节点为空，托孤左
					else if(cur->_right == nullptr)
					{
						//此时cur为根，父节点为空
						//_root指向cur的左节点
						if (parent == nullptr)
						{
							_root = cur->_left;
						}
						else
						{
							//判断cur是parent的左节点还是右节点
							if (parent->_left == cur)
							{
								parent->_left = cur->_left;
							}
							else
							{
								parent->_right = cur->_left;
							}
						}
						delete cur;
					}
					//左右均不为空
					//以下实现为找右子树的最小值
					else
					{
						//已经保证左右不为空
						Node* minRightParent = cur;
						Node* minRight = cur->_right;
						//左子树不为空就继续
						while (minRight->_left)
						{
							minRightParent = minRight;
							minRight = minRightParent->_left;
						}
						//把minRight的key和value给cur，
						//minRight->_right托孤给minRightParent
						//删除minRight
						cur->_key = minRight->_key;
						cur->_value = minRight->_value;
						//判断minRight是minRightParent的左节点还是右节点
						if (minRight == minRightParent->_left)
						{
							minRightParent->_left = minRight->_right;
						}
						else
						{
							minRightParent->_right = minRight->_right;
						}
						delete minRight;
					}
					return true;
				}
			}
			return false;
		}
		void InOrder()
		{
			_InOrder(_root);
			cout << endl;
		}
	private:
		void _InOrder(Node* root)
		{
			if (root == nullptr)
			{
				return;
			}
			_InOrder(root->_left);
			cout << root->_key << ":" << root->_value << endl;
			_InOrder(root->_right);
		}
		Node* _root = nullptr;
	};
}


namespace key
{
	template<class K>
	struct BSTreeNode
	{
		BSTreeNode(const K& key)
			:_key(key)
			, _left(nullptr)
			, _right(nullptr)
		{}
		K _key;
		BSTreeNode<K>* _left;
		BSTreeNode<K>* _right;
	};

	template<class K>
	class BSTree
	{
		typedef BSTreeNode<K> Node;
	public:

		BSTree() = default;

		Node* CreateTree(Node* root, Node* src)
		{
			if (src == nullptr)
				return nullptr;
			root = new Node(src->_key);
			root->_left = CreateTree(root, src->_left);
			root->_right = CreateTree(root, src->_right);
			return root;
		}

		BSTree(const BSTree<K>& bst)
		{
			_root = CreateTree(nullptr, bst._root);
		}

		BSTree& operator=(BSTree<K> tmp)
		{
			swap(_root, tmp._root);
			return *this;
		}

		void destory(Node* root)
		{
			if (root == nullptr)
				return;
			destory(root->_left);
			destory(root->_right);
			delete root;
		}

		~BSTree()
		{
			destory(_root);
		}

		bool Insert(const K& key)
		{
			Node* newnode = new Node(key);
			if (_root == nullptr)
			{
				_root = newnode;
				return true;
			}
			Node* parent = nullptr;
			Node* cur = _root;
			while (cur)
			{
				//比cur的key小，往左边走
				if (cur->_key > key)
				{
					parent = cur;
					cur = parent->_left;
				}
				//比cur的key大，往右边走
				else if (cur->_key < key)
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
			//此时cur在空位置
			//还需判断插在左还是右
			//无需比较相等逻辑，相等不会出来
			if (parent->_key > key)
			{
				parent->_left = newnode;
			}
			else
			{
				parent->_right = newnode;
			}
			return true;
		}
		Node* Find(const K& key)
		{
			Node* cur = _root;
			while (cur)
			{
				//往左走
				if (cur->_key > key)
				{
					cur = cur->_left;
				}
				//往右走
				else if (cur->_key < key)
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
		//1.叶子节点，无需托孤
		//2.左节点为空或右节点为空，托孤,
		// 把1视为2的一种特殊情况，左节点为空或右节点为空
		//3.左右节点均不为空，托给一个节点不行
		//找出替代者
		//左子树的最大值（即左子树最右节点）
		// 或右子树的最小值（即右子树的最左节点）
		bool Erase(const K& key)
		{
			Node* parent = nullptr;
			Node* cur = _root;
			while (cur)
			{
				//往左走
				if (cur->_key > key)
				{
					parent = cur;
					cur = parent->_left;
				}
				//往右走
				else if (cur->_key < key)
				{
					parent = cur;
					cur = parent->_right;
				}
				//找到要被删除的节点了
				else
				{
					//左节点为空,托孤右
					if (cur->_left == nullptr)
					{
						//此时cur为根，父节点为空
						//_root指向cur的右节点
						if (parent == nullptr)
						{
							_root = cur->_right;
						}
						else
						{
							//判断cur是parent的左节点还是右节点
							if (parent->_left == cur)
							{
								parent->_left = cur->_right;
							}
							else
							{
								parent->_right = cur->_right;
							}
						}
						delete cur;
					}
					//右节点为空，托孤左
					else if (cur->_right == nullptr)
					{
						//此时cur为根，父节点为空
						//_root指向cur的左节点
						if (parent == nullptr)
						{
							_root = cur->_left;
						}
						else
						{
							//判断cur是parent的左节点还是右节点
							if (parent->_left == cur)
							{
								parent->_left = cur->_left;
							}
							else
							{
								parent->_right = cur->_left;
							}
						}
						delete cur;
					}
					//左右均不为空
					//以下实现为找右子树的最小值
					else
					{
						//已经保证左右不为空
						Node* minRightParent = cur;
						Node* minRight = cur->_right;
						//左子树不为空就继续
						while (minRight->_left)
						{
							minRightParent = minRight;
							minRight = minRightParent->_left;
						}
						//把minRight的key和value给cur，
						//minRight->_right托孤给minRightParent
						//删除minRight
						cur->_key = minRight->_key;
						//判断minRight是minRightParent的左节点还是右节点
						if (minRight == minRightParent->_left)
						{
							minRightParent->_left = minRight->_right;
						}
						else
						{
							minRightParent->_right = minRight->_right;
						}
						delete minRight;
					}
					return true;
				}
			}
			return false;
		}
		void InOrder()
		{
			_InOrder(_root);
			cout << endl;
		}
	private:
		void _InOrder(Node* root)
		{
			if (root == nullptr)
			{
				return;
			}
			_InOrder(root->_left);
			cout << root->_key << endl;
			_InOrder(root->_right);
		}
		Node* _root = nullptr;
	};
}