#pragma once
#include "HashTable.h"

namespace quiteSix
{
	template<class K>
	class unordered_set
	{
	private:
		struct unordered_set_KeyOfT
		{
			const K& operator()(const K& data) const
			{
				return data;
			}
		};
	private:
		typedef typename HashBucket<K, const K, unordered_set_KeyOfT> hashbucket;
		typedef typename hashbucket::Iterator iterator;
		typedef typename hashbucket::ConstIterator const_iterator;
	public:
		iterator begin()
		{
			return _hb.Begin();
		}
		iterator end()
		{
			return _hb.End();
		}
		pair<iterator, bool> insert(const K& data)
		{
			return _hb.Insert(data);
		}
		iterator find(const K& key)
		{
			return _hb.Find(key);
		}
		bool erase(const K& key)
		{
			return _hb.Erase(key);
		}
	private:
		hashbucket _hb;
	};
}