// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"
#include "compute_grades.hpp"
using namespace std;

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

// ADD YOUR TESTS HERE:

TEST(ProcessNumbersTests, MixedNumbers) {
    istringstream numbers{"5 2 9 4 1 8 3"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 3 5 9 \n" ||
                odds.str() == "1 3 5 9\n");

    EXPECT_EQ(evens.str(), "2\n4\n8\n");
}


TEST(ProcessNumbersTests, OnlyOdds) {
    istringstream numbers{"9 3 7 1 5"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 3 5 7 9 \n" ||
                odds.str() == "1 3 5 7 9\n");

    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyEvens) {
    istringstream numbers{"8 4 2 6"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "2\n4\n6\n8\n");
}

TEST(ProcessNumbersTests, EmptyInput) {
    istringstream numbers{""};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, DuplicateNumbers) {
    istringstream numbers{"4 3 1 2 3 4 1 2"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "1 1 3 3 \n" ||
                odds.str() == "1 1 3 3\n");

    EXPECT_EQ(evens.str(), "2\n2\n4\n4\n");
}

TEST(ProcessNumbersTests, NegativeNumbers) {
    istringstream numbers{"-3 -2 -5 -4 -1 -6"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "-5 -3 -1 \n" ||
                odds.str() == "-5 -3 -1\n");

    EXPECT_EQ(evens.str(), "-6\n-4\n-2\n");
}

TEST(ProcessNumbersTests, SingleEven) {
    istringstream numbers{"8"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "8\n");
}

TEST(ProcessNumbersTests, SingleOdd) {
    istringstream numbers{"7"};
    ostringstream odds;
    ostringstream evens;

    split_odd_even(numbers, odds, evens);

    EXPECT_TRUE(odds.str() == "7 \n" ||
                odds.str() == "7\n");

    EXPECT_EQ(evens.str(), "");
}


