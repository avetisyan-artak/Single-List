#include <gtest/gtest.h>
#include "headers/SingleList.hpp"

TEST(SingleListTest, EmptyAtStart)
{
    SingleList<int> sl;
    EXPECT_TRUE(sl.empty());
}

TEST(SingleListTest, PushFrontOneElement)
{
    SingleList<int> sl;
    sl.push_front(10);
    EXPECT_FALSE(sl.empty());
    EXPECT_EQ(sl.front(), 10);
}

TEST(SingleListTest, PushFrontMultiple)
{
    SingleList<int> sl;
    sl.push_front(30);
    sl.push_front(20);
    sl.push_front(10);

    EXPECT_EQ(sl.front(), 10);

    SingleList<int>::iterator it = sl.begin();
    EXPECT_EQ(*it, 10); ++it;
    EXPECT_EQ(*it, 20); ++it;
    EXPECT_EQ(*it, 30);
}

TEST(SingleListTest, PopFront)
{
    SingleList<int> sl;
    sl.push_front(30);
    sl.push_front(20);
    sl.push_front(10);

    sl.pop_front(); /// remove 10
    EXPECT_EQ(sl.front(), 20);

    sl.pop_front(); /// remove 20
    EXPECT_EQ(sl.front(), 30);

    sl.pop_front(); /// remove 30
    EXPECT_TRUE(sl.empty());
}

TEST(SingleListTest, InsertAtBegin)
{
    SingleList<int> sl;
    sl.push_front(20);
    sl.push_front(10);

    SingleList<int>::iterator pos = sl.begin();
    sl.insert(pos, 5);

    EXPECT_EQ(sl.front(), 5);
}

TEST(SingleListTest, InsertAfter)
{
    SingleList<int> sl;
    sl.push_front(30);
    sl.push_front(20);
    sl.push_front(10);

    SingleList<int>::iterator it = sl.begin(); /// 10
    sl.insert_after(it, 15); /// 10 → 15 → 20 → 30

    it = sl.begin();
    EXPECT_EQ(*it, 10); ++it;
    EXPECT_EQ(*it, 15); ++it;
    EXPECT_EQ(*it, 20); ++it;
    EXPECT_EQ(*it, 30);
}

TEST(SingleListTest, EraseAtBegin)
{
    SingleList<int> sl;
    sl.push_front(30);
    sl.push_front(20);
    sl.push_front(10);

    SingleList<int>::iterator pos = sl.begin(); // 10
    sl.erase(pos);

    EXPECT_EQ(sl.front(), 20);
}

TEST(SingleListTest, EraseAfter)
{
    SingleList<int> sl;
    sl.push_front(30);
    sl.push_front(20);
    sl.push_front(10); /// 10 -> 20 -> 30

    SingleList<int>::iterator it = sl.begin(); /// 10
    sl.erase_after(it); /// remove 20

    it = sl.begin();
    EXPECT_EQ(*it, 10); ++it;
    EXPECT_EQ(*it, 30);
}

TEST(SingleListTest, Clear)
{
    SingleList<int> sl;
    sl.push_front(3);
    sl.push_front(2);
    sl.push_front(1);

    sl.clear();
    EXPECT_TRUE(sl.empty());
}

TEST(SingleListTest, ResizeGrow)
{
    SingleList<int> sl;
    sl.push_front(2);
    sl.push_front(1); /// list -> 1 2

    sl.resize(4, 9); /// should become 1 2 9 9

    SingleList<int>::iterator it = sl.begin();
    EXPECT_EQ(*it, 1); ++it;
    EXPECT_EQ(*it, 2); ++it;
    EXPECT_EQ(*it, 9); ++it;
    EXPECT_EQ(*it, 9);
}

TEST(SingleListTest, ResizeShrink)
{
    SingleList<int> sl;
    sl.push_front(3);
    sl.push_front(2);
    sl.push_front(1); /// 1 2 3

    sl.resize(1);

    SingleList<int>::iterator it = sl.begin();
    EXPECT_EQ(*it, 1);
}

TEST(SingleListTest, IteratorTraversal)
{
    SingleList<int> sl;
    sl.push_front(3);
    sl.push_front(2);
    sl.push_front(1);

    int sum = 0;
    SingleList<int>::iterator it = sl.begin();

    sum += *it; ++it;
    sum += *it; ++it;
    sum += *it;

    EXPECT_EQ(sum, 6);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

