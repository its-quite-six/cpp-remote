#pragma once
using namespace std;
#include<vector>
#include<string>
#include<algorithm>
#include<assert.h>

static const int __stl_num_primes = 28;
static const unsigned long __stl_prime_list[__stl_num_primes] =
{
  53,         97,         193,       389,       769,
  1543,       3079,       6151,      12289,     24593,
  49157,      98317,      196613,    393241,    786433,
  1572869,    3145739,    6291469,   12582917,  25165843,
  50331653,   100663319,  201326611, 402653189, 805306457,
  1610612741, 3221225473, 4294967291
};

inline unsigned long __stl_next_prime(unsigned long n)
{
	const unsigned long* first = __stl_prime_list;
	const unsigned long* last = __stl_prime_list + __stl_num_primes;
	const unsigned long* pos = lower_bound(first, last, n);
	return pos == last ? *(last - 1) : *pos;
}

template<class K>
struct HashFun
{
	size_t operator()(const K& key)
	{
		return static_cast<size_t>(key);
	}
};
template<>
struct HashFun<string>
{
	size_t operator()(const string& key)
	{
		size_t ret = 0;
		for (auto e : key)
		{
			ret += e;
			ret *= 131;
		}
		return ret;
	}
};

template<class T>
struct ListNode
{
	ListNode(const T& data)
		:_data(data)
		, _next(nullptr)
	{}
	T _data;
	ListNode<T>* _next;
};

template<class T, class KOfT,class Ref,class Ptr, class Hash>
class HashBucket_iterator
{
private:
	typedef typename ListNode<T> Node;
	typedef typename HashBucket_iterator<T, KOfT, Ref, Ptr, Hash> Self;
public:
	HashBucket_iterator(Node* node,const vector<Node*>* bucket)
		:_node(node)
		,_bucket(bucket)
	{}
	Ref operator*()
	{
		return _node->_data;
	}
	Ptr operator->()
	{
		return &_node->_data;
	}
	bool operator!=(const Self& hbit)
	{
		return _node != hbit._node;
	}
	bool operator==(const Self& hbit)
	{
		return _node == hbit._node;
	}

	Self& operator++()
	{
		assert(_node);
		//下一个为空，已经是单链表的尾了
		if (_node->_next == nullptr)
		{
			KOfT kot;
			size_t hashi = kot(_node->_data) % (*_bucket).size();
			++hashi;
			//找下一个不为空的头
			while (hashi < (*_bucket).size())
			{
				if ((*_bucket)[hashi] != nullptr)
				{
					_node = (*_bucket)[hashi];
					return *this;
				}
				++hashi;
			}
			//vector被遍历完了
			_node = nullptr;
			return *this;
		}
		else
		{
			_node = _node->_next;
		}
		return *this;
	}
private:
	Node* _node;
	const vector<Node*>* _bucket;
};

template<class K, class T,class KOfT, class Hash = HashFun<K>>
class HashBucket
{
private:
	typedef typename ListNode<T> Node;
public:
	typedef typename HashBucket_iterator<T, KOfT, T&, T*, Hash> Iterator;
	typedef typename HashBucket_iterator<T, KOfT, const T&, const T*, Hash> ConstIterator;
public:
	HashBucket(const size_t sz = 11)
	{
		_bucket.resize(sz);
	}

	~HashBucket()
	{
		for (size_t i = 0; i < _bucket.size(); ++i)
		{
			if (_bucket[i] != nullptr)
			{
				Node* cur = _bucket[i];
				Node* next = cur->_next;
				while (cur)
				{
					delete cur;
					cur = next;
					if (cur)
						next = cur->_next;
				}
			}
		}
	}

	Iterator Begin()
	{
		Node* begin = nullptr;
		size_t curi = 0;
		while (curi<_bucket.size())
		{
			if (_bucket[curi])
			{
				begin = _bucket[curi];
				break;
			}
			++curi;
		}
		return Iterator(begin, &_bucket);
	}

	Iterator End()
	{
		return Iterator(nullptr, &_bucket);
	}

	pair<Iterator,bool> Insert(const T& data)
	{
		KOfT kot;
		Iterator it = Find(kot(data));
		//找到了，插入失败
		if (it != End())
			return { it,false };
		//负载因子等于1时，扩容
		if (_n == _bucket.size())
		{
			//思路:将原哈希桶的节点拿下来，插入到新的桶
			vector<Node*> newbucket;
			newbucket.resize(__stl_next_prime(_bucket.size()) + 1);
			size_t newsz = newbucket.size();
			Hash hash;
			//按原桶的vector下标遍历
			for (size_t i = 0; i < _bucket.size(); ++i)
			{
				if (_bucket[i] != nullptr)
				{
					Node* cur = _bucket[i];
					Node* next = cur->_next;
					//cur即为当前遍历的节点
					// 将其 头插 到新的哈希桶中
					while (cur)
					{
						size_t hashi = hash(kot(cur->_data)) % newsz;
						//头插，cur head，cur成为新的头
						cur->_next = newbucket[hashi];
						newbucket[hashi] = cur;
						//迭代
						cur = next;
						if (cur)
							next = cur->_next;
					}
				}
				_bucket[i] = nullptr;
			}
			_bucket.swap(newbucket);
		}
		Hash hash;
		size_t hashi = hash(kot(data)) % _bucket.size();
		Node* newnode = new Node(data);
		//头插，newnode head，newnode成为新的头
		newnode->_next = _bucket[hashi];
		_bucket[hashi] = newnode;
		++_n;
		return { { newnode,&_bucket }, false };
	}

	Iterator Find(const K& key)
	{
		Hash hash;
		KOfT kot;
		size_t hashi = hash(key) % _bucket.size();
		Node* cur = _bucket[hashi];
		while (cur)
		{
			if (kot(cur->_data) == key)
			{
				return { cur,&_bucket };
			}
			cur = cur->_next;
		}
		return { nullptr,&_bucket };
	}

	bool Erase(const K& key)
	{
		Hash hash;
		KOfT kot;
		size_t hashi = hash(key) % _bucket.size();
		Node* cur = _bucket[hashi];
		//cur为头结点的指针
		if (cur == nullptr)
			return false;
		//头删,_bucket[hashi](cur) curNext
		if (kot(cur->_data) == key)
		{
			_bucket[hashi] = cur->_next;
			delete cur;
			--_n;
			return true;
		}
		//中间删除
		else
		{
			Node* prev = nullptr;
			//prev cur curNext
			while (cur && kot(cur->_data) != key)
			{
				prev = cur;
				cur = cur->_next;
			}
			if (cur == nullptr)
			{
				return false;
			}
			else
			{
				prev->_next = cur->_next;
				delete cur;
				--_n;
				return true;
			}
		}
	}
private:
	vector<Node*> _bucket;
	size_t _n = 0; // 表中存储的数据个数
};