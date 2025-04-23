#pragma once
#include<vector>
#include<map>
#include<queue>
#include<set>
#include"UnionFindSet.h"

namespace matrix
{
	template<class V, class W, W MAX_W = INT_MAX, bool Direction = false>
	class graph
	{
		typedef typename graph<V, W, MAX_W, Direction> Self;
	public:
		graph() = default;

		graph(const vector<V>& v)
		{
			_vertex.resize(v.size());
			for (size_t i = 0; i < v.size(); ++i)
			{
				_vertex[i] = v[i];
				_indexMap[v[i]] = i;
			}
			_matrix.reserve(v.size());
			for (size_t i = 0; i < v.size(); ++i)
			{
				_matrix.emplace_back(vector<int>(v.size(), MAX_W));
			}
		}

		int getIndex(const V& v)
		{
			if (_indexMap.find(v) == _indexMap.end())
			{
				string s("顶点不存在");
				throw s;
			}
			else
			{
				return _indexMap[v];
			}
		}

		void _addEdge(const size_t srci, const size_t dsti, const W& weight)
		{
			_matrix[srci][dsti] = weight;
			//无向图
			if (Direction == false)
			{
				_matrix[dsti][srci] = weight;
			}
		}

		//手动添加边
		void addEdge(const V& src, const V& dst, const W& weight)
		{
			_addEdge(getIndex(src), getIndex(dst), weight);
		}

		void print()
		{
			//打印顶点对应下标
			for (size_t i = 0; i < _vertex.size(); i++)
			{
				cout << _vertex[i] << ":" << _indexMap[_vertex[i]] << endl;
			}
			cout << endl;

			printf("      ");
			for (size_t i = 0; i < _vertex.size(); ++i)
			{
				printf("%-6d", i);
			}
			cout << endl;

			//打印邻接矩阵
			for (size_t i = 0; i < _vertex.size(); ++i)
			{
				printf("%-6d", i);
				for (size_t j = 0; j < _vertex.size(); ++j)
				{
					if (_matrix[i][j] == MAX_W)
					{
						printf("%-6s", "*");
					}
					else
					{
						printf("%-6d", _matrix[i][j]);
					}
				}
				cout << endl;
			}
			cout << endl;
		}

		//广度优先遍历
		void BFS(const V& v)
		{
			int srci = getIndex(v);
			//标志数组
			vector<bool> a(_vertex.size(), false);
			queue<int> q;

			q.push(srci);
			a[srci] = true;

			int levelSize = 1;
			while (!q.empty())
			{
				//按层出
				while (levelSize--)
				{
					int index = q.front();
					cout << _vertex[index] << " ";
					q.pop();
					//遍历相接的顶点，将未遍历过的顶点入队列
					for (size_t i = 0; i < _matrix[index].size(); ++i)
					{
						if (_matrix[index][i] != MAX_W && a[i] == false)
						{
							q.push(i);
							a[i] = true;
						}
					}
				}
				levelSize = q.size();
			}
			cout << endl;
		}

		void _DFS(const V& v, vector<bool>& a)
		{
			int index = getIndex(v);
			a[index] = true;
			cout << v << " ";
			for (size_t i = 0; i < _vertex.size(); ++i)
			{
				if (a[i] == false && _matrix[index][i] != MAX_W)
				{
					_DFS(_vertex[i], a);
				}
			}
		}

		//深度优先遍历
		void DFS(const V& v)
		{
			vector<bool> a(_vertex.size(), false);
			_DFS(v, a);
			cout << endl;
		}

		template<class W>
		struct Edge
		{
			typedef typename Edge<W> Self;
			Edge(int srci, int dsti, int weight)
				:_srci(srci)
				, _dsti(dsti)
				, _weight(weight)
			{
			}
			bool operator>(const Self& e) const
			{
				return _weight > e._weight;
			}

			int _srci;
			int _dsti;
			W _weight;
		};

