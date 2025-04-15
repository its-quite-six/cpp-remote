#include<iostream>
#include<vector>
#include<map>
#include <random>
#include <chrono>
using namespace std;

struct SkiplistNode
{
    SkiplistNode(int val,int level)
        :_val(val)
        ,_nextv(level,nullptr)
    {}
    int _val;
    vector<SkiplistNode*> _nextv;
};

class Skiplist {
    typedef typename SkiplistNode Node;
public:
    Skiplist() {
        srand((unsigned)time(nullptr));
        _head = new Node(-1, 1);
    }

    bool search(int target) 
    {
        Node* cur = _head;
        int level = _head->_nextv.size() - 1;
        while (level >= 0)
        {
            //大于，往后跳
            if (cur->_nextv[level] && target > cur->_nextv[level]->_val)
            {
                cur = cur->_nextv[level];
            }
            //为空或小于，往下走
            else if (cur->_nextv[level] == nullptr || target < cur->_nextv[level]->_val)
            {
                --level;
            }
            //等于
            else
            {
                return true;
            }
        }
        return false;
    }


    int getLevel()
    {
        int level = 1;
        while (rand() <= RAND_MAX * _p && level < _maxLevel)
        {
            ++level;
        }
        return level;
    }

    //int getLevel()
    //{
    //    static std::default_random_engine
    //        generator(std::chrono::system_clock::now().time_since_epoch().count());
    //    static std::uniform_real_distribution<double> distribution(0.0,1.0);
    //    size_t level = 1;
    //    while (distribution(generator) <= _p && level < _maxLevel)
    //    {
    //        ++level;
    //    }
    //    return level;
    //}

    void add(int num) 
    {
        vector<Node*> prevV = getPrevV(num);
        int n = getLevel();
        Node* newnode = new Node(num, n);
        //如果超出头节点层数，修正头节点和prevV
        if ((unsigned)n > _head->_nextv.size())
        {
            _head->_nextv.resize(n, nullptr);
            prevV.resize(n, _head);
        }
        //若头结点层数变了，也会更新头结点的指针
        for (size_t i = 0; i < (unsigned)n; ++i)
        {
            newnode->_nextv[i] = prevV[i]->_nextv[i];
            prevV[i]->_nextv[i] = newnode;
        }
    }

    vector<Node*> getPrevV(int num)
    {
        Node* cur = _head;
        int level = _head->_nextv.size() - 1;
        vector<Node*> prevV(level + 1, _head);
        while (level >= 0)
        {
            //大于，往后跳
            if (cur->_nextv[level] && num > cur->_nextv[level]->_val)
            {
                cur = cur->_nextv[level];
            }
            //为空或小于等于，记录前一个节点指针，往下走
            else if (cur->_nextv[level] == nullptr || num <= cur->_nextv[level]->_val)
            {
                prevV[level] = cur;
                --level;
            }
        }
        return prevV;
    }

    bool erase(int num) 
    {
        vector<Node*> prevV = getPrevV(num);
        //prevV[0]是被删除元素的前一个
        Node* del = prevV[0]->_nextv[0];
        if (del ==nullptr || del->_val != num)
        {
            return false;
        }
        //prevV->_next  del del->_next
        for (size_t i = 0; i < del->_nextv.size(); ++i)
        {
            prevV[i]->_nextv[i] = del->_nextv[i];
        }
        delete del;
        //修正头结点的层数
        int level = _head->_nextv.size() - 1;
        //修正直到层数为1 或 不出现空了
        while (level > 0)
        {
            if (_head->_nextv[level] == nullptr)
                --level;
            else
                break;
        }
        _head->_nextv.resize(level + 1);
        return true;
    }

    void Print()
    {
        Node* cur = _head;
        while (cur)
        {
            printf("%3d\n", cur->_val);
            // 打印每个每个cur节点
            for (auto e : cur->_nextv)
            {
                printf("%3s", "↓");
            }
            printf("\n");
            cur = cur->_nextv[0];
        }
    }

private:
    Node* _head;
    int _maxLevel = 32;
    double _p = 0.25;
};




int main()
{
    Skiplist sl;
    vector<int> v({ 9,2,5,7,3 });
    for (auto e : v)
    {
        sl.add(e);
    }
    sl.Print();

    int n = 10;
	return 0;
}