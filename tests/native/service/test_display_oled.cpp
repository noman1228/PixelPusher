#include <unity.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace
{
std::string readOledSource(const std::string& relativePath)
{
    std::filesystem::path directory = std::filesystem::absolute(".");
    for (int depth = 0; depth < 8; ++depth)
    {
        const std::filesystem::path candidate = directory / relativePath;
        if (std::filesystem::exists(candidate))
        {
            std::ifstream stream(candidate);
            std::ostringstream contents;
            contents << stream.rdbuf();
            return contents.str();
        }
        if (!directory.has_parent_path()) break;
        directory = directory.parent_path();
    }
    return {};
}

bool containsAll(const std::string& text, const std::vector<std::string>& values)
{
    for (const std::string& value : values)
        if (text.find(value) == std::string::npos) return false;
    return true;
}
} // namespace

void testOledServiceSourceContract()
{
    const std::string header = readOledSource("include/service/DisplayOLED.h");
    const std::string source = readOledSource("src/service/DisplayOLED.cpp");
    TEST_ASSERT_TRUE(containsAll(header,
        {"class c_OLED", "void Begin", "void Poll", "void Flip", "ShowToast", "UpdateUploadStatus"}));
    TEST_ASSERT_TRUE(containsAll(source,
        {"c_OLED::Begin", "c_OLED::Poll", "c_OLED::Flip",
         "c_OLED::ShowToast", "c_OLED::UpdateUploadStatus"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOledServiceSourceContract);
    return UNITY_END();
}