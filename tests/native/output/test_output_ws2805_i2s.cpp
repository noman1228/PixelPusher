#include "output_test.hpp"

void testOutputWS2805I2S()
{
    const auto source = readOutputProjectFile("src/output/OutputWS2805I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputWS2805I2S::c_OutputWS2805I2S", "c_OutputWS2805I2S::~c_OutputWS2805I2S",
         "c_OutputWS2805I2S::Begin", "c_OutputWS2805I2S::SetConfig",
         "c_OutputWS2805I2S::PauseOutput", "ISR_GetNextDataSlicesToSend"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805I2S);
    return UNITY_END();
}