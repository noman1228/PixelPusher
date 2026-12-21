#include "src_test.hpp"

void testFseqDecoderSourceContract()
{
    const std::string header = readSrcProjectFile("include/FseqDecoder.hpp");
    const std::string source = readSrcProjectFile("src/FseqDecoder.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class c_FseqDecoderIo", "FseqDecoderConfig_t", "FseqDecoderStats_t", "FseqDecoderRun"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"FseqDecoderRun", "InflateZlibRegion", "ZstdFrame", "CompressedBlock",
         "pgm_read_byte(", "pgm_read_word(", "pgm_read_dword("}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testFseqDecoderSourceContract);
    return UNITY_END();
}