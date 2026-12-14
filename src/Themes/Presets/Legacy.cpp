#include "Legacy.h"
#include <algorithm>
#include <string>

Legacy::Legacy(IOService& ioService,
               ListService& listService,
               ListItemService& listItemService,
               int consoleWidth,
               int consoleRowMaxLength)
  : Theme(ioService,
          listService,
          listItemService,
          consoleWidth,
          consoleRowMaxLength > 120   ? consoleRowMaxLength - 56
          : consoleRowMaxLength > 100 ? consoleRowMaxLength - 30
                                      : consoleRowMaxLength - 10)
  , consoleRowMaxLength(consoleRowMaxLength)
{
    if (consoleRowMaxLength > 120) {
        statsWhenLength = 26;
        statsCreatedCompletedLength = 20;
    } else {
        statsWhenLength = 18;
        statsCreatedCompletedLength = 10;
    }
    statsPercentageLength = 8;
}

std::string
Legacy::buildListTitle(ListName& listName)
{
    std::string name = listName.getName();
    std::ranges::replace_if(name, [](char c) { return c == '_' || c == '.' || c == '-'; }, ' ');

    std::string title = StringHelpers::toUpper(name);
    title = StringHelpers::colorize(title, BOLD);

    if (listName.getVariant() == "delete") {
        title += StringHelpers::colorize(" (deleted items)", YELLOW);
    } else if (listName.getVariant() == "archive") {
        title += StringHelpers::colorize(" (archived items)", CYAN);
    }

    return title;
}

