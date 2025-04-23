#include<iostream>
using namespace std;
#include"Graph.h"

//namespace Adjacency_List
//{
//	void test_constructor()
//	{
//		vector<string> v = { "A","B","C","D","E","F","G","H","I" };
//		graph<string, int> g(v);
//
//		g.addEdge("A", "B", 100);
//		g.addEdge("A", "C", 100);
//		g.addEdge("A", "D", 100);
//
//		g.addEdge("B", "C", 200);
//		g.addEdge("B", "E", 200);
//		g.addEdge("C", "F", 200);
//		g.addEdge("D", "F", 200);
//
//		g.addEdge("E", "G", 300);
//		g.addEdge("F", "H", 300);
//
//		g.addEdge("H", "I", 400);
//
//		int n = 10;
//	}
//}

namespace matrix
{
	void test_constructor()
	{
		vector<string> v = { "tomato","patato","melon","quite","six" };
		graph<string, int> g(v);

		g.addEdge("tomato", "patato", 666);
		g.addEdge("to", "po", 666);
		int n = 10;
	}
	void test_BFS()
	{
		vector<string> v = { "A","B","C","D","E","F","G","H","I" };
		graph<string, int> g(v);

		g.addEdge("A", "B", 100);
		g.addEdge("A", "C", 100);
		g.addEdge("A", "D", 100);

		g.addEdge("B", "C", 200);
		g.addEdge("B", "E", 200);
		g.addEdge("C", "F", 200);
		g.addEdge("D", "F", 200);

		g.addEdge("E", "G", 300);
		g.addEdge("F", "H", 300);

		g.addEdge("H", "I", 400);

		g.print();

		g.BFS("A");
		g.DFS("A");

		int n = 10;
	}

	void TestGraphMinTree()
	{
		string s = "abcdefghi";
		vector<char> v(s.begin(), s.end());
		graph<char, int> g(v);
		g.addEdge('a', 'b', 4);
		g.addEdge('a', 'h', 8);
		//g.AddEdge('a', 'h', 9);
		g.addEdge('b', 'c', 8);
		g.addEdge('b', 'h', 11);
		g.addEdge('c', 'i', 2);
		g.addEdge('c', 'f', 4);
		g.addEdge('c', 'd', 7);
		g.addEdge('d', 'f', 14);
		g.addEdge('d', 'e', 9);
		g.addEdge('e', 'f', 10);
		g.addEdge('f', 'g', 2);
		g.addEdge('g', 'h', 1);
		g.addEdge('g', 'i', 6);
		g.addEdge('h', 'i', 7);
		//graph<char, int> kminTree;
		//cout << "Kruskal:" << g.kruskal(kminTree) << endl;
		//kminTree.print();
		graph<char, int> pminTree;
		cout << "Prim:" << g.Prim(pminTree, 'a') << endl;
		pminTree.print();
	}
	void TestGraphDijkstra()
	{
		string s("syztx");
		vector<char> v(s.begin(), s.end());
		graph<char, int, INT_MAX, true> g(v);
		g.addEdge('s', 't', 10);
		g.addEdge('s', 'y', 5);
		g.addEdge('y', 't', 3);
		g.addEdge('y', 'x', 9);
		g.addEdge('y', 'z', 2);
		g.addEdge('z', 's', 7);
		g.addEdge('z', 'x', 6);
		g.addEdge('t', 'y', 2);
		g.addEdge('t', 'x', 1);
		g.addEdge('x', 'z', 4);
		vector<int> dist;
		vector<int> parentPath;
		g.Dijkstra('s', dist, parentPath);

		for (auto ch : dist)
		{
			cout << ch << " ";
		}
		cout << endl;

		for (auto ch : parentPath)
		{
			cout << ch << " ";
		}
		cout << endl;

		g.PrintShortPath('s', dist, parentPath);
	}

