#include "String.hpp"

#include <gtest/gtest.h>

#include <cstring>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

void ExpectInvariant(const String& s) {
    ASSERT_NE(s.c_str(), nullptr);
    EXPECT_EQ(std::strlen(s.c_str()), s.size());
    EXPECT_EQ(s.c_str()[s.size()], '\0');
}

}  // namespace

TEST(StringCtor, Default) {
    String s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_STREQ(s.c_str(), "");
    ExpectInvariant(s);
}

TEST(StringCtor, FromCString) {
    String s("hello");
    EXPECT_EQ(s.size(), 5u);
    EXPECT_STREQ(s.c_str(), "hello");
    ExpectInvariant(s);
}

TEST(StringCtor, FromEmptyCString) {
    String s("");
    EXPECT_EQ(s.size(), 0u);
    EXPECT_STREQ(s.c_str(), "");
    ExpectInvariant(s);
}

TEST(StringCtor, FromLongCString) {
    std::string src(10000, 'x');
    String s(src.c_str());
    EXPECT_EQ(s.size(), src.size());
    EXPECT_STREQ(s.c_str(), src.c_str());
}

TEST(StringAt, ValidIndices) {
    String s("abc");
    EXPECT_EQ(s.at(0), 'a');
    EXPECT_EQ(s.at(1), 'b');
    EXPECT_EQ(s.at(2), 'c');
}

TEST(StringAt, ThrowsAtSize) {
    String s("abc");
    EXPECT_THROW(s.at(3), std::out_of_range);
}

TEST(StringAt, ThrowsFarOutOfRange) {
    String s("abc");
    EXPECT_THROW(s.at(100), std::out_of_range);
    EXPECT_THROW(s.at(static_cast<std::size_t>(-1)), std::out_of_range);
}

TEST(StringAt, ThrowsOnEmpty) {
    String s;
    EXPECT_THROW(s.at(0), std::out_of_range);
}

TEST(StringAt, NonConstAllowsWrite) {
    String s("abc");
    s.at(1) = 'X';
    EXPECT_STREQ(s.c_str(), "aXc");
}

TEST(StringAt, ConstVersion) {
    const String s("abc");
    EXPECT_EQ(s.at(2), 'c');
    EXPECT_THROW(s.at(3), std::out_of_range);
    static_assert(std::is_same_v<decltype(s.at(0)), const char&>);
}

TEST(StringCopy, CtorCopiesContent) {
    String a("hello");
    String b(a);
    EXPECT_EQ(b.size(), 5u);
    EXPECT_STREQ(b.c_str(), "hello");
    ExpectInvariant(b);
}

TEST(StringCopy, CtorIsDeep) {
    String a("hello");
    String b(a);
    EXPECT_NE(a.c_str(), b.c_str());
    b.at(0) = 'J';
    EXPECT_STREQ(a.c_str(), "hello");
    EXPECT_STREQ(b.c_str(), "Jello");
}

TEST(StringCopy, CtorFromEmpty) {
    String a;
    String b(a);
    EXPECT_EQ(b.size(), 0u);
    EXPECT_STREQ(b.c_str(), "");
}

TEST(StringCopy, AssignmentCopiesContent) {
    String a("hello");
    String b("x");
    b = a;
    EXPECT_EQ(b.size(), 5u);
    EXPECT_STREQ(b.c_str(), "hello");
    ExpectInvariant(b);
}

TEST(StringCopy, AssignmentIsDeep) {
    String a("hello");
    String b;
    b = a;
    EXPECT_NE(a.c_str(), b.c_str());
    b.at(0) = 'J';
    EXPECT_STREQ(a.c_str(), "hello");
}

TEST(StringCopy, AssignmentToShorterAndLonger) {
    String shortStr("ab");
    String longStr("abcdefghij");

    String s("mid-size");
    s = shortStr;
    EXPECT_STREQ(s.c_str(), "ab");
    s = longStr;
    EXPECT_STREQ(s.c_str(), "abcdefghij");
    s = String();
    EXPECT_STREQ(s.c_str(), "");
}

TEST(StringCopy, SelfAssignment) {
    String s("hello");
    String& alias = s;
    s = alias;
    EXPECT_EQ(s.size(), 5u);
    EXPECT_STREQ(s.c_str(), "hello");
}

TEST(StringCopy, ChainedAssignment) {
    String a("abc"), b, c;
    c = b = a;
    EXPECT_STREQ(b.c_str(), "abc");
    EXPECT_STREQ(c.c_str(), "abc");
}

TEST(StringMove, CtorTakesContent) {
    String a("hello");
    String b(std::move(a));
    EXPECT_EQ(b.size(), 5u);
    EXPECT_STREQ(b.c_str(), "hello");
    ExpectInvariant(b);
}

TEST(StringMove, CtorTransfersBuffer) {
    String a("hello");
    const char* old_ptr = a.c_str();
    String b(std::move(a));
    EXPECT_EQ(b.c_str(), old_ptr);
}

TEST(StringMove, CtorLeavesSourceValidEmpty) {
    String a("hello");
    String b(std::move(a));
    EXPECT_EQ(a.size(), 0u);
    EXPECT_STREQ(a.c_str(), "");
    EXPECT_THROW(a.at(0), std::out_of_range);
}

TEST(StringMove, AssignmentTakesContent) {
    String a("hello");
    String b("old");
    b = std::move(a);
    EXPECT_EQ(b.size(), 5u);
    EXPECT_STREQ(b.c_str(), "hello");
    ExpectInvariant(b);
}

TEST(StringMove, AssignmentLeavesSourceValidEmpty) {
    String a("hello");
    String b;
    b = std::move(a);
    EXPECT_EQ(a.size(), 0u);
    EXPECT_STREQ(a.c_str(), "");
}

TEST(StringMove, SelfMoveAssignment) {
    String s("hello");
    String& alias = s;
    s = std::move(alias);
    ExpectInvariant(s);
}

TEST(StringMovedFrom, CanBeCopied) {
    String a("hello");
    String b(std::move(a));
    String c(a);
    EXPECT_EQ(c.size(), 0u);
    EXPECT_STREQ(c.c_str(), "");
}

TEST(StringMovedFrom, CanBeCopyAssignedFrom) {
    String a("hello");
    String b(std::move(a));
    String c("something");
    c = a;
    EXPECT_EQ(c.size(), 0u);
    EXPECT_STREQ(c.c_str(), "");
}

TEST(StringMovedFrom, CanBeAssignedTo) {
    String a("hello");
    String b(std::move(a));
    a = String("again");
    EXPECT_STREQ(a.c_str(), "again");
    a = b;
    EXPECT_STREQ(a.c_str(), "hello");
}

TEST(StringMovedFrom, CanBeMovedFromTwice) {
    String a("hello");
    String b(std::move(a));
    String c(std::move(a));
    EXPECT_EQ(c.size(), 0u);
    EXPECT_STREQ(c.c_str(), "");
}

TEST(StringMovedFrom, DestructorIsSafe) {
    String a("hello");
    { String b(std::move(a)); }
    SUCCEED();
}