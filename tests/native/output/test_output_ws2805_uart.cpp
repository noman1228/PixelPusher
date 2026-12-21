#include "output_test.hpp"

void testOutputWS2805Uart()
{
    const auto source = readOutputProjectFile("src/output/OutputWS2805Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputWS2805Uart::c_OutputWS2805Uart", "c_OutputWS2805Uart::~c_OutputWS2805Uart",
         "c_OutputWS2805Uart::Begin", "c_OutputWS2805Uart::SetConfig",
         "c_OutputWS2805Uart::Poll", "WS2805_PIXEL_UART_BAUDRATE("}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805Uart);
    return UNITY_END();
}