		W kruskal(Self& minTree)
		{
			//最小生成树顶点关系和原图一致
			minTree._vertex = _vertex;
			minTree._indexMap = _indexMap;
			minTree._matrix.resize(_vertex.size(), vector<W>(_vertex.size(), MAX_W));

			//小堆
			priority_queue<Edge<W>, vector<Edge<W>>, greater<Edge<W>>> minpq;
			//往堆里添加边
			for (size_t i = 0; i < _vertex.size(); ++i)
			{
				for (size_t j = i + 1; j < _vertex.size(); ++j)
				{
					if (_matrix[i][j] != MAX_W)
					{
						minpq.push(Edge<W>(i, j, _matrix[i][j]));
					}
				}
			}

			W totalW = W();
			size_t size = 0;
			union_find_set<int> ufs(_vertex.size());
			//选边
			while (!minpq.empty())
			{
				//取边
				Edge<W> e = minpq.top();
				minpq.pop();

				int srci = e._srci;
				int dsti = e._dsti;
				int weight = e._weight;

				//不在一个集合，可以选
				//添加到最小生成树，并查集，加上权值，边数加1
				if (!ufs.inset(srci, dsti))
				{
					minTree._addEdge(srci, dsti, weight);
					totalW += weight;
					ufs.Union(srci, dsti);
					++size;
					if (size == _vertex.size() - 1)
						break;
				}
			}
			//边数够了
			if (size == _vertex.size() - 1)
			{
				return totalW;
			}
			else
			{
				return W();
			}
		}

		W Prim(Self& minTree, const V& v)
		{
			//最小生成树顶点关系和原图一致
			minTree._vertex = _vertex;
			minTree._indexMap = _indexMap;
			minTree._matrix.resize(_vertex.size(), vector<W>(_vertex.size(), MAX_W));

			//小堆
			priority_queue<Edge<W>, vector<Edge<W>>, greater<Edge<W>>> minpq;
			vector<bool> X(_vertex.size(), false);
			//选出当前顶点
			int index = getIndex(v);
			X[index] = true;
			//遍历这个顶点的所有边，添加到优先级队列中
			for (size_t i = 0; i < _vertex.size(); ++i)
			{
				//边存在，且在集合X中不存在（未添加过的边）
				if (_matrix[index][i] != MAX_W && X[i] == false)
				{
					minpq.push(Edge<W>(index, i, _matrix[index][i]));
				}
			}

			W totalW = W();
			size_t size = 0;

			while (size < _vertex.size() - 1 && !minpq.empty())
			{
				//选边
				Edge<W> e = minpq.top();
				minpq.pop();

				int srci = e._srci;
				int dsti = e._dsti;
				int weight = e._weight;

				//如果不在同一个集合中，可以选
				//添加边到最小生成树，修改X集合对应位置，边数量+1
				if (!(X[srci] && X[dsti]))
				{
					minTree._addEdge(srci, dsti, weight);
					X[dsti] = true;
					totalW += weight;
					++size;
					//每次只添加dsti的，因为srci的已经添加过了
					//遍历这个顶点的所有边，添加到优先级队列中
					for (size_t i = 0; i < _vertex.size(); ++i)
					{
						//边存在，且在集合X中不存在（未添加过的边）
						if (_matrix[dsti][i] != MAX_W && X[i] == false)
						{
							minpq.push(Edge<W>(dsti, i, _matrix[dsti][i]));
						}
					}
				}
			}
			if (size == _vertex.size() - 1)
			{
				return totalW;
			}
			else
			{
				return W();
			}
		}

		void PrintShortPath(const V& v, vector<W>& dist, vector<int>& pPath)
		{
			int index = getIndex(v);
			size_t size = dist.size();
			for (size_t i = 0; i < size; i++)
			{
				if (i != index)
				{
					vector<int> path;
					size_t cur = i;
					//不等于起点
					while (cur != index)
					{
						path.push_back(cur);
						cur = pPath[cur];
					}
					path.push_back(index);
					//逆置，打印
					reverse(path.begin(), path.end());
					for (auto ch : path)
					{
						cout << _vertex[ch] << "->";
					}
					cout << dist[i] << endl;
				}
			}
		}

		void Dijkstra(const V& v, vector<W>& dist, vector<int>& pPath)
		{
			dist.resize(_vertex.size(), MAX_W);
			pPath.resize(_vertex.size(), -1);
			int index = getIndex(v);
			dist[index] = W();
			pPath[index] = index;

			//用来标识顶点选择完最短路径
			vector<bool> a(_vertex.size(), false);
			int size = _vertex.size();
			while (size--)
			{
				size_t minIndex = 0;
				W min = MAX_W;
				//选出没有选择完最短路径的顶点中路径最短的
				for (size_t i = 0; i < _vertex.size(); i++)
				{
					if (a[i] == false && dist[i] < min)
					{
						min = dist[i];
						minIndex = i;
					}
				}
				a[minIndex] = true;
				//更新相邻路径 和 记录父顶点的下标
				//已经更新出最短路径的顶点不更新
				//存在边，且更新后比原来小，就要更新
				for (size_t i = 0; i < _vertex.size(); ++i)
				{
					if (a[i] == false && _matrix[minIndex][i] != MAX_W
						&& dist[minIndex] + _matrix[minIndex][i] < dist[i])
					{
						dist[i] = dist[minIndex] + _matrix[minIndex][i];
						pPath[i] = minIndex;
					}
				}
			}
		}

