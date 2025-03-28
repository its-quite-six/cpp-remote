#pragma once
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

namespace hash_table
{
	enum State
	{
		EXIST,
		EMPTY,
		DELETE
	};

	template<class K, class V>
	struct HashData
	{
		pair<K, V> _kv;
		State _state = EMPTY;
	};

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

	template <class K, class V,class Hash = HashFun<K>>
	class HashTable
	{
		typedef typename HashData<K, V> HashData;
		typedef typename HashTable<K, V, Hash> Self;
	public:
		HashTable(const size_t N = 11)
		{
			_tables.resize(N);
		}

		bool insert(const pair<K, V>& kv)
		{
			if (find(kv.first))
				return false;
			//负载因子为0.7时扩容
			if (_n * 10 / _tables.size() >= 7)
			{
				Self newtable(__stl_next_prime(_tables.size() + 1));
				for (size_t i = 0; i < _tables.size(); ++i)
				{
					if (_tables[i]._state == EXIST)
					{
						newtable.insert(_tables[i]._kv);
					}
				}
				_tables.swap(newtable._tables);
			}
			Hash hash;
			size_t tsize = _tables.size();
			size_t hashi = hash(kv.first) % tsize;
			//线性探测
			while (_tables[hashi]._state == EXIST)
			{
				++hashi;
				hashi %= tsize;
			}
			_tables[hashi]._kv = kv;
			_tables[hashi]._state = EXIST;
			++_n;
			return true;
		}

		bool find(const K& key)
		{
			Hash hash;
			size_t tsize = _tables.size();
			size_t hashi = hash(key) % tsize;
			//为delete往后找，可能因为冲突放后面去了
			while (_tables[hashi]._state == EXIST
				|| _tables[hashi]._state == DELETE)
			{
				if (_tables[hashi]._state == EXIST &&
					_tables[hashi]._kv.first == key)
					return true;
				++hashi;
				hashi %= tsize;
			}
			return false;
		}

		bool erase(const K& key)
		{
			Hash hash;
			size_t tsize = _tables.size();
			size_t hashi = hash(key) % tsize;
			//为delete往后找，可能因为冲突放后面去了
			while (_tables[hashi]._state == EXIST
				|| _tables[hashi]._state == DELETE)
			{
				if (_tables[hashi]._state == EXIST &&
					_tables[hashi]._kv.first == key)
					break;
				++hashi;
				hashi %= tsize;
			}
			if (_tables[hashi]._state == EXIST)
			{
				_tables[hashi]._state = DELETE;
				--_n;
				return true;
			}
			else
			{
				return false;
			}
		}
	private:
		vector<HashData> _tables;
		size_t _n = 0; // 表中存储的数据个数
	};
}

namespace hash_bucket
{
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

	template<class K,class V>
	struct ListNode
	{
		ListNode(const pair<K, V>& kv)
			:_kv(kv)
			, _next(nullptr)
		{}
		pair<K, V> _kv;
		ListNode<K, V>* _next;
	};

	template<class K,class V,class Hash = HashFun<K>>
	class HashBucket
	{
	private:
		typedef typename ListNode<K, V> Node;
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


		//h为_bucket[hashi]位置的指针的引用(即头结点指针的引用)
		// newnode为新节点的指针
		void _insert(Node*& h, Node* newnode)
		{
			//因为扩容时也要复用这段尾插的逻辑
			//扩容时拿下的是旧节点，next要统一置空
			newnode->_next = nullptr;
			Node* cur = h;
			//cur为头结点的指针
			if (cur == nullptr)
			{
				h = newnode;
			}
			else
			{
				//将newnode尾插，cur找尾
				Node* prev = nullptr;
				while (cur)
				{
					prev = cur;
					cur = cur->_next;
				}
				prev->_next = newnode;
			}
		}

		bool insert(const pair<K, V>& kv)
		{
			if (find(kv.first))
				return false;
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
						// 将其移动到新的哈希桶中
						while (cur)
						{
							size_t hashi = hash(cur->_kv.first) % newsz;
							//第一个参数传hashi映射新表位置的头指针的引用
							_insert(newbucket[hashi], cur);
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
			size_t hashi = hash(kv.first) % _bucket.size();
			Node* cur = _bucket[hashi];
			Node* newnode = new Node(kv);
			_insert(_bucket[hashi], newnode);
			++_n;
			return true;
		}

		bool find(const K& key)
		{
			Hash hash;
			size_t hashi = hash(key) % _bucket.size();
			Node* cur = _bucket[hashi];
			while (cur)
			{
				if (cur->_kv.first == key)
				{
					return true;
				}
				cur = cur->_next;
			}
			return false;
		}

		bool erase(const K& key)
		{
			Hash hash;
			size_t hashi = hash(key) % _bucket.size();
			Node* cur = _bucket[hashi];
			//cur为头结点的指针
			if (cur == nullptr)
				return false;
			//头删,_bucket[hashi](cur) curNext
			if (cur->_kv.first == key)
			{
				_bucket[hashi] = cur->_next;
				delete cur;
				return true;
			}
			//中间删除
			else
			{
				Node* prev = nullptr;
				//prev cur curNext
				while (cur && cur->_kv.first!=key)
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
					return true;
				}
			}
		}

	private:
		vector<Node*> _bucket;
		size_t _n = 0; // 表中存储的数据个数
	};
}