#include "../../Actions/DescriptionAction/ItemTempFile.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ItemTempFile disables modelines for vim and neovim", "[ItemTempFile]")
{
    std::vector<std::string> expected = { "nvim", "--cmd", "set nomodeline", "/tmp/desc.md" };
    REQUIRE(ItemTempFile::buildEditorArguments("nvim", "/tmp/desc.md") == expected);

    expected = { "/usr/bin/vim", "--cmd", "set nomodeline", "/tmp/desc.md" };
    REQUIRE(ItemTempFile::buildEditorArguments("/usr/bin/vim", "/tmp/desc.md") == expected);
}

TEST_CASE("ItemTempFile passes only the file to other editors", "[ItemTempFile]")
{
    std::vector<std::string> expected = { "nano", "/tmp/desc.md" };
    REQUIRE(ItemTempFile::buildEditorArguments("nano", "/tmp/desc.md") == expected);

    expected = { "vi", "/tmp/desc.md" };
    REQUIRE(ItemTempFile::buildEditorArguments("vi", "/tmp/desc.md") == expected);
}
