#pragma once
#include "HashTable.h"

namespace quiteSix
{
	template<class K,class V>
	class unordered_map
	{
	private:
		struct unordered_map_KeyOfT
		{
			const K& operator()(const pair<const K, V>& data) const
			{
				return data.first;
			}
		};
	private:
		typedef typename HashBucket<K, pair<const K, V>, unordered_map_KeyOfT> hashbucket;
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
		pair<iterator, bool> insert(const pair<const K, V>& data)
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
		V& operator[](const K& key)
		{
			pair<iterator, bool> ret = insert({ key,V() });
			//iterator->返回data* -> second，省略了一个->
			//返回V&
			return ret.first->second;
		}
	private:
		hashbucket _hb;
	};
}