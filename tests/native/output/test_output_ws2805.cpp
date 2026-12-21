#include "output_test.hpp"

void testOutputWS2805()
{
    const auto header = readOutputProjectFile("include/output/OutputWS2805.hpp");
    const auto source = readOutputProjectFile("src/output/OutputWS2805.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(header,
        {"class c_OutputWS2805", "SetConfig", "GetConfig", "GetStatus", "Begin"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputWS2805::c_OutputWS2805", "c_OutputWS2805::~c_OutputWS2805",
         "c_OutputWS2805::Begin", "c_OutputWS2805::GetConfig",
         "c_OutputWS2805::GetStatus", "c_OutputWS2805::SetConfig", "rgbcc"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805);
    return UNITY_END();
}