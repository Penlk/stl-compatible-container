#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <list>
#include <algorithm>
#include "unrolled_list.h" // замените на путь к вашему заголовочному файлу

TEST(UnrolledLinkedList, PushBackAndIteration) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1000; ++i) {
        std_list.push_back(i);
        unrolled.push_back(i);
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));
}

TEST(UnrolledLinkedList, PushFrontAndIteration) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1000; ++i) {
        std_list.push_front(i);
        unrolled.push_front(i);
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));
}

TEST(UnrolledLinkedList, PopFrontAndBack) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1000; ++i) {
        std_list.push_back(i);
        unrolled.push_back(i);
    }

    for (int i = 0; i < 500; ++i) {
        if (i % 2 == 0) {
            std_list.pop_back();
            unrolled.pop_back();
        } else {
            std_list.pop_front();
            unrolled.pop_front();
        }
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));

    for (int i = 0; i < 500; ++i) {
        std_list.pop_back();
        unrolled.pop_back();
    }

    ASSERT_TRUE(unrolled.empty());
}

TEST(UnrolledLinkedList, InsertInMiddle) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 500; ++i) {
        std_list.push_back(i);
        unrolled.push_back(i);
    }

    auto std_it = std_list.begin();
    auto unr_it = unrolled.begin();
    std::advance(std_it, 250);
    std::advance(unr_it, 250);

    for (int i = 0; i < 100; ++i) {
        std_it = std_list.insert(std_it, 1000 + i);
        unr_it = unrolled.insert(unr_it, 1000 + i);
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));
}

TEST(UnrolledLinkedList, InsertAndPushMixed) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1000; ++i) {
        if (i % 3 == 0) {
            std_list.push_front(i);
            unrolled.push_front(i);
        } else if (i % 3 == 1) {
            std_list.push_back(i);
            unrolled.push_back(i);
        } else {
            auto std_it = std_list.begin();
            auto unr_it = unrolled.begin();
            std::advance(std_it, std_list.size() / 2);
            std::advance(unr_it, std_list.size() / 2);
            std_list.insert(std_it, i);
            unrolled.insert(unr_it, i);
        }
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));
}

TEST(UnrolledLinkedList, EraseElements) {
    std::list<int> std_list;
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1000; ++i) {
        std_list.push_back(i);
        unrolled.push_back(i);
    }

    for (int i = 0; i < 500; ++i) {
        if (i % 2 == 0) {
            auto std_it = std_list.begin();
            auto unr_it = unrolled.begin();
            std::advance(std_it, 0);
            std::advance(unr_it, 0);
            std_list.erase(std_it);
            unrolled.erase(unr_it);
        } else {
            auto std_it = std_list.begin();
            auto unr_it = unrolled.begin();
            std::advance(std_it, std_list.size() - 1);
            std::advance(unr_it, unrolled.size() - 1);
            std_list.erase(std_it);
            unrolled.erase(unr_it);
        }
    }

    ASSERT_THAT(unrolled, ::testing::ElementsAreArray(std_list));
}

TEST(UnrolledLinkedList, ClearAndEmpty) {
    unrolled_list<int> unrolled;

    for (int i = 0; i < 1; ++i) {
        unrolled.push_back(i);
    }

    unrolled.clear();
    ASSERT_TRUE(unrolled.empty());
    ASSERT_EQ(unrolled.size(), 0);
}
