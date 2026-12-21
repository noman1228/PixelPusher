#include "src_test.hpp"

void testFseqConverterSourceContract()
{
    const std::string header = readSrcProjectFile("include/FseqConverter.hpp");
    const std::string source = readSrcProjectFile("src/FseqConverter.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class c_FseqConverter", "enum class FileState_t", "WaitsForConversion",
         "CannotConvert", "NeedsConversion", "GetFileState", "GetFileStateName"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"c_FseqConverter::Run", "c_FseqConverter::FindWork",
         "c_FseqConverter::ConvertFile", "c_FseqConverter::ReplaceWithConverted",
         "c_FseqConverter::RemoveWorkingFile", "c_FseqConverter::FinishRename",
         "c_FseqConverter::RemoveLeftover", "c_FseqConverter::GetFileState",
         "c_FseqConverter::GetFileStateName", "c_FseqConverter::NeedsConversion",
         "c_FseqConverter::ForgetFile", "c_FseqConverter::NoteInterruptedConversion",
         "c_FseqConverter::PrepareRecord",
         "c_FseqConverter::ReportFailure", "c_FseqConverter::CopyFileTimes",
         "c_FseqConverter::KeepWatchdogFed", "c_FseqConverter::InputSize",
         "c_FseqConverter::ReadInput", "c_FseqConverter::BeginOutput",
         "c_FseqConverter::WriteOutput", "c_FseqConverter::ReadOutput",
         "c_FseqConverter::Alloc", "c_FseqConverter::Release",
         "c_FseqConverter::c_FseqConverter", "c_FseqConverter::~c_FseqConverter"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testFseqConverterSourceContract);
    return UNITY_END();
}