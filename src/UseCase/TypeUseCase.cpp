#include "TypeUseCase.h"
#include "../Helpers/StringHelpers.h"
#include "../Helpers/TerminalStyle.h"

TypeUseCase::TypeUseCase(IOService& ioService, ListItemService& listItemService)
  : ioService(ioService)
  , listItemService(listItemService)
{
}

void
TypeUseCase::execute(Command& command)
{
    std::vector<std::string> arguments = command.getArguments();
    if (arguments.empty() || arguments.at(0) == "list") {
        show();
        return;
    }

    const std::string action = arguments.at(0);
    arguments.erase(arguments.begin());
    if (action == "add") {
        add(arguments);
    } else if (action == "remove") {
        remove(arguments);
    } else {
        ioService.br();
        ioService.error("Unknown type action: " + action + " (available: list, add, remove)");
        ioService.br();
    }
}

void
TypeUseCase::add(const std::vector<std::string>& arguments)
{
    ioService.br();
    if (arguments.size() < 2) {
        ioService.error("Please provide the slug and the color of the type: type add {slug} {color} [{name}]");
        ioService.br();
        return;
    }

    const std::string& slug = arguments.at(0);
    const std::string name =
        StringHelpers::vectorToString(std::vector<std::string>(arguments.begin() + 2, arguments.end()));
    try {
        const bool restored = listItemService.type().add(slug, arguments.at(1), name);
        const TypeEntity type = listItemService.type().find(slug);
        ioService.success(
            "Type " + slug + (restored ? " is back: " : " added: ") +
            StringHelpers::colorize(StringHelpers::colorize("· " + type.getName(), type.getColor()), ITALIC));
    } catch (const std::invalid_argument& e) {
        ioService.error(e.what());
        if (TypeEntity::toColorName(arguments.at(1)).empty()) {
            std::string colors;
            for (const std::string& colorName : TypeEntity::COLOR_NAMES) {
                colors += TypeEntity::toColorInput(colorName) + " ";
            }
            ioService.info("Colors: " + colors);
        }
    }
    ioService.br();
}

void
TypeUseCase::remove(const std::vector<std::string>& arguments)
{
    ioService.br();
    if (arguments.empty()) {
        ioService.error("Please provide the slug of the type: type remove {slug}");
        ioService.br();
        return;
    }

    try {
        listItemService.type().remove(arguments.at(0));
        ioService.success("Type " + arguments.at(0) +
                          " removed: it can't be given any more, the items that have it keep it.");
    } catch (const std::invalid_argument& e) {
        ioService.error(e.what());
    }
    ioService.br();
}

void
TypeUseCase::show()
{
    std::vector<std::vector<std::string>> rows = { { "SLUG", "NAME", "COLOR" } };
    const std::vector<TypeEntity> types = listItemService.type().getAll();
    for (const TypeEntity& type : types) {
        rows.push_back({ type.getSlug(),
                         type.getName(),
                         type.getColorName().empty() ? "-" : TypeEntity::toColorInput(type.getColorName()) });
    }

    std::vector<std::size_t> widths(rows.front().size(), 0);
    for (const auto& row : rows) {
        for (std::size_t i = 0; i < row.size(); i++) {
            widths[i] = std::max(widths[i], row[i].size());
        }
    }

    ioService.br();
    for (std::size_t r = 0; r < rows.size(); r++) {
        std::string line = " ";
        for (std::size_t i = 0; i < rows[r].size(); i++) {
            std::string cell = rows[r][i] + std::string(widths[i] - rows[r][i].size() + 3, ' ');
            // The name in the type color, as after the titles
            if (r > 0 && i == 1 && !types[r - 1].isDeleted()) {
                cell = StringHelpers::colorize(StringHelpers::colorize(cell, types[r - 1].getColor()), ITALIC);
            }
            line += cell;
        }

        if (r == 0) {
            ioService.print(StringHelpers::colorize(line, GRAY));
        } else if (types[r - 1].isDeleted()) {
            ioService.print(StringHelpers::colorize(line + "removed", GRAY));
        } else if (types[r - 1].getSlug() == TypeService::DEFAULT_SLUG) {
            ioService.print(line + StringHelpers::colorize("built in", GRAY));
        } else {
            ioService.print(line);
        }
    }
    ioService.br();
}
