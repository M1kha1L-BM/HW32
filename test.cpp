#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "class_that_uses_db.h"

using ::testing::Return;
using ::testing::_;
using ::testing::StrEq;

// Мок-объект
class MockDBConnection : public DBConnection {
public:
    MOCK_METHOD(bool, open, (), (override));
    MOCK_METHOD(bool, close, (), (override));
    MOCK_METHOD(std::string, execQuery, (const std::string& query), (override));
};

// Тест: открытие подключения
TEST(ClassThatUsesDBTest, OpenConnectionReturnsTrue) {
    MockDBConnection mock;
    EXPECT_CALL(mock, open()).WillOnce(Return(true));

    ClassThatUsesDB client(&mock);
    EXPECT_TRUE(client.openConnection());
}

// Тест: выполнение запроса
TEST(ClassThatUsesDBTest, UseConnectionReturnsExpectedResult) {
    MockDBConnection mock;
    EXPECT_CALL(mock, execQuery(StrEq("SELECT * FROM users")))
        .WillOnce(Return("mocked_result"));

    ClassThatUsesDB client(&mock);
    EXPECT_EQ(client.useConnection("SELECT * FROM users"), "mocked_result");
}

// Тест: закрытие подключения
TEST(ClassThatUsesDBTest, CloseConnectionReturnsTrue) {
    MockDBConnection mock;
    EXPECT_CALL(mock, close()).WillOnce(Return(true));

    ClassThatUsesDB client(&mock);
    EXPECT_TRUE(client.closeConnection());
}