	void TestGraphBellmanFord()
	{
		string s("syztx");
		vector<char> v(s.begin(), s.end());
		graph<char, int, INT_MAX, true> g(v);
		g.addEdge('s', 't', 6);
		g.addEdge('s', 'y', 7);
		g.addEdge('y', 'z', 9);
		g.addEdge('y', 'x', -3);
		g.addEdge('z', 's', 2);
		g.addEdge('z', 'x', 7);
		g.addEdge('t', 'x', 5);
		g.addEdge('t', 'y', 8);
		g.addEdge('t', 'z', -4);
		g.addEdge('x', 't', -2);
		vector<int> dist;
		vector<int> pPath;
		if (g.BellmanFord('y', dist, pPath))
		{
			g.PrintShortPath('y', dist, pPath);
		}
		else
		{
			cout << "存在负权回路" << endl;
		}

		///*微调图结构，带有负权回路的测试*/
		//string s("syztx");
		//vector<char> v(s.begin(), s.end());
		//graph<char, int, INT_MAX, true> g(v);
		//g.addEdge('s', 't', 6);
		//g.addEdge('s', 'y', 7);
		//g.addEdge('y', 'x', -3);
		//g.addEdge('y', 'z', 9);
		//g.addEdge('y', 'x', -3);
		//g.addEdge('y', 's', 1); // 新增
		//g.addEdge('z', 's', 2);
		//g.addEdge('z', 'x', 7);
		//g.addEdge('t', 'x', 5);
		//g.addEdge('t', 'y', -8); // 更改
		//g.addEdge('t', 'z', -4);
		//g.addEdge('x', 't', -2);
		//vector<int> dist;
		//vector<int> parentPath;
		//if (g.BellmanFord('y', dist, parentPath))
		//{
		//	g.PrintShortPath('y', dist, parentPath);
		//}
		//else
		//{
		//	cout << "存在负权回路" << endl;
		//}
	}


	void TestFloydWarShall()
	{
		string s("12345");
		vector<char> v(s.begin(), s.end());
		graph<char, int, INT_MAX, true> g(v);
		g.addEdge('1', '2', 3);
		g.addEdge('1', '3', 8);
		g.addEdge('1', '5', -4);
		g.addEdge('2', '4', 1);
		g.addEdge('2', '5', 7);
		g.addEdge('3', '2', 4);
		g.addEdge('4', '1', 2);
		g.addEdge('4', '3', -5);
		g.addEdge('5', '4', 6);
		vector<vector<int>> vvDist;
		vector<vector<int>> vvParentPath;
		g.FloydWarshall(vvDist, vvParentPath);

		for (auto& e1 : vvDist)
		{
			for (auto& e2 : e1)
			{
				cout << e2 << " ";
			}
			cout << endl;
		}
		cout << endl;


		for (auto& e1 : vvParentPath)
		{
			for (auto& e2 : e1)
			{
				cout << e2 << " ";
			}
			cout << endl;
		}
		cout << endl;
	}

	void TestTopologicalSort()
	{
		//string s("ABCDE");
		//vector<char> v(s.begin(), s.end());
		//graph<char, int, INT_MAX, true> g(v);
		//g.addEdge('A', 'B', 1);
		//g.addEdge('A', 'C', 1);
		//g.addEdge('A', 'D', 1);

		//g.addEdge('B', 'C', 2);
		//g.addEdge('D', 'E', 2);

		//g.addEdge('C', 'E', 3);

		//vector<char> sort = g.TopologicalSort();
		//if (sort.size() < s.size())
		//{
		//	cout << "存在环" << endl;
		//}
		//else
		//{
		//	for (auto ch : sort)
		//	{
		//		cout << ch << " ";
		//	}
		//	cout << endl;
		//}


		string s("01");
		vector<char> v(s.begin(), s.end());
		graph<char, int, INT_MAX, true> g(v);
		g.addEdge('1', '0', 100);
		g.addEdge('0', '1', 100);



		vector<char> sort = g.TopologicalSort();
		if (sort.size() < s.size())
		{
			cout << "存在环" << endl;
		}
		else
		{
			for (auto ch : sort)
			{
				cout << ch << " ";
			}
			cout << endl;
		}
	}
}


int main()
{
	try
	{
		//matrix::TestFloydWarShall();
		matrix::TestTopologicalSort();
	}
	catch(const string& s)
	{
		cout << s << endl;
	}
	return 0;
}