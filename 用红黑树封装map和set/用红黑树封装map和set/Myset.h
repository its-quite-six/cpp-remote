#pragma once
#include"RBTree.h"

namespace quiteSix
{
	//template<class K>
	//struct KeyOfT
	//{
	//	const K& operator()(const K& key) const
	//	{
	//		return key;
	//	}
	//};

	template<class K>
	class set
	{
	private:
		struct KeyOfT
		{
			const K& operator()(const K& key) const
			{
				return key;
			}
		};
	public:
	typedef typename RBTree<K,const K, KeyOfT> tree_type;
	typedef typename tree_type::iterator iterator;
	public:
		pair<iterator, bool> insert(const K& data)
		{
			return _t.Insert(data);
		}
		iterator begin()
		{
			return _t.Begin();
		}
		iterator end()
		{
			return _t.End();
		}
	private:
		tree_type _t;
	};
}