void
Legacy::renderTitleBox(ListName& displayName, ListCountSummary& summary)
{
    std::string titleListName = buildListTitle(displayName);

    std::string totalStr = std::to_string(summary.total);
    int totalCharLength = 3 + static_cast<int>(totalStr.length());
    totalStr = "📈 " + totalStr;

    std::string todoStr = std::to_string(summary.getStatus(StatusService::QUEUED));
    int todoCharLength = 6 + static_cast<int>(todoStr.length());
    todoStr = "   📥 " + todoStr;

    std::string startedStr = std::to_string(summary.getStatus(StatusService::STARTED));
    int startedCharLength = 4 + static_cast<int>(startedStr.length());
    startedStr = " 🔨 " + startedStr;

    std::string underReviewStr = std::to_string(summary.getStatus(StatusService::TRIAGED));
    int underReviewCharLength = 4 + static_cast<int>(underReviewStr.length());
    underReviewStr = " ⚖️ " + underReviewStr;

    std::string pauseStr = std::to_string(summary.getStatus(StatusService::PAUSED));
    int pauseCharLength = 4 + static_cast<int>(pauseStr.length());
    pauseStr = " ⏸️ " + pauseStr;

    std::string blockedStr = std::to_string(summary.getStatus(StatusService::BLOCKED));
    int blockedCharLength = 4 + static_cast<int>(blockedStr.length());
    blockedStr = " 🧱 " + blockedStr;

    std::string completedStr = std::to_string(summary.getStatus(StatusService::COMPLETED));
    int completedCharLength = 4 + static_cast<int>(completedStr.length());
    completedStr = " ✅ " + completedStr;

    std::string archivedStr = std::to_string(summary.archived);
    int archivedCharLength = 6 + static_cast<int>(archivedStr.length());
    archivedStr = "   ⚡ " + archivedStr;

    std::string deliveredStr = std::to_string(summary.delivered);
    int deliveredCharLength = 6 + static_cast<int>(deliveredStr.length());
    deliveredStr = " / 🚀 " + deliveredStr;

    std::string cancelledStr = std::to_string(summary.cancelled);
    int cancelledCharLength = 4 + static_cast<int>(cancelledStr.length());
    cancelledStr = " 🚫 " + cancelledStr;

    std::string deletedStr = std::to_string(summary.deleted);
    int deletedCharLength = 4 + static_cast<int>(deletedStr.length());
    deletedStr = " 🗑️ " + deletedStr;

    std::string statusPrintCount = totalStr + todoStr + startedStr + underReviewStr + pauseStr + blockedStr +
                                   completedStr + archivedStr + deliveredStr + cancelledStr + deletedStr;
    int statusCountLength = totalCharLength + todoCharLength + startedCharLength + pauseCharLength + blockedCharLength +
                            completedCharLength + underReviewCharLength + archivedCharLength + deliveredCharLength +
                            cancelledCharLength + deletedCharLength;

    std::string criticalStr = StringHelpers::colorize("■ ", priorityColor(PriorityService::CRITICAL)) +
                              std::to_string(summary.getPriority(PriorityService::CRITICAL)) + " ";
    int criticalCharLength =
        2 + static_cast<int>(std::to_string(summary.getPriority(PriorityService::CRITICAL)).length()) + 1;

    std::string majorStr = StringHelpers::colorize("● ", priorityColor(PriorityService::MAJOR)) +
                           std::to_string(summary.getPriority(PriorityService::MAJOR)) + " ";
    int majorCharLength =
        2 + static_cast<int>(std::to_string(summary.getPriority(PriorityService::MAJOR)).length()) + 1;

    std::string normalStr = StringHelpers::colorize("● ", priorityColor(PriorityService::NORMAL)) +
                            std::to_string(summary.getPriority(PriorityService::NORMAL)) + " ";
    int normalCharLength =
        2 + static_cast<int>(std::to_string(summary.getPriority(PriorityService::NORMAL)).length()) + 1;

    std::string minorStr = StringHelpers::colorize("● ", priorityColor(PriorityService::MINOR)) +
                           std::to_string(summary.getPriority(PriorityService::MINOR)) + " ";
    int minorCharLength =
        2 + static_cast<int>(std::to_string(summary.getPriority(PriorityService::MINOR)).length()) + 1;

    std::string optionalStr = StringHelpers::colorize("◌ ", priorityColor(PriorityService::OPTIONAL)) +
                              std::to_string(summary.getPriority(PriorityService::OPTIONAL)) + " ";
    int optionalCharLength =
        2 + static_cast<int>(std::to_string(summary.getPriority(PriorityService::OPTIONAL)).length()) + 1;

    std::string priorityPrintCount = criticalStr + majorStr + normalStr + minorStr + optionalStr;
    int priorityCountLength =
        criticalCharLength + majorCharLength + normalCharLength + minorCharLength + optionalCharLength;

    int listTitleLength = consoleRowLength;
    int separator = listTitleLength - (statusCountLength + priorityCountLength);
    if (separator <= 10) {
        statusPrintCount = totalStr + todoStr + startedStr + underReviewStr + pauseStr + deliveredStr + deletedStr;
        statusCountLength = totalCharLength + todoCharLength + startedCharLength + pauseCharLength +
                            underReviewCharLength + deliveredCharLength + deletedCharLength;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }
    if (separator <= 10) {
        statusPrintCount = totalStr + todoStr + startedStr + underReviewStr + pauseStr;
        statusCountLength =
            totalCharLength + todoCharLength + startedCharLength + pauseCharLength + underReviewCharLength;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }
    if (separator <= 10) {
        statusPrintCount = totalStr + deliveredStr;
        statusCountLength = totalCharLength + deliveredCharLength;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }
    if (separator <= 10) {
        statusPrintCount = totalStr;
        statusCountLength = totalCharLength;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }
    if (separator <= 10) {
        priorityPrintCount = criticalStr + majorStr;
        priorityCountLength = criticalCharLength + majorCharLength;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }
    if (separator <= 10) {
        priorityPrintCount = "";
        priorityCountLength = 0;
        separator = listTitleLength - (statusCountLength + priorityCountLength);
    }

    std::string showCount = statusPrintCount + StringHelpers::adjustStringLength("", separator) + priorityPrintCount;

    int listNameLength = static_cast<int>(StringHelpers::countCharsWithoutBashCodes(titleListName));
    int paddingLength = (listTitleLength - listNameLength) / 2;
    std::string paddingLeft =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLength, "─"), GRAY);
    std::string paddingRight =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLength, "─"), GRAY);

    if ((listTitleLength - listNameLength) % 2 != 0) {
        titleListName += StringHelpers::colorize("─", GRAY);
    }

    std::string line1 = " ╔═══" + StringHelpers::adjustStringLengthWithString("═", listTitleLength, "═") + "═══╗";
    std::string line2 = " ║   " + paddingLeft + titleListName + paddingRight + "   ║";
    std::string line3 = " ║   " + showCount + "   ║";
    std::string line4 = " ╚═══" + StringHelpers::adjustStringLengthWithString("═", listTitleLength, "═") + "═══╝";

    ioService.print(StringHelpers::colorize(line1, WHITE));
    ioService.print(line2);
    ioService.print(line3);
    ioService.print(StringHelpers::colorize(line4, WHITE));
    ioService.br();
}

