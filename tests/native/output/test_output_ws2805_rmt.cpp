#include "output_test.hpp"

void testOutputWS2805Rmt()
{
    const auto source = readOutputProjectFile("src/output/OutputWS2805Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputWS2805Rmt::c_OutputWS2805Rmt", "c_OutputWS2805Rmt::~c_OutputWS2805Rmt",
         "c_OutputWS2805Rmt::Begin", "c_OutputWS2805Rmt::SetConfig",
         "c_OutputWS2805Rmt::Poll", "ISR_GetNextBitToSend"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805Rmt);
    return UNITY_END();
}