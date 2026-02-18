#include "stack_with_queue/Queue.h"
#include <gtest.h>

namespace {

    TEST(QueueTests, DefaultConstructor_CreatesEmptyQueue) {
        Queue<int> q;
        EXPECT_TRUE(q.empty());
        EXPECT_EQ(q.size(), 0);
    }

    TEST(QueueTests, PushAndFront_WorksCorrectly) {
        Queue<int> q;
        q.push(10);
        EXPECT_EQ(q.front(), 10);
        EXPECT_EQ(q.size(), 1);
        EXPECT_FALSE(q.empty());
    }

    TEST(QueueTests, PushAndBack_WorksCorrectly) {
        Queue<int> q;
        q.push(10);
        q.push(20);
        EXPECT_EQ(q.back(), 20);
        EXPECT_EQ(q.size(), 2);
    }

    TEST(QueueTests, Pop_RemovesFrontElement) {
        Queue<int> q;
        q.push(10);
        q.push(20);
        q.pop();
        EXPECT_EQ(q.front(), 20);
        EXPECT_EQ(q.size(), 1);
    }

    TEST(QueueTests, Pop_OnEmptyQueue_ThrowsException) {
        Queue<int> q;
        EXPECT_THROW(q.pop(), std::out_of_range);
    }

    TEST(QueueTests, Front_OnEmptyQueue_ThrowsException) {
        Queue<int> q;
        EXPECT_THROW(q.front(), std::out_of_range);
    }

    TEST(QueueTests, Back_OnEmptyQueue_ThrowsException) {
        Queue<int> q;
        EXPECT_THROW(q.back(), std::out_of_range);
    }

    TEST(QueueTests, Clear_MakesQueueEmpty) {
        Queue<int> q;
        q.push(1);
        q.push(2);
        q.push(3);

        EXPECT_EQ(q.size(), 3);
        q.clear();

        EXPECT_TRUE(q.empty());
        EXPECT_EQ(q.size(), 0);
        EXPECT_THROW(q.front(), std::out_of_range);
    }

    TEST(QueueTests, Size_IsCorrectAfterMultipleOperations) {
        Queue<int> q;
        EXPECT_EQ(q.size(), 0);

        q.push(1);
        EXPECT_EQ(q.size(), 1);

        q.push(2);
        EXPECT_EQ(q.size(), 2);

        q.pop();
        EXPECT_EQ(q.size(), 1);

        q.pop();
        EXPECT_EQ(q.size(), 0);
    }

    TEST(QueueTests, WorksWithStrings) {
        Queue<std::string> q;
        q.push("first");
        q.push("second");

        EXPECT_EQ(q.front(), "first");
        EXPECT_EQ(q.back(), "second");
        EXPECT_EQ(q.size(), 2);

        q.pop();
        EXPECT_EQ(q.front(), "second");
    }

    TEST(QueueTests, ManyElementsWorkCorrectly) {
        Queue<int> q;
        const int N = 100;

        for (int i = 0; i < N; ++i) {
            q.push(i);
        }

        EXPECT_EQ(q.size(), N);

        for (int i = 0; i < N; ++i) {
            EXPECT_EQ(q.front(), i);
            q.pop();
        }

        EXPECT_TRUE(q.empty());
    }

    TEST(QueueTests, CircularBufferWorksCorrectly) {
        Queue<int> q(3);  

        q.push(1);
        q.push(2);
        q.push(3);

        q.pop();  
        q.pop(); 

        q.push(4);
        q.push(5);

        EXPECT_EQ(q.front(), 3);
        q.pop();
        EXPECT_EQ(q.front(), 4);
        q.pop();
        EXPECT_EQ(q.front(), 5);
        q.pop();
        EXPECT_TRUE(q.empty());
    }

    TEST(QueueTests, ReallocationPreservesOrder) {
        Queue<int> q(2);  

        q.push(1);
        q.push(2);  
        q.push(3);  

        EXPECT_EQ(q.front(), 1);
        q.pop();
        EXPECT_EQ(q.front(), 2);
        q.pop();
        EXPECT_EQ(q.front(), 3);
        q.pop();
        EXPECT_TRUE(q.empty());
    }

} 