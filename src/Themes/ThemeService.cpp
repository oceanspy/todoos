#include "ThemeService.h"
#include "Presets/Default.h"

ThemeService::ThemeService(IOService& ioService,
                           ConfigService& configService,
                           ListService& listService,
                           ListItemService& listItemService)
  : ioService(ioService)
  , configService(configService)
  , listService(listService)
  , listItemService(listItemService)
{
    // Get console width
    consoleWidth = IOService::getConsoleDisplayWidth();
    getConsoleRowMaxLengthAndThemeType();
}

std::unique_ptr<Theme>
ThemeService::getTheme()
{
    std::string themeName = configService.getValue("theme");

    // Unable to find the theme defined: a warning, the command still runs with the default theme
    if (!themeName.empty() && themeName != "default") {
        ioService.br();
        ioService.info("Theme " + themeName + " not found. Using default.");
        ioService.br();
    }
    std::unique_ptr<Theme> theme =
        std::make_unique<Default>(ioService, listService, listItemService, consoleWidth, consoleRowLength);

    // Icon of the description mark: the default works with any font, a Nerd Font icon can be configured
    const std::string descriptionIcon = configService.getValue("descriptionIcon");
    if (!descriptionIcon.empty()) {
        theme->setDescriptionMark(descriptionIcon);
    }
    return theme;
}

void
ThemeService::getConsoleRowMaxLengthAndThemeType()
{
    consoleRowLength = CONST_WIDTH_DEFAULT_VALUE;

    // No console width set, we take default
    if (consoleWidth == 0) {
        consoleWidth = CONST_WIDTH_DEFAULT_VALUE;
    }

    // check if user has set a custom consoleRowMaxLength -- otherwise we take full width
    consoleRowLength = !configService.getValue("consoleRowMaxLength").empty() &&
                               std::stoi(configService.getValue("consoleRowMaxLength")) > 0
                           ? std::stoi(configService.getValue("consoleRowMaxLength"))
                           : consoleWidth;

    if (consoleRowLength > consoleWidth) {
        consoleRowLength = consoleWidth;
    }

    // consoleRowMaxLength have to be even:
    if (consoleRowLength % 2 != 0) {
        consoleRowLength -= 1;
    }
}

ThemeService
ThemeService::adaptConsoleRowLengthWithMaxItemValueLength(const std::vector<ListItemEntity>& listItems)
{
    getConsoleRowMaxLengthAndThemeType();

    int rowValueMaxLength = 0;
    for (const auto& listItem : listItems) {
        if ((*listItem.getValue()).length() > rowValueMaxLength) {
            rowValueMaxLength = static_cast<int>((*listItem.getValue()).length());
        }
    }

    // row max length is short => we keep the list short
    if (rowValueMaxLength <= 50) {
        consoleRowLength = CONST_WIDTH_DEFAULT_VALUE > consoleWidth ? consoleWidth : CONST_WIDTH_DEFAULT_VALUE;
        // Title max length is high, we use the default wide value
    } else {
        consoleRowLength =
            CONST_WIDTH_DEFAULT_WIDE_VALUE > consoleWidth ? consoleWidth : CONST_WIDTH_DEFAULT_WIDE_VALUE;
    }
    return *this;
}

ThemeService
ThemeService::substractConsoleRowLength(const int substract)
{
    getConsoleRowMaxLengthAndThemeType();

    if (consoleRowLength > 0 && consoleRowLength - substract > 0) {
        consoleRowLength -= substract;
    }

    return *this;
}