void
Legacy::printListTitle(ListName& listName)
{
    ListCountSummary summary = listItemService.getCountSummary({ listName });
    if (!buildListSource(listName).empty()) {
        ioService.print(" " + buildListSource(listName));
    }
    renderTitleBox(listName, summary);
}

void
Legacy::printMultipleListTitles(std::vector<ListName>& listNames)
{
    ListCountSummary summary = listItemService.getCountSummary(listNames);

    std::string names = "";
    std::string variant;
    for (const auto& listName : listNames) {
        names += listName.getName() + ", ";
        if (variant.length() == 0) {
            variant = listName.getVariant();
        }
    }
    names.pop_back();
    names.pop_back();

    ListName temporaryName = ListName(names, variant);
    renderTitleBox(temporaryName, summary);
}

std::string
Legacy::printListTitleRow()
{
    std::string line = "";
    line += StringHelpers::adjustStringLength(" ID", idColumnLength);
    line += StringHelpers::adjustStringLength("", PRIORITY_LENGTH);
    line += StringHelpers::adjustStringLength("TITLE", consoleRowLength - idColumnExtraLength());
    if (consoleRowMaxLength > 100) {
        line += StringHelpers::adjustStringLength("STATUS", STATUS_LENGTH);
    }
    if (consoleRowMaxLength > 120) {
        line += StringHelpers::adjustStringLength("DATE", DATE_LENGTH);
    }
    return line;
}

std::string
Legacy::printListRow(const ListItemEntity& listItemEntity, bool hideListNameInLine)
{
    int listNameLeftOffset = 0;
    std::string line = "";

    line += buildId(listItemEntity);
    line += buildPriority(listItemEntity);
    if (!hideListNameInLine) {
        listNameLeftOffset = 12;
        line += StringHelpers::adjustStringLength((*listItemEntity.getListName()).getName() + " ", LISTNAME_LENGTH);
    }
    line += buildValue(listItemEntity, listNameLeftOffset);
    if (consoleRowMaxLength > 100) {
        line += buildStatus(listItemEntity);
    }
    if (consoleRowMaxLength > 120) {
        line += buildDate(listItemEntity);
    }
    return line;
}

void
Legacy::printATitle(std::string titleLine1, std::string titleLine2)
{
    int titleLength = titleLine1.length() > titleLine2.length() ? static_cast<int>(titleLine1.length())
                                                                : static_cast<int>(titleLine2.length());

    if (consoleRowLength > titleLength * 2) {
        consoleRowLength = titleLength * 2 > 60 ? titleLength * 2 : 60;
    }
    int paddingLengthLine1 = (consoleRowLength - static_cast<int>(titleLine1.length())) / 2;
    int paddingLengthLine2 = (consoleRowLength - static_cast<int>(titleLine2.length())) / 2;
    std::string paddingLeftLine1 =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLengthLine1, "─"), GRAY);
    std::string paddingRightLine1 =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLengthLine1, "─"), GRAY);
    std::string paddingLeftLine2 =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLengthLine2, " "), GRAY);
    std::string paddingRightLine2 =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("", paddingLengthLine2, " "), GRAY);

    if (static_cast<int>(titleLine1.length()) % 2 != 0) {
        paddingRightLine1 += " ";
    }
    if (static_cast<int>(titleLine2.length()) % 2 != 0) {
        paddingRightLine2 += " ";
    }

    std::string line1 = " ╔═══" + StringHelpers::adjustStringLengthWithString("═", consoleRowLength, "═") + "═══╗";
    std::string line2 = " ║   " + paddingLeftLine1 + StringHelpers::toUpper(titleLine1) + paddingRightLine1 + "   ║";
    std::string line3 = " ║   " + paddingLeftLine2 + StringHelpers::toUpper(titleLine2) + paddingRightLine2 + "   ║";
    std::string line4 = " ╚═══" + StringHelpers::adjustStringLengthWithString("═", consoleRowLength, "═") + "═══╝";

    ioService.print(StringHelpers::colorize(line1, WHITE));
    ioService.print(line2);
    if (!titleLine2.empty()) {
        ioService.print(line3);
    }
    ioService.print(StringHelpers::colorize(line4, WHITE));
    ioService.br();
}

