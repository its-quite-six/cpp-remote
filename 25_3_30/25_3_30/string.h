#pragma once
#include <iostream>
#include <algorithm>
#include <assert.h>
using namespace std;

namespace quiteSix
{
    class string
    {
    public:
        typedef char* iterator;
        //类内声明，全局定义
        static const size_t npos;
    public:
        string(const char* str = "")
        {
            cout << "构造函数" << endl;
            size_t sz = strlen(str);
            //为'\0'多开一个空间
            _str = new char[sz + 1];
            //多拷贝一个位置，把'\0'拷贝上
            //空串""也有一个'\0'
            memcpy(_str, str, sz + 1);
            _size = _capacity = sz;
        }

        string(const string& s)
        {
            cout << "string(const string& s)" << endl;
            //为'\0'开一个空间
            _str = new char[s._capacity + 1];
            memcpy(_str, s._str, s._size + 1);
            _size = s._size;
            _capacity = s._capacity;
        }
        //string(const string& s)
        //{
        //    cout << "string(const string& s)" << endl;
        //    string tmp(s._str);
        //    swap(tmp);
        //}

        string(string&& s)
        {
            cout << "string(string&& s)" << endl;
            swap(s);
        }

        //string& operator=(const string& s)
        //{
        //    为了防止 s=s 这种操作
        //    if (this == &s)
        //    {
        //        return *this;
        //    }
        //    delete[] _str;
        //    为'\0'开一个空间
        //    _str = new char[s._capacity + 1];
        //    把'\0'也拷贝上
        //    memcpy(_str, s._str, s._size + 1);
        //    _size = s._size;
        //    _capacity = s._capacity;
        //    return *this;
        //}

        //string& operator=(const string& s)
        //{
        //    处理s1=s1
        //    if (this != &s)
        //    {
        //        string tmp(s._str);
        //        swap(tmp);
        //    }
        //    return *this;
        //}

        // s1 = s2,tmp出函数栈帧自动调用析构函数销毁
        string& operator=(string tmp)
        {
            swap(tmp);
            return *this;
        }

        ~string()
        {
            delete[] _str;
            _str = nullptr;
            _size = _capacity = 0;
        }

        // iterator
        iterator begin()
        {
            return _str;
        }
        const iterator begin() const
        {
            return _str;
        }
        iterator end()
        {
            return _str + _size;
        }
        const iterator end() const
        {
            return _str + _size;
        }

        // modify
        void push_back(char c);
        string& operator+=(char c);
        void append(const char* str);
        string& operator+=(const char* str);
        void clear();
        void swap(string& s);
        const char* c_str()const;

        // capacity
        size_t size()const;
        size_t capacity()const;
        bool empty()const;
        void resize(size_t n, char c = '\0');
        void reserve(size_t n);

        // access
        char& operator[](size_t index);
        const char& operator[](size_t index)const;

        //relational operators
        bool operator<(const string& s)const;
        bool operator<=(const string& s)const;
        bool operator>(const string& s)const;
        bool operator>=(const string& s)const;
        bool operator==(const string& s)const;
        bool operator!=(const string& s)const;


        // 返回c在string中第一次出现的位置
        size_t find(char c, size_t pos = 0) const;

        // 返回子串s在string中第一次出现的位置
        size_t find(const char* s, size_t pos = 0) const;

        // 在pos位置上插入字符c/字符串str，并返回该字符的位置
        string& insert(size_t pos, char c);

        string& insert(size_t pos, const char* str);

        // 删除pos位置上的元素，并返回该元素的下一个位置
        string& erase(size_t pos, size_t len);
        
        
        
    private:
        char* _str = nullptr;
        size_t _size = 0;
        size_t _capacity = 0;
    };

    //重载流插入和流提取
    ostream& operator<<(ostream& _cout, const quiteSix::string& s);
    istream& operator>>(istream& _cin, quiteSix::string& s);
};