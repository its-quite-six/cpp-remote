#pragma once
#include"RBTree.h"

namespace quiteSix
{
	//template<class K, class V>
	//struct KeyOfT
	//{
	//	const K& operator()(const pair<const K, V>& kv) const
	//	{
	//		return kv.first;
	//	}
	//};

	template<class K, class V>
	class map
	{
	private:
		struct KeyOfT
		{
			const K& operator()(const pair<const K, V>& kv) const
			{
				return kv.first;
			}
		};
	public:
		typedef typename RBTree<K, pair<const K, V>, KeyOfT> tree_type;
		typedef typename tree_type::iterator iterator;
	public:
		pair<iterator,bool> insert(const pair<const K, V>& _data)
		{
			return _t.Insert(_data);
		}
		iterator begin()
		{
			return _t.Begin();
		}
		iterator end()
		{
			return _t.End();
		}

		V& operator[](const K& key)
		{
			pair<iterator, bool> ret = insert({ key,V() });
			iterator it = ret.first;
			return (*it).second;
		}
	private:
		tree_type _t;
	};
}