void
Legacy::printStats(ListName& listName)
{
    ListName listNameArchive = ListName::createVariant(listName, "archive");
    ListName listNameDelete = ListName::createVariant(listName, "delete");

    std::string todoCount =
        " 📥 Queued: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::QUEUED }));
    std::string startedCount =
        " 🔨 Started: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::STARTED }));
    std::string underReviewCount =
        " ⚖️ Triaged: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::TRIAGED }));
    std::string deletedCount = "  🗑️ Deleted: " + std::to_string(listItemService.count(listNameDelete));

    std::string criticalCount =
        StringHelpers::colorize(" ■ ", priorityColor(PriorityService::CRITICAL)) +
        "Critical: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::CRITICAL })) + " ";

    if (consoleRowMaxLength > 100) {
        std::string total = " 📈 Total: " + std::to_string(listItemService.count(listName));

        std::string pauseCount =
            " ⏸️ Paused: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::PAUSED }));

        int archivedCount = listItemService.countWithStatus(listName, { StatusService::COMPLETED });
        archivedCount += listItemService.countWithStatus(listNameArchive, { StatusService::COMPLETED });
        std::string archivedCountStr = " 🚀 Delivered: " + std::to_string(archivedCount);

        int cancelCount = listItemService.countWithStatus(listName, { StatusService::CANCELLED });
        cancelCount += listItemService.countWithStatus(listNameArchive, { StatusService::CANCELLED });
        std::string cancelCountStr = " 🚫 Cancelled: " + std::to_string(cancelCount);

        std::string majorCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::MAJOR)) +
            "Major: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MAJOR })) + " ";
        std::string normalCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::NORMAL)) +
            "Normal: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::NORMAL })) + " ";
        std::string minorCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::MINOR)) +
            "Minor: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MINOR })) + " ";
        std::string optionalCount =
            StringHelpers::colorize(" ◌ ", priorityColor(PriorityService::OPTIONAL)) +
            "Optional: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::OPTIONAL }));

        ioService.printWithoutLineBreak(total);
        ioService.printWithoutLineBreak(todoCount);
        ioService.printWithoutLineBreak(startedCount);
        ioService.printWithoutLineBreak(underReviewCount);
        ioService.printWithoutLineBreak(pauseCount);
        ioService.br();
        ioService.printWithoutLineBreak(archivedCountStr);
        ioService.printWithoutLineBreak(cancelCountStr);
        ioService.printWithoutLineBreak(deletedCount);
        ioService.br();
        ioService.printWithoutLineBreak(criticalCount);
        ioService.printWithoutLineBreak(majorCount);
        ioService.printWithoutLineBreak(normalCount);
        ioService.printWithoutLineBreak(minorCount);
        ioService.printWithoutLineBreak(optionalCount);
        ioService.br();
    } else {
        std::string total = " 📈 Total: " + std::to_string(listItemService.count(listName));

        std::string pauseCount =
            " ⏸️ Paused: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::PAUSED }));

        std::string completedCount =
            " ✅ Completed: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::COMPLETED }));

        std::string cancelCount =
            " 🪧 Cancelled: " + std::to_string(listItemService.countWithStatus(listName, { StatusService::CANCELLED }));

        std::string archivedCount = " 🚀 Archived: " + std::to_string(listItemService.count(listNameArchive));

        std::string cancelledArchivedCount =
            "  🧱 Cancelled: " +
            std::to_string(listItemService.countWithStatus(listNameArchive, { StatusService::CANCELLED }));

        std::string majorCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::MAJOR)) +
            "Major: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MAJOR })) + " ";
        std::string normalCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::NORMAL)) +
            "Normal: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::NORMAL })) + " ";
        std::string minorCount =
            StringHelpers::colorize(" ● ", priorityColor(PriorityService::MINOR)) +
            "Minor: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MINOR })) + " ";
        std::string optionalCount =
            StringHelpers::colorize(" ◌ ", priorityColor(PriorityService::OPTIONAL)) +
            "Optional: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::OPTIONAL }));

        ioService.printWithoutLineBreak(total);
        ioService.printWithoutLineBreak(todoCount);
        ioService.printWithoutLineBreak(startedCount);
        ioService.printWithoutLineBreak(underReviewCount);
        ioService.printWithoutLineBreak(pauseCount);
        ioService.printWithoutLineBreak(completedCount);
        ioService.printWithoutLineBreak(cancelCount);
        ioService.br();
        ioService.br();
        ioService.printWithoutLineBreak(archivedCount);
        ioService.printWithoutLineBreak(cancelledArchivedCount);
        ioService.printWithoutLineBreak(deletedCount);
        ioService.br();
        ioService.br();
        ioService.printWithoutLineBreak(criticalCount);
        ioService.printWithoutLineBreak(majorCount);
        ioService.printWithoutLineBreak(normalCount);
        ioService.printWithoutLineBreak(minorCount);
        ioService.printWithoutLineBreak(optionalCount);
        ioService.br();
        ioService.br();
        ioService.br();
    }

    ioService.br();
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength(" WHEN", statsWhenLength));
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength("COMPL./CREAT.", statsCreatedCompletedLength));
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength("PERC.", statsPercentageLength));
    ioService.br();
    printFullLine(GRAY);
    renderListStatLine(listName, DateHelpers::getTodayStart(), DateHelpers::getTodayEnd(), "today");
    renderListStatLine(listName, DateHelpers::getTodayStart(-1), DateHelpers::getTodayEnd(-1), "yesterday");
    ioService.br();
    renderListStatLine(listName,
                       DateHelpers::getDayStart("monday", time(nullptr)),
                       DateHelpers::getDayEnd("monday", time(nullptr)),
                       "monday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("tuesday", time(nullptr)),
                       DateHelpers::getDayEnd("tuesday", time(nullptr)),
                       "tuesday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("wednesday", time(nullptr)),
                       DateHelpers::getDayEnd("wednesday", time(nullptr)),
                       "wednesday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("thursday", time(nullptr)),
                       DateHelpers::getDayEnd("thursday", time(nullptr)),
                       "thursday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("friday", time(nullptr)),
                       DateHelpers::getDayEnd("friday", time(nullptr)),
                       "friday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("saturday", time(nullptr)),
                       DateHelpers::getDayEnd("saturday", time(nullptr)),
                       "saturday");
    renderListStatLine(listName,
                       DateHelpers::getDayStart("sunday", time(nullptr)),
                       DateHelpers::getDayEnd("sunday", time(nullptr)),
                       "sunday");
    ioService.br();
    renderListStatLine(listName, DateHelpers::getWeekStart(), DateHelpers::getWeekEnd(), "this week");
    renderListStatLine(listName, DateHelpers::getWeekStart(-1), DateHelpers::getWeekEnd(-1), "last week");
    ioService.br();
    renderListStatLine(listName, DateHelpers::getMonthStart(), DateHelpers::getMonthEnd(), "this month");
    renderListStatLine(listName, DateHelpers::getMonthStart(-1), DateHelpers::getMonthEnd(-1), "last month");
    ioService.br();
    renderListStatLine(listName, DateHelpers::getYearStart(), DateHelpers::getYearEnd(), "this year");
    renderListStatLine(listName, 0, time(nullptr), "since started");
}
