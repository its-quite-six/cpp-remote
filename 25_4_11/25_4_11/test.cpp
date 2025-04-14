#include<iostream>
#include<unordered_map>
#include<list>
using namespace std;


class LRUCache {
    typedef typename list<pair<int, int>>::iterator ltIterator;
public:
    LRUCache(int capacity)
        :_capacity(capacity)
    {
    }

    int get(int key) {
        //*it的类型ltIterator
        auto uit = _um.find(key);
        if (uit == _um.end())
        {
            return -1;
        }
        else
        {
            return uit->second->second;
        }
    }

    void put(int key, int value) {
        auto uit = _um.find(key);
        //key不存在，插入，若容量满了删一个LRU，再插入
        if (uit == _um.end())
        {
            //满了
            if (_um.size() == _capacity)
            {
                ltIterator lit = _lt.end();
                --lit;
                _um.erase(lit->first);
                _lt.pop_back();
            }
            _lt.push_front({ key,value });
            _um.insert({ key,_lt.begin() });
        }
        //key存在，找到对应的list节点，修改value
        else
        {
            uit->second->second = value;
        }
    }
private:
    unordered_map<int, ltIterator> _um;
    list<pair<int, int>> _lt;
    int _capacity;
};

int main()
{
    LRUCache lruc(2);
    //["LRUCache", "put", "put", "get", "put", "get", "put", "get", "get", "get"]
    //    [[2], [1, 1], [2, 2], [1], [3, 3], [2], [4, 4], [1], [3], [4]]
    lruc.put(1, 1);
    lruc.put(2, 2);
    cout << lruc.get(1) << endl;
    lruc.put(3, 3);
    cout << lruc.get(2) << endl;
    lruc.put(4, 4);
    cout << lruc.get(1) << endl;
    cout << lruc.get(3) << endl;
    cout << lruc.get(4) << endl;

    return 0;
}