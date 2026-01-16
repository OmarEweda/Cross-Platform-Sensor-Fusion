#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "fusion/data_fusion.h"
#include "sensor_base.h"

// 1. Create a Mock class to control sensor values
class MockSensor : public SensorBase {
public:
    explicit MockSensor(std::string name) : SensorBase(std::move(name)) {}
    
    // Mocks for the virtual methods
    MOCK_METHOD(void, start, (), (override));
    MOCK_METHOD(void, stop, (), (override));
    MOCK_METHOD(double, readValue, (), (const, override));
};

// 2. The Test Suite
class DataFusionTest : public ::testing::Test {
protected:
    DataFusion fusion;
};

// Test Case 1: Verify the average calculation with multiple sensors
TEST_F(DataFusionTest, VerifiesCorrectAverageCalculation) {
    // Arrange
    auto s1 = std::make_unique<MockSensor>("Mock_01");
    auto s2 = std::make_unique<MockSensor>("Mock_02");

    // Set expectations: Sensor 1 returns 10.0, Sensor 2 returns 20.0
    EXPECT_CALL(*s1, readValue()).WillRepeatedly(::testing::Return(10.0));
    EXPECT_CALL(*s2, readValue()).WillRepeatedly(::testing::Return(20.0));

    fusion.addSensor(s1.get());
    fusion.addSensor(s2.get());

    // Act
    fusion.process();
    double result = fusion.getResult();

    // Assert: (10 + 20) / 2 = 15.0
    EXPECT_NEAR(result, 15.0, 0.001);
}

// Test Case 2: Edge Case - No sensors added
TEST_F(DataFusionTest, HandlesEmptySensorListGracefully) {
    // Act
    fusion.process();
    
    // Assert: Result should remain 0.0 or default
    EXPECT_DOUBLE_EQ(fusion.getResult(), 0.0);
}

// Test Case 3: Edge Case - Single sensor
TEST_F(DataFusionTest, HandlesSingleSensor) {
    auto s1 = std::make_unique<MockSensor>("Mock_Single");
    EXPECT_CALL(*s1, readValue()).WillOnce(::testing::Return(42.0));

    fusion.addSensor(s1.get());
    fusion.process();

    EXPECT_DOUBLE_EQ(fusion.getResult(), 42.0);
}