		//bool BellmanFord(const V& v, vector<W>& dist, vector<int>& pPath)
		//{
		//	size_t n = _vertex.size();
		//	dist.resize(n, MAX_W);
		//	pPath.resize(n, -1);
		//	int index = getIndex(v);
		//	dist[index] = W();
		//	pPath[index] = index;

		//	int src = index;

		//	for (size_t k = 0; k < n; ++k)
		//	{
		//		//每次都从起点出发
		//		index = src;
		//		size_t times = n;
		//		//进行n次选择
		//		while (times--)
		//		{
		//			for (size_t i = 0; i < n; ++i)
		//			{
		//				// src->i 和 src->index + index->i比较 
		//				if (dist[index]!=MAX_W && _matrix[index][i] != MAX_W &&
		//					dist[index] + _matrix[index][i] < dist[i])
		//				{
		//					dist[i] = dist[index] + _matrix[index][i];
		//					pPath[i] = index;
		//				}
		//			}
		//			//走到尾就回到头
		//			index = (index + 1) % n;
		//		}
		//	}
		//	

		//	//每次都从起点出发
		//	index = src;
		//	size_t times = n;
		//	//进行n次选择
		//	while (times--)
		//	{
		//		for (size_t i = 0; i < n; ++i)
		//		{
		//			// src->i 和 src->index + index->i比较 
		//			if (dist[index] != MAX_W && _matrix[index][i] != MAX_W &&
		//				dist[index] + _matrix[index][i] < dist[i])
		//			{
		//				return false;
		//			}
		//		}
		//		//走到尾就回到头
		//		index = (index + 1) % n;
		//	}
		//	return true;
		//}

		//bool BellmanFord(const V& v, vector<W>& dist, vector<int>& pPath)
		//{
		//	size_t n = _vertex.size();
		//	dist.resize(n, MAX_W);
		//	pPath.resize(n, -1);
		//	int index = getIndex(v);

		//	dist[index] = W();
		//	pPath[index] = index;

		//	for (size_t k = 0; k < n; ++k)
		//	{			
		//		bool update = false;
		//		for (size_t i = 0; i < n; ++i)
		//		{
		//			for (size_t j = 0; j < n; ++j)
		//			{
		//				// src->j 和 src->i + i->j比较 
		//				if (_matrix[i][j] != MAX_W &&
		//					dist[i] + _matrix[i][j] < dist[j])
		//				{
		//					dist[j] = dist[i] + _matrix[i][j];
		//					pPath[j] = index;
		//				}
		//			}
		//		}
		//		if (update == false)
		//			break;
		//	}

		//	for (size_t i = 0; i < n; ++i)
		//	{
		//		for (size_t j = 0; j < n; ++j)
		//		{
		//			// src->j 和 src->i + i->j比较 
		//			if (_matrix[i][j] != MAX_W &&
		//				dist[i] + _matrix[i][j] < dist[j])
		//			{
		//				return false;
		//			}
		//		}
		//	}
		//	return true;
		//}

		bool BellmanFord(const V& src, vector<W>& dist, vector<int>& pPath)
		{
			size_t n = _vertex.size();
			size_t srci = getIndex(src);

			dist.resize(n, MAX_W);
			pPath.resize(n, -1);

			// 先更新srci->srci为最小值
			dist[srci] = W();
			pPath[srci] = srci;

			for (size_t k = 0; k < n; ++k)
			{
				bool update = false;
				for (size_t i = 0; i < n; ++i)
				{
					//dist[i]必须是已经出最短路径的
					if (dist[i] == MAX_W)
					{
						continue;
					}
					for (size_t j = 0; j < n; ++j)
					{
						// srci->i + i->j < srci->j 则更新路径及权值
						if ( _matrix[i][j] != MAX_W
							&& dist[i] + _matrix[i][j] < dist[j])
						{
							dist[j] = dist[i] + _matrix[i][j];
							pPath[j] = i;
							//起点到起点变了，有负权回路
							if (pPath[srci] != srci)
								return false;
							update = true;
						}
					}
				}
				if (update == false)
					break;
			}
			return true;
		}


