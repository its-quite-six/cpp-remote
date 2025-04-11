#pragma once
#include<vector>

template<class T>
class union_find_set
{
public:
	union_find_set(const size_t n)
		:_ufs(n,-1)
	{}

	bool Union(int src, int dst)
	{
		int root1 = find_root(src);
		int root2 = find_root(dst);
		if (root1 == root2)
			return false;
		//默认root1集合的数据多，root2往root1合并
		if (abs(_ufs[root1]) < abs(_ufs[root2]))
			swap(root1, root2);
		_ufs[root1] += _ufs[root2];
		_ufs[root2] = root1;
		return true;
	}

	size_t find_root(size_t x)
	{
		size_t root = x;
		while (_ufs[root] >= 0)
		{
			root = _ufs[root];
		}
		//将x到root所用的节点都连接到根
		while (_ufs[x] >= 0)
		{
			size_t parent = _ufs[x];
			_ufs[x] = root;
			x = parent;
		}

		return root;
	}

	size_t size() const
	{
		size_t n = 0;
		for (auto& e : _ufs)
		{
			if (e < 0)
			{
				++n;
			}
		}
		return n;
	}

	bool inset(const size_t x1, const size_t x2)
	{
		return find_root(x1) == find_root(x2);
	}

private:
	vector<T> _ufs;
};