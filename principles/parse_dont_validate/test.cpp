#include <gtest/gtest.h>
#include "parse_dont_validate.hpp"
#include <stdexcept>

TEST(ParseDontValidateTest, BadVersionValidatesEverywhere) {
    EXPECT_NO_THROW(bad::sendEmail("alice@example.com"));
    EXPECT_THROW(bad::sendEmail(""), std::invalid_argument);
    EXPECT_THROW(bad::sendEmail("no-at-sign"), std::invalid_argument);
}

TEST(ParseDontValidateTest, GoodEmailParsesValid) {
    auto email = good::Email::parse("alice@example.com");
    EXPECT_EQ(email.value(), "alice@example.com");
    EXPECT_NO_THROW(good::sendEmail(email));
}

TEST(ParseDontValidateTest, GoodEmailRejectsInvalid) {
    EXPECT_THROW(good::Email::parse(""), std::invalid_argument);
    EXPECT_THROW(good::Email::parse("no-at-sign"), std::invalid_argument);
}

TEST(ParseDontValidateTest, NonEmptyStringParsesValid) {
    auto s = good::NonEmptyString::parse("Alice");
    EXPECT_EQ(s.value(), "Alice");
    EXPECT_EQ(s.size(), 5u);
}

TEST(ParseDontValidateTest, NonEmptyStringRejectsEmpty) {
    EXPECT_THROW(good::NonEmptyString::parse(""), std::invalid_argument);
}

TEST(ParseDontValidateTest, EmailAndNonEmptyStringAreDistinct) {
    // static_assert, что Email и NonEmptyString — разные типы.
    // Это важно: нельзя случайно передать Email туда, где ждут
    // NonEmptyString, и наоборот.
    static_assert(!std::is_same_v<good::Email, good::NonEmptyString>);
    SUCCEED();
}