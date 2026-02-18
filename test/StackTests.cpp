#include "stack_with_queue/Stack.h"
#include <gtest.h>

namespace {

    TEST(Stack, can_push_and_top) {
        ds::Stack<int> s;
        s.push(42);
        ASSERT_EQ(s.top(), 42);
    }

    TEST(Stack, can_pop) {
        ds::Stack<int> s;
        s.push(13);
        ASSERT_EQ(s.top(), 13);
        s.pop();
        ASSERT_TRUE(s.empty());
    }

    TEST(Stack, throws_pop_on_empty) {
        ds::Stack<int> s;
        ASSERT_ANY_THROW(s.pop());
    }

    TEST(Stack, throws_top_on_empty) {
        ds::Stack<int> s;
        ASSERT_ANY_THROW(s.top());
    }

    TEST(Stack, size_correct) {
        ds::Stack<int> s;
        s.push(1);
        s.push(2);
        ASSERT_EQ(s.size(), 2);
    }

    TEST(Stack, empty_correct) {
        ds::Stack<int> s;
        ASSERT_TRUE(s.empty());
        s.push(1);
        ASSERT_FALSE(s.empty());
        s.pop();
        ASSERT_TRUE(s.empty());
    }

    TEST(Stack, lifo_order) {
        ds::Stack<int> s;
        s.push(1);
        s.push(2);
        s.push(3);

        ASSERT_EQ(s.top(), 3);
        s.pop();
        ASSERT_EQ(s.top(), 2);
        s.pop();
        ASSERT_EQ(s.top(), 1);
        s.pop();
        ASSERT_TRUE(s.empty());
    }

    TEST(Stack, copy_constructor_works) {
        ds::Stack<int> s1;
        s1.push(1);
        s1.push(2);
        s1.push(3);

        ds::Stack<int> s2(s1); 

        ASSERT_EQ(s1.size(), 3);
        ASSERT_EQ(s2.size(), 3);
        ASSERT_EQ(s2.top(), 3);

       
        s1.pop();
        ASSERT_EQ(s1.size(), 2);
        ASSERT_EQ(s2.size(), 3);
    }

    TEST(Stack, move_constructor_works) {
        ds::Stack<int> s1;
        s1.push(1);
        s1.push(2);

        ds::Stack<int> s2(std::move(s1)); 

        ASSERT_EQ(s2.size(), 2);
        ASSERT_EQ(s2.top(), 2);
        ASSERT_TRUE(s1.empty());
    }

    TEST(Stack, works_with_strings) {
        ds::Stack<std::string> s;
        s.push("hello");
        s.push("world");

        ASSERT_EQ(s.top(), "world");
        s.pop();
        ASSERT_EQ(s.top(), "hello");
        ASSERT_EQ(s.size(), 1);
    }

    TEST(Stack, many_elements_work) {
        ds::Stack<int> s;
        const int N = 1000;

        for (int i = 0; i < N; ++i) {
            s.push(i);
        }

        ASSERT_EQ(s.size(), N);

        for (int i = N - 1; i >= 0; --i) {
            ASSERT_EQ(s.top(), i);
            s.pop();
        }

        ASSERT_TRUE(s.empty());
    }

    TEST(Stack, assignment_operator_works) {
        ds::Stack<int> s1;
        s1.push(1);
        s1.push(2);
        s1.push(3);

        ds::Stack<int> s2;
        s2.push(10);

        s2 = s1; 

        ASSERT_EQ(s1.size(), 3);
        ASSERT_EQ(s2.size(), 3);
        ASSERT_EQ(s2.top(), 3);

        s1.pop();
        ASSERT_EQ(s1.size(), 2);
        ASSERT_EQ(s2.size(), 3);
    }

    TEST(Stack, move_assignment_works) {
        ds::Stack<int> s1;
        s1.push(1);
        s1.push(2);

        ds::Stack<int> s2;
        s2.push(10);

        s2 = std::move(s1);  

        ASSERT_EQ(s2.size(), 2);
        ASSERT_EQ(s2.top(), 2);
        ASSERT_TRUE(s1.empty());
    }

} 
