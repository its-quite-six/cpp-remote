#include <iostream>
#include<vector>
#include<list>
using namespace std;
#include "Stack_Queue.h"
#include "priority_queue.h"

namespace quiteSix
{
	void test_stack()
	{
		stack<int> st;
		st.push(1);
		st.push(2);
		st.push(3);
		st.push(4);
		st.push(5);

		while(!st.empty())
		{
			cout << st.top() << " ";
			st.pop();
		}
		cout << endl;

		stack<int,vector<int>> st1;
		st1.push(1);
		st1.push(2);
		st1.push(3);
		st1.push(4);
		st1.push(5);

		while (!st1.empty())
		{
			cout << st1.top() << " ";
			st1.pop();
		}
		cout << endl;
	}
	void test_queue()
	{
		queue<int> q1;
		q1.push(1);
		q1.push(2);
		q1.push(3);
		q1.push(4);
		q1.push(5);
		while (!q1.empty())
		{
			cout << q1.front() << " ";
			q1.pop();
		}
		cout << endl;

		queue<int,list<int>> q2;
		q2.push(1);
		q2.push(2);
		q2.push(3);
		q2.push(4);
		q2.push(5);
		while (!q2.empty())
		{
			cout << q2.front() << " ";
			q2.pop();
		}
		cout << endl;
	}

	void test_priority_queue()
	{
		priority_queue<int,vector<int>,greater<int>> q1;
		q1.push(1);
		q1.push(2);
		q1.push(3);
		q1.push(4);
		q1.push(5);
		q1.push(6);

		while (!q1.empty())
		{
			cout << q1.top() << " ";
			q1.pop();
		}
		cout << endl;
	}

	//void func()
	//{
	//	int a = 10;
	//	int b = 15;
	//	less<int> ls;
	//	cout << ls(a, b) << endl;
	//}
}

int main()
{
	quiteSix::test_priority_queue();
	return 0;
}