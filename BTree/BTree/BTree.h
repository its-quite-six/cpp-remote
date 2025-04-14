#pragma once
using namespace std;

template<class K,size_t M>
struct BTreeNode
{
	BTreeNode()
		:_parent(nullptr)
		,_n(0)
	{
		memset(_keys, K(), sizeof(K) * M);
		memset(_subs, 0, sizeof(BTreeNode*) * (M + 1));
	}
	K _keys[M];
	BTreeNode* _subs[M + 1];
	BTreeNode* _parent;
	size_t _n;
};



template<class K,size_t M>
class BTree
{
	typedef typename BTreeNode<K, M> Node;
public:
	//pair<Node*, int> find(const K& key)
	//{
	//	Node* cur = _root;
	//	Node* parent = nullptr;
	//	int index = 0;
	//	while (cur)
	//	{
	//		//在左孩子
	//		if (key < cur->_keys[index])
	//		{
	//			parent = cur;
	//			cur = cur->_subs[index];
	//			index = 0;
	//		}
	//		else if (key > cur->_keys[index])
	//		{
	//			++index;
	//			//比当前结点的所有值都大，在右孩子
	//			if (index == cur->_n)
	//			{
	//				parent = cur;
	//				cur = cur->_subs[cur->_n];
	//				index = 0;
	//			}
	//		}
	//		else
	//		{
	//			return { cur,index };
	//		}
	//	}
	//	//cur走到nullptr，没找到，返回叶子节点的指针
	//	return { parent,-1 };
	//}

	pair<Node*, int> find(const K& key)
	{
		Node* cur = _root;
		Node* parent = nullptr;

		int begin, end, mid;
		while (cur)
		{
			begin = 0;
			end = cur->_n - 1;
			//二分查找key
			while (begin <= end)
			{
				mid = begin + ((end - begin) >> 1);
				// mid key
				if (cur->_keys[mid] < key)
				{
					begin = mid + 1;
				}
				//key mid
				else if (cur->_keys[mid] > key)
				{
					end = mid - 1;
				}
				else
				{
					return { cur,mid };
				}
			}				
			parent = cur;
			//没有找到，mid是有效位置
			//可能大于或者小于key
			if (cur->_keys[mid] < key)
			{
				cur = cur->_subs[mid + 1];
			}
			else
			{
				cur = cur->_subs[mid];
			}
		}
		//cur走到nullptr，没找到，返回叶子节点的指针
		return { parent,-1 };
	}

	void insertKey(Node* cur, Node* sub, const K& key)
	{
		size_t index = 0;
		while (index < cur->_n)
		{
			//key大于当前位置，往后走
			if (key > cur->_keys[index])
			{
				++index;
			}
			else
			{
				//把index及以后key往后挪动一位
				//右孩子都向右挪动一位
				for (int i = cur->_n - 1; i >= (int)index; --i)
				{
					cur->_keys[i + 1] = cur->_keys[i];
					cur->_subs[i + 2] = cur->_subs[i + 1];
				}
				cur->_keys[index] = key;
				break;
			}
		}
		if (index == cur->_n)
		{
			cur->_keys[index] = key;
		}
		//链接右孩子
		cur->_subs[index + 1] = sub;
		cur->_n++;
	}

	bool insert(const K& key)
	{
		if (_root == nullptr)
		{
			_root = new Node;
			_root->_keys[0] = key;
			_root->_n++;
			return true;
		}
		pair<Node*, int> ret = find(key);
		//不允许冗余
		if (ret.second != -1)
		{
			return false;
		}
		//cur为要插入的叶子结点
		Node* cur = ret.first;
		K newkey = key;
		Node* brother = nullptr;
		while (true)
		{
			insertKey(cur, brother, newkey);
			//未满，结束
			if (cur->_n < M)
			{
				break;
			}
			//满了，分裂出兄弟节点
			brother = new Node;
			size_t mid = M / 2;
			size_t k = 0;
			//左key1 左孩子1 ... 左keyM 左孩子M 右孩子
			for (size_t i = mid + 1; i < M; ++i)
			{
				//分一半key
				brother->_keys[k] = cur->_keys[i];
				cur->_keys[i] = K();
				//分左孩子
				brother->_subs[k] = cur->_subs[i];
				//链接父指针
				if (brother->_subs[k] != nullptr)
				{
					brother->_subs[k]->_parent = brother;
				}
				cur->_subs[i] = nullptr;
				++k;
			}
			//最后一个右孩子
			brother->_subs[k] = cur->_subs[M];
			//链接父指针
			if (brother->_subs[k] != nullptr)
			{
				brother->_subs[k]->_parent = brother;
			}
			cur->_subs[M] = nullptr;

			//修正borther的_n和cur的_n（cur->_n还要提一个中位数给parent）
			brother->_n += M - mid - 1;
			cur->_n -= M - mid;
			//brother的parent指向cur->_parent
			brother->_parent = cur->_parent;

			newkey = cur->_keys[mid];
			cur->_keys[mid] = K();
			//转换成向parent插入一个midkey和brother
			if (cur->_parent == nullptr)
			{
				_root = new Node;
				_root->_keys[0] = newkey;
				_root->_subs[0] = cur;				
				_root->_subs[1] = brother;

				cur->_parent = _root;
				brother->_parent = _root;
				_root->_n++;
				break;
			}
			else
			{
				cur = cur->_parent;
			}
		}
		return true;
	}

	void inorder()
	{
		_inorder(_root);
		cout << endl;
	}
private:
	void _inorder(Node* root)
	{
		if (root == nullptr)
			return;
		//左1 根1 ... 左_n 根_n 右
		for (size_t i = 0; i < root->_n; ++i)
		{
			_inorder(root->_subs[i]);
			cout << root->_keys[i] << " ";
		}
		_inorder(root->_subs[root->_n]);
	}

private:
	Node* _root = nullptr;
};