		void FloydWarshall(vector<vector<W>>& dist, vector<vector<int>>& pPath)
		{
			size_t n = _vertex.size();
			//dist[i][j]表示以i为起点，到j点的最短路径
			//pPath[i][j]表示以i为起点，j的父顶点的下标
			dist.resize(n, vector<W>(n, MAX_W));
			pPath.resize(n, vector<int>(n, -1));

			//1.初始化
			//将邻接矩阵中的点到点的权值映射到dist中
			//邻接矩阵:_matrix[i][j] ,顶点i到顶点j的权值
			for (size_t i = 0; i < n; ++i)
			{
				for (size_t j = 0; j < n; ++j)
				{
					if (_matrix[i][j] != MAX_W)
					{
						dist[i][j] = _matrix[i][j];
						pPath[i][j] = i;
					}
					//自己到自己，缺省值
					if (i == j)
					{
						dist[i][j] = W();
						pPath[i][j] = i;
					}
				}
			}

			//2.更新边
			for (size_t k = 0; k < n; ++k)
			{
				//遍历dist数组
				for (size_t i = 0; i < n; ++i)
				{
					if (dist[i][k] == MAX_W || i == k)
					{
						continue;
					}
					for (size_t j = 0; j < n; ++j)
					{
						if (dist[k][j] == MAX_W)
						{
							continue;
						}
						//i->j 和 i->k + k->j
						//dist[i][j] > dist[i][k] + dist[k][j]
						if (dist[i][j] > dist[i][k] + dist[k][j])
						{
							dist[i][j] = dist[i][k] + dist[k][j];
							// k和j不一定直接相连，
							// 以[i][j]:j的父顶点改为[k][j]:j的父顶点
							//pPath[i][j] = pPath[k][j];
							pPath[i][j] = pPath[k][j];
						}
					}
				}
			}
		}

		//拓扑排序
		//每次选择入度为0的点，删除点和对应的边
		vector<V> TopologicalSort()
		{
			size_t n = _vertex.size();
			vector<V> ret;
			if (Direction == false)
			{
				return ret;
			}
			//定义一个临时存边的矩阵
			vector<vector<W>> matrix = _matrix;
			vector<bool> selected(n, false);
			int cnt = n;
			while (cnt--)
			{
				bool select = false;
				//遍历顶点集选点
				for (size_t i = 0; i < n; ++i)
				{
					if (selected[i] == false)
					{
						//查看一列，有无入边
						size_t j = 0;
						for (; j < n; ++j)
						{
							//有入边
							if (matrix[j][i] != MAX_W)
							{
								break;
							}
						}
						//无入边，选择这个点，删除它的出边
						if (j == n)
						{
							selected[i] = true;
							ret.emplace_back(_vertex[i]);
							select = true;
							for (size_t k = 0; k < n; ++k)
							{
								matrix[i][k] = MAX_W;
							}
							break;
						}
					}
				}
				//没有选出点，图中有环
				if (select == false)
				{
					return ret;
				}
			}

			return ret;
		}

	private:
		vector<V> _vertex;  //顶点集合
		map<V, int> _indexMap;  //顶点映射下标
		vector<vector<W>> _matrix; //邻接矩阵
	};
}

namespace Adjacency_List
{
	template<class W>
	struct ListNode
	{
		ListNode(const int& i, const W& w)
			:_next(nullptr)
			, _vertexi(i)
			, _weight(w)
		{}
		ListNode<W>* _next;
		int _vertexi;
		W _weight;
	};

	template<class V, class W, W w = INT_MAX, bool Direction = false>
	class graph
	{
		typedef ListNode<W> Node;
	public:
		graph(const vector<V>& v)
		{
			_vertex.resize(v.size());
			for (size_t i = 0; i < v.size(); ++i)
			{
				_vertex[i] = v[i];
				_indexMap[v[i]] = i;
			}
			_adjacencyList.resize(_vertex.size(), nullptr);
		}

		void addEdge(const V& src, const V& dst, const W& w)
		{
			if (_indexMap.find(src) == _indexMap.end()
				|| _indexMap.find(dst) == _indexMap.end())
			{
				string s("边不存在");
				throw s;
			}
			int si = _indexMap[src];
			int di = _indexMap[dst];
			Node* newnode = new Node(di, w);
			//头插
			newnode->_next = _adjacencyList[si];
			_adjacencyList[si] = newnode;
			//无向图
			if (Direction == false)
			{
				Node* newnode = new Node(si, w);
				newnode->_next = _adjacencyList[di];
				_adjacencyList[di] = newnode;
			}
		}

	private:
		vector<V> _vertex;  //顶点集合
		map<V, int> _indexMap;  //顶点映射下标
		vector<Node*> _adjacencyList; //邻接表
	};
}