#include<iostream>
using namespace std;
#include"HashTable.h"

//void test1()
//{
//	hash_table::HashTable<int, int> ht;
//	int a[] = { 19,30,5,36,13,20,21,12 };
//	for (auto e : a)
//	{
//		ht.insert({ e,e });
//	}
//	/*ht.insert({ 52,52 });*/
//
//	//for (auto e : a)
//	//{
//	//	ht.erase(e);
//	//}
//	ht.erase(19);
//	cout << ht.find(30);
//
//	int n = 10;
//}

//void test2()
//{
//	hash_table::HashTable<string, string> ht;
//	ht.insert({ "sort","排序" });
//	ht.insert({ "left","剩余" });
//
//
//}

//void test3()
//{
//	hash_bucket::HashBucket<int, int> hb;
//	int a[] = { 19,30,5,36,13,20,21,12,24,96 };
//	for (auto e : a)
//	{
//		hb.insert({ e,e });
//	}
//	const size_t N = 150;
//	for (size_t i = 100; i < 150; ++i)
//	{
//		hb.insert({ 1,1 });
//	}
//	//hb.insert({ 60,60 });
//	//hb.insert({ 114,114 });
//	int n = 10;
//}

//void test4()
//{
//	hash_bucket::HashBucket<int, int> hb;
//	int a[] = { 19,30,5,36,13,20,21,12,24,96 };
//	for (auto e : a)
//	{
//		hb.insert({ e,e });
//	}
//	hb.erase(30);
//	hb.erase(19);
//
//	/*cout << hb.insert({ 96,96 }) << endl;*/
//	/*hb.erase(96);*/
//
//	cout << hb.erase(41) << endl;
//
//	int n = 10;
//}


//  // 对key为int的键值对测试
//void TestHT1()
//{
//	hash_table::HashTable<int, int> ht;
//	int a[] = { 11,21,4,14,24,15,9 };
//	for (auto e : a)
//	{
//		ht.insert({ e,e });
//	}
//
//	ht.insert({ 19,19 });
//	ht.insert({ 19,190 });
//	ht.insert({ 19,1900 });
//	ht.insert({ 39,1900 });
//
//	cout << ht.find(24) << endl;
//	ht.erase(4);
//	cout << ht.find(24) << endl;
//	cout << ht.find(4) << endl;
//
//	int n = 10;
//
//}

void test_hash_bucket()
{
	hash_bucket::HashBucket<int, int> hb;
	int a[] = { 19,30,5,36,13,20,21,12,24,96 };
	for (auto e : a)
	{
		hb.insert({ e,e });
	}
	hb.insert({ 106,106 });


	hb.insert({ 41,41 });
	hb.insert({ 52,52 });

	//hb.erase(96);
	//hb.erase(19);
	//hb.erase(24);

	int n = 0;

}




int main()
{

	//TestHT1();
	test_hash_bucket();
	return 0;
}