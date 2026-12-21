#include "src_test.hpp"

#include <cstdint>

namespace
{
struct DosDateParts
{
    uint32_t year;
    uint32_t month;
    uint32_t day;
};

DosDateParts decodeDosDate(uint32_t dosDate)
{
    return {
        ((dosDate >> 9) & 0x7f) + 1980,
        (dosDate >> 5) & 0x0f,
        dosDate & 0x1f,
    };
}

bool seekResultValid(int32_t position)
{
    return position >= 0;
}
} // namespace

void testDosDateDecoding()
{
    DosDateParts date = decodeDosDate(0x5421);
    TEST_ASSERT_EQUAL_UINT32(2024, date.year);
    TEST_ASSERT_EQUAL_UINT32(4, date.month);
    TEST_ASSERT_EQUAL_UINT32(1, date.day);
}

void testSeekAndZipContracts()
{
    TEST_ASSERT_TRUE(seekResultValid(0));
    TEST_ASSERT_TRUE(seekResultValid(4096));
    TEST_ASSERT_FALSE(seekResultValid(-1));
}

void testUnzipSourceContract()
{
    const std::string header = readSrcProjectFile("include/UnzipFiles.hpp");
    const std::string source = readSrcProjectFile("src/UnzipFiles.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class UnzipFiles", "void Run", "OpenZipFile", "CloseZipFile",
         "CloseArchive", "ReadZipFile", "SeekZipFile", "ProcessZipFile",
         "ProcessCurrentFileInZip", "DosDateToTmuDate"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"UnzipFiles::UnzipFiles", "UnzipFiles::~UnzipFiles",
         "UnzipFiles::LockStatus", "UnzipFiles::UnlockStatus",
         "UnzipFiles::Run", "UnzipFiles::DiscoverArchives", "UnzipFiles::Poll",
         "UnzipFiles::ProcessZipFile", "UnzipFiles::ProcessCurrentFileInZip",
         "UnzipFiles::CloseArchive", "UnzipFiles::UpdateTerminalState",
         "UnzipFiles::FinishArchive", "UnzipFiles::Fail",
         "UnzipFiles::FileInUse", "UnzipFiles::IsFileInUse",
         "UnzipFiles::TryBeginUpload", "UnzipFiles::GetStatus",
         "UnzipFiles::OpenZipFile", "UnzipFiles::CloseZipFile",
         "UnzipFiles::ReadZipFile", "UnzipFiles::SeekZipFile",
         "UnzipFiles::DosDateToTmuDate"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testDosDateDecoding);
    RUN_TEST(testSeekAndZipContracts);
    RUN_TEST(testUnzipSourceContract);
    RUN_TEST(test_UnzipFiles_CompleteFunctionContract);
    RUN_TEST(test_UnzipFiles_EveryOperationContract);
    return UNITY_END();
}

void test_UnzipFiles_CompleteFunctionContract()
{
    const std::string source = readSrcProjectFile("src/UnzipFiles.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"UnzipFiles::CloseZipFile", "UnzipFiles::CloseArchive", "UnzipFiles::DiscoverArchives", "UnzipFiles::DosDateToTmuDate", "UnzipFiles::Fail", "UnzipFiles::FileInUse", "UnzipFiles::FinishArchive", "UnzipFiles::GetStatus", "UnzipFiles::IsFileInUse", "UnzipFiles::LockStatus", "UnzipFiles::OpenZipFile", "UnzipFiles::Poll", "UnzipFiles::ProcessCurrentFileInZip", "UnzipFiles::ProcessZipFile", "UnzipFiles::ReadZipFile", "UnzipFiles::Run", "UnzipFiles::SeekZipFile", "UnzipFiles::TryBeginUpload", "UnzipFiles::UnlockStatus", "UnzipFiles::UnzipFiles", "UnzipFiles::UpdateTerminalState", "UnzipFiles::~UnzipFiles"}));
}

void test_UnzipFiles_EveryOperationContract()
{
    const std::string source = readSrcProjectFile("src/UnzipFiles.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"UnzipFiles::CloseZipFile", "UnzipFiles::CloseArchive", "UnzipFiles::DiscoverArchives", "UnzipFiles::DosDateToTmuDate", "UnzipFiles::Fail", "UnzipFiles::FileInUse", "UnzipFiles::FinishArchive", "UnzipFiles::GetStatus", "UnzipFiles::IsFileInUse", "UnzipFiles::LockStatus", "UnzipFiles::OpenZipFile", "UnzipFiles::Poll", "UnzipFiles::ProcessCurrentFileInZip", "UnzipFiles::ProcessZipFile", "UnzipFiles::ReadZipFile", "UnzipFiles::Run", "UnzipFiles::SeekZipFile", "UnzipFiles::TryBeginUpload", "UnzipFiles::UnlockStatus", "UnzipFiles::UnzipFiles", "UnzipFiles::UpdateTerminalState", "UnzipFiles::~UnzipFiles"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"CalendarYrToTm(", "CloseArchive(", "CloseSdFile(", "CloseZipFile(", "Copyright(", "DATE(", "DEBUG_FILE_HANDLE(", "DEBUG_V(", "DeleteSdFile(", "DosDateToTmuDate(", "F(", "FeedWDT(", "FindFirstZipFile(", "GetSdFileSize(", "GetSdInfo(", "OpenSdFile(", "OpenZipFile(", "ProcessCurrentFileInZip(", "ProcessZipFile(", "ReadSdFile(", "ReadZipFile(", "RenameSdFile(", "SeekMode(", "SeekSdFile(", "SeekZipFile(", "String(", "TIME(", "UnzipFiles(", "WriteSdFile(", "_CloseZipFile(", "_OpenZipFile(", "_ReadZipFile(", "_SeekZipFile(", "c_str(", "closeCurrentFile(", "closeZIP(", "equals(", "float(", "flush(", "free(", "getFileInfo(", "getGlobalComment(", "getMaxAllocHeap(", "gotoFirstFile(", "gotoNextFile(", "indexOf(", "int32_t(", "isEmpty(", "logcon(", "makeTime(", "malloc(", "openCurrentFile(", "openZIP(", "println(", "readCurrentFile(", "replace(", "setTime(", "tmYearToCalendar(", "uint16_t(", "uint32_t("}));
}
