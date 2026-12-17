#include "Default.h"
#include <algorithm>
#include <string>

Default::Default(IOService& ioService,
                 ListService& listService,
                 ListItemService& listItemService,
                 int consoleWidth,
                 int consoleRowMaxLength)
  : Theme(ioService, listService, listItemService, consoleWidth, Theme::titleWidth(consoleRowMaxLength))
  , consoleRowMaxLength(consoleRowMaxLength)
{
    wideDescription = isWide(consoleRowMaxLength);
    descriptionColumnLength = shownDescriptionColumnLength();
    if (isWide(consoleRowMaxLength)) {
        statsWhenLength = 26;
        statsCreatedCompletedLength = 20;
    } else {
        statsWhenLength = 18;
        statsCreatedCompletedLength = 10;
    }
    statsPercentageLength = 8;
}

void
Default::printMultipleListTitles(std::vector<ListName>& listNames)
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

    std::string line1 = " > " + buildListTitle(temporaryName) + buildListTitleSuffix(temporaryName);
    std::string line2 = "   " + buildListLastUpdate(summary.getLastUpdate());
    std::string line3 = "   " + StringHelpers::colorize("──────────────────────────────", GRAY);
    std::string line4 = "   " + buildShortStatsCounts(summary);

    ioService.brOrSkip();
    ioService.print(line1);
    ioService.print(line2);
    ioService.print(line3);
    ioService.print(line4);
    ioService.br();
}

void
Default::printListTitle(ListName& listName)
{
    ListCountSummary summary = listItemService.getCountSummary({ listName });

    std::string line1 = " > " + buildListTitle(listName) + buildListTitleSuffix(listName);
    std::string line2 = "   " + buildListLastUpdate(summary.getLastUpdate());
    std::string line3 = "   " + StringHelpers::colorize("──────────────────────────────", GRAY);
    std::string line4 = "   " + buildShortStatsCounts(summary);

    ioService.brOrSkip();
    ioService.print(line1);
    ioService.print(line2);
    ioService.print(line3);
    ioService.print(line4);
    ioService.br();
}

std::string
Default::buildListTitle(ListName& listName)
{
    std::string name = listName.getName();
    std::ranges::replace_if(name, [](char c) { return c == '_' || c == '.' || c == '-'; }, ' ');

    std::string title;
    title = StringHelpers::toUpper(name);
    title = StringHelpers::colorize(title, BOLD);

    if (listName.getVariant() == "delete") {
        title += StringHelpers::colorize(" (deleted items)", YELLOW);
    } else if (listName.getVariant() == "archive") {
        title += StringHelpers::colorize(" (archived items)", CYAN);
    }

    return title;
}

std::string
Default::buildListLastUpdate(const time_t& time)
{
    std::string updatedAt = StringHelpers::colorize(
        StringHelpers::colorize("Updated at: " + DateHelpers::formatTimestampToHumanDate(time), GRAY), ITALIC);
    return updatedAt;
}

std::string
Default::printListTitleRow()
{
    std::string line = "";
    line += StringHelpers::adjustStringLength("", TYPE_LINE_LENGTH);
    line += StringHelpers::adjustStringLength(" ID", idColumnLength);
    line += StringHelpers::adjustStringLength("", PRIORITY_LENGTH);
    line += StringHelpers::adjustStringLength("TITLE", consoleRowLength - idColumnExtraLength());
    if (isWide(consoleRowMaxLength)) {
        line += StringHelpers::adjustStringLength("STATUS", STATUS_LENGTH);
        line += StringHelpers::adjustStringLength("DATE", DATE_LENGTH);
    }
    return line;
}

std::string
Default::printListRow(const ListItemEntity& listItemEntity, bool hideListNameInLine)
{
    int listNameLeftOffset = 0;
    std::string line = "";

    line += buildTypeLine(listItemEntity);
    line += buildId(listItemEntity);
    line += buildPriority(listItemEntity);
    if (!hideListNameInLine) {
        listNameLeftOffset = 12;
        line += StringHelpers::adjustStringLength((*listItemEntity.getListName()).getName() + " ", LISTNAME_LENGTH);
    }
    // Status and date go on the first line of a wrapped title, with the description mark
    const std::string rightColumns =
        isWide(consoleRowMaxLength) ? buildStatus(listItemEntity) + buildDate(listItemEntity) : "";
    line += buildValueWithDescription(listItemEntity, listNameLeftOffset, rightColumns);
    return line;
}

