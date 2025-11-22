#include <gtest/gtest.h>

#include <string>
#include <memory_resource>
#include "../include/fixedmemory.h"
#include "../include/customlist.h"

struct Person {
    int age;
    std::string name;
};

TEST(FixedMemoryTests, BasicAllocation) {
    FixedMemoryResource pool;

    void* p1 = pool.allocate(32);
    ASSERT_NE(p1, nullptr);

    pool.deallocate(p1, 32);
}

TEST(FixedMemoryTests, ReuseMemory) {
    FixedMemoryResource pool;

    void* p1 = pool.allocate(64);
    pool.deallocate(p1, 64);

    void* p2 = pool.allocate(32);

    ASSERT_EQ(p1, p2) << "память должна быть переиспользована";
}

TEST(FixedMemoryTests, PartialReuse) {
    FixedMemoryResource pool;

    void* p1 = pool.allocate(64);
    void* p2 = pool.allocate(64);

    pool.deallocate(p2, 64);

    void* p3 = pool.allocate(32);

    ASSERT_EQ(p2, p3);
    ASSERT_NE(p1, p3);
}

TEST(CustomListTests, IntPushBackAndIterate) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    list.push_back(5);
    list.push_back(10);
    list.push_back(15);

    int expected = 5;
    for (auto val : list) {
        ASSERT_EQ(val, expected);
        expected += 5;
    }
}

TEST(CustomListTests, Clear) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.clear();

    auto it = list.begin();
    ASSERT_EQ(it, list.end());
}

TEST(CustomListTests, StructType) {
    FixedMemoryResource pool;
    CustomList<Person> people(&pool);

    people.push_back(Person{20, "Alice"});
    people.push_back(Person{30, "Bob"});

    auto it = people.begin();

    ASSERT_EQ(it->age, 20);
    ASSERT_EQ(it->name, "Alice");
    ++it;
    ASSERT_EQ(it->age, 30);
    ASSERT_EQ(it->name, "Bob");
}

TEST(CustomListTests, IteratorIncrement) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();
    ASSERT_EQ(*it, 10);

    ++it;
    ASSERT_EQ(*it, 20);

    ++it;
    ASSERT_EQ(it, list.end());
}

TEST(CustomListTests, SingleElement) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    list.push_back(42);

    auto it = list.begin();
    ASSERT_EQ(*it, 42);
    ++it;
    ASSERT_EQ(it, list.end());
}

TEST(CustomListTests, EmptyList) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    ASSERT_EQ(list.begin(), list.end());
}

TEST(CustomListTests, ManyElements) {
    FixedMemoryResource pool;
    CustomList<int> list(&pool);

    for (int i = 0; i < 1000; i++)
        list.push_back(i);

    int counter = 0;
    for (auto v : list) {
        ASSERT_EQ(v, counter);
        counter++;
    }
}