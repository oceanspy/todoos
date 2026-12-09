#include "ItemTempFile.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

ItemTempFile::ItemTempFile(IOService& ioService,
                           const DescribeItem& describeItem,
                           const DescriptionService& descriptionService)
  : ioService(ioService)
  , describeItem(describeItem)
  , descriptionService(descriptionService)
{
}

std::string
ItemTempFile::execute()
{
    std::filesystem::path editFilePath =
        descriptionService.getDraftFilePath(*describeItem.getListItem().getId(), describeItem.getListName());

    std::filesystem::create_directories(editFilePath.parent_path());

    if (std::filesystem::exists(editFilePath) && std::filesystem::file_size(editFilePath) > 0) {
        ioService.br();
        std::string answer;
        do {
            answer = ioService.ask("A previous draft was found. Recover it? [y/n]: ");
        } while (answer != "y" && answer != "Y" && answer != "n" && answer != "N");
        ioService.br();
        if (answer == "y" || answer == "Y") {
            openInEditor(editFilePath.string());
            return editFilePath.string();
        }
    }

    std::ofstream file(editFilePath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not write to description edit file.");
    }
    file << describeItem.asDescriptionItemFile();
    file.close();

    openInEditor(editFilePath.string());

    return editFilePath.string();
}

void
ItemTempFile::reopen(const std::string& filePath)
{
    openInEditor(filePath);
}

void
ItemTempFile::repair(const std::string& filePath, const DescribeItem& describeItem)
{
    std::ifstream file(filePath);
    std::string recoveredBody;

    if (file.is_open()) {
        std::string line;
        std::string lastTitleLineContent;
        std::ostringstream afterTitle;
        bool titleFound = false;

        while (std::getline(file, line)) {
            if (line.rfind("# ", 0) == 0) {
                titleFound = true;
                afterTitle.str("");
                afterTitle.clear();
                continue;
            }
            if (titleFound) {
                afterTitle << line << "\n";
            }
        }

        recoveredBody = titleFound ? afterTitle.str() : "";
    }

    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Could not repair description edit file.");
    }
    out << describeItem.asDescriptionItemFile();
    out << recoveredBody;
}

void
ItemTempFile::openInEditor(const std::string& filePath)
{
    std::string editor = resolveEditor();

    std::vector<std::string> arguments = buildEditorArguments(editor, filePath);
    std::vector<char*> argv;
    for (std::string& argument : arguments) {
        argv.push_back(argument.data());
    }
    argv.push_back(nullptr);

    pid_t pid = fork();
    if (pid == 0) {
        execvp(argv[0], argv.data());
        _exit(1);
    }
    if (pid == -1) {
        throw std::runtime_error("Could not launch editor.");
    }

    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
        throw std::runtime_error("Editor exited with error.");
    }
}

std::vector<std::string>
ItemTempFile::buildEditorArguments(const std::string& editor, const std::string& filePath)
{
    // Vim and Neovim parse "vi:", "vim:" and "ex:" in the first/last lines as modelines,
    // so a title such as "ex: ebox -> print" would be read as editor options.
    static const std::vector<std::string> vimFamily = { "vim", "nvim", "gvim", "view", "vimdiff", "nvim-qt" };
    std::string name = std::filesystem::path(editor).filename().string();

    std::vector<std::string> arguments = { editor };
    if (std::find(vimFamily.begin(), vimFamily.end(), name) != vimFamily.end()) {
        arguments.push_back("--cmd");
        arguments.push_back("set nomodeline");
    }
    arguments.push_back(filePath);
    return arguments;
}

std::string
ItemTempFile::resolveEditor()
{
    const char* visual = std::getenv("VISUAL");
    if (visual && visual[0] != '\0') {
        return visual;
    }

    const char* editor = std::getenv("EDITOR");
    if (editor && editor[0] != '\0') {
        return editor;
    }

    return "nano";
}