void
Default::printATitle(std::string titleLine1, std::string titleLine2)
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
Default::printStats(ListName& listName)
{
    ListName listNameArchive = ListName::createVariant(listName, "archive");
    ListName listNameDelete = ListName::createVariant(listName, "delete");

    std::string todoCount = buildStatusCount(
        StatusService::QUEUED, "Queued", listItemService.countWithStatus(listName, { StatusService::QUEUED }));

    std::string startedCount = buildStatusCount(
        StatusService::STARTED, "Started", listItemService.countWithStatus(listName, { StatusService::STARTED }));

    std::string underReviewCount = buildStatusCount(
        StatusService::TRIAGED, "Triaged", listItemService.countWithStatus(listName, { StatusService::TRIAGED }));

    std::string deletedCount = std::to_string(listItemService.count(listNameDelete));
    deletedCount = " 🗑️ Deleted: " + deletedCount;

    std::string criticalCount =
        StringHelpers::colorize(" " + priorityIcon(PriorityService::CRITICAL) + " ",
                                priorityColor(PriorityService::CRITICAL)) +
        "Critical: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::CRITICAL })) + " ";

    if (isWide(consoleRowMaxLength)) {
        std::string total = " 📈 Total: " + std::to_string(listItemService.count(listName)) + " ";

        std::string pauseCount = buildStatusCount(
            StatusService::PAUSED, "Paused", listItemService.countWithStatus(listName, { StatusService::PAUSED }));

        int archivedCount = listItemService.countWithStatus(listName, { StatusService::COMPLETED });
        archivedCount += listItemService.countWithStatus(listNameArchive, { StatusService::COMPLETED });
        std::string archivedCountStr = " 🚀 Delivered: " + std::to_string(archivedCount) + " ";

        int cancelCount = listItemService.countWithStatus(listName, { StatusService::CANCELLED });
        cancelCount += listItemService.countWithStatus(listNameArchive, { StatusService::CANCELLED });
        std::string cancelCountStr = buildStatusCount(StatusService::CANCELLED, "Cancelled", cancelCount);

        std::string majorCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::MAJOR) + " ",
                                    priorityColor(PriorityService::MAJOR)) +
            "Major: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MAJOR })) + " ";
        std::string normalCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::NORMAL) + " ",
                                    priorityColor(PriorityService::NORMAL)) +
            "Normal: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::NORMAL })) + " ";
        std::string minorCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::MINOR) + " ",
                                    priorityColor(PriorityService::MINOR)) +
            "Minor: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MINOR })) + " ";
        std::string optionalCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::OPTIONAL) + " ",
                                    priorityColor(PriorityService::OPTIONAL)) +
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
        std::string total = " 📄 Total: " + std::to_string(listItemService.count(listName)) + " ";

        std::string pauseCount = buildStatusCount(
            StatusService::PAUSED, "Paused", listItemService.countWithStatus(listName, { StatusService::PAUSED }));

        std::string completedCount =
            buildStatusCount(StatusService::COMPLETED,
                             "Completed",
                             listItemService.countWithStatus(listName, { StatusService::COMPLETED }));

        std::string cancelCount =
            buildStatusCount(StatusService::CANCELLED,
                             "Cancelled",
                             listItemService.countWithStatus(listName, { StatusService::CANCELLED }));

        std::string archivedCount = " 🚀 Archived: " + std::to_string(listItemService.count(listNameArchive)) + " ";

        std::string cancelledArchivedCount =
            buildStatusCount(StatusService::CANCELLED,
                             "Cancelled",
                             listItemService.countWithStatus(listNameArchive, { StatusService::CANCELLED }));

        std::string majorCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::MAJOR) + " ",
                                    priorityColor(PriorityService::MAJOR)) +
            "Major: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MAJOR })) + " ";
        std::string normalCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::NORMAL) + " ",
                                    priorityColor(PriorityService::NORMAL)) +
            "Normal: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::NORMAL })) + " ";
        std::string minorCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::MINOR) + " ",
                                    priorityColor(PriorityService::MINOR)) +
            "Minor: " + std::to_string(listItemService.countWithPriority(listName, { PriorityService::MINOR })) + " ";
        std::string optionalCount =
            StringHelpers::colorize(" " + priorityIcon(PriorityService::OPTIONAL) + " ",
                                    priorityColor(PriorityService::OPTIONAL)) +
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
