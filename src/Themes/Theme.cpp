#include "Theme.h"
#include <algorithm>
#include <cmath>

void
Theme::print(ListName& listName, std::vector<ListItemEntity> listItems, bool showListName, bool showTitle)
{
    fitIdColumn(listItems);
    fitDescriptionColumn(listItems);

    bool hideListNameInLine = false;
    if (showListName) {
        printListTitle(listName);
        hideListNameInLine = true;
    }

    if (showTitle) {
        std::string title = printListTitleRow();
        ioService.print(title);
        printFullLine(GRAY);
    }

    if (listItems.empty() && showTitle) {
        ioService.print(" No items found.");
        return;
    }

    for (size_t i = 0; i < listItems.size(); i++) {
        childConnector = childConnectorFor(listItems, i);
        std::string line = printListRow(listItems[i], hideListNameInLine);
        ioService.print(line);
    }
    childConnector = "";
}

std::string
Theme::buildListSource(const ListName& listName)
{
    if (listName.getSource().empty()) {
        return "";
    }
    return StringHelpers::colorize("List chosen by " + listName.getSource(), GRAY);
}

std::string
Theme::buildListSourceSuffix(const ListName& listName)
{
    if (listName.getSource().empty()) {
        return "";
    }
    return "  " + StringHelpers::colorize("\xC2\xB7 " + listName.getSource(), GRAY);
}

void
Theme::printMultipleList(std::vector<ListName>& listNames, std::vector<ListItemEntity>& listItems)
{
    printMultipleListTitles(listNames);
    fitIdColumn(listItems);
    fitDescriptionColumn(listItems);

    std::string title = printListTitleRow();
    ioService.print(title);
    printFullLine(GRAY);

    if (listItems.empty()) {
        ioService.print(" No items found.");
        return;
    }

    for (size_t i = 0; i < listItems.size(); i++) {
        childConnector = childConnectorFor(listItems, i);
        std::string line = printListRow(listItems[i], false);
        ioService.print(line);
    }
    childConnector = "";
}

std::string
Theme::childConnectorFor(const std::vector<ListItemEntity>& listItems, size_t index)
{
    const ListItemEntity& item = listItems[index];
    if (!item.hasParent()) {
        return "";
    }

    // Shown under its parent: walking up through its siblings reaches the parent row
    const std::string parentKey = ListItemService::itemKey(item, *item.getParentId());
    auto isSibling = [&parentKey](const ListItemEntity& row) {
        return row.hasParent() && ListItemService::itemKey(row, *row.getParentId()) == parentKey;
    };

    size_t j = index;
    while (j > 0 && isSibling(listItems[j - 1])) {
        j--;
    }
    if (j == 0 || ListItemService::itemKey(listItems[j - 1], *listItems[j - 1].getId()) != parentKey) {
        return "";
    }

    const bool isLast = index + 1 >= listItems.size() || !isSibling(listItems[index + 1]);
    return isLast ? "└─ " : "├─ ";
}

void
Theme::fitIdColumn(const std::vector<ListItemEntity>& listItems)
{
    idColumnLength = ID_LENGTH;
    for (const ListItemEntity& listItemEntity : listItems) {
        int length = static_cast<int>((*listItemEntity.getId()).length()) + 2;
        if (length > idColumnLength) {
            idColumnLength = length;
        }
    }
}

void
Theme::fitDescriptionColumn(const std::vector<ListItemEntity>& listItems)
{
    const bool anyDescribed = std::ranges::any_of(
        listItems, [](const ListItemEntity& listItemEntity) { return *listItemEntity.hasDescription(); });
    descriptionColumnLength = anyDescribed ? shownDescriptionColumnLength() : 0;
}

void
Theme::setDescriptionMark(const std::string& icon)
{
    descriptionMark = icon;
    if (descriptionColumnLength > 0) {
        descriptionColumnLength = shownDescriptionColumnLength();
    }
}

int
Theme::shownDescriptionColumnLength() const
{
    // The lengths are given for a one-column icon; a wider one (an emoji) widens the column
    const int extraIconWidth = std::max(0, static_cast<int>(StringHelpers::displayWidth(descriptionMark)) - 1);
    return (wideDescription ? DESCRIPTION_LENGTH : NARROW_DESCRIPTION_LENGTH) + extraIconWidth;
}

int
Theme::titleWidth(int consoleRowMaxLength)
{
    if (isWide(consoleRowMaxLength)) {
        return consoleRowMaxLength - ID_LENGTH - PRIORITY_LENGTH - STATUS_LENGTH - DATE_LENGTH - WIDE_ROW_MARGIN;
    }
    return consoleRowMaxLength - ID_LENGTH - PRIORITY_LENGTH;
}

std::string
Theme::buildId(const ListItemEntity& listItemEntity)
{
    std::string id = StringHelpers::adjustStringLength(" " + *listItemEntity.getId() + " ", idColumnLength);
    if (*(*listItemEntity.status()).isClosed()) {
        return StringHelpers::colorize(id, GRAY);
    }
    return id;
}

std::string
Theme::buildStatus(const ListItemEntity& listItemEntity)
{
    std::string render;
    std::string icon = *(*listItemEntity.status()).getIcon() + " ";
    render = !(*listItemEntity.status()).getStyle().empty()
                 ? StringHelpers::colorize(*(*listItemEntity.status()).getName(), (*listItemEntity.status()).getStyle())
                 : *(*listItemEntity.status()).getName();

    render = StringHelpers::adjustStringLength(icon + render, STATUS_LENGTH);
    std::string final_render = StringHelpers::colorize(render, (*listItemEntity.status()).getColor());

    return final_render;
}

std::string
Theme::buildPriority(const ListItemEntity& listItemEntity)
{
    // A described item shows the hollow variant of its priority icon
    const PriorityEntity& priority = *listItemEntity.priority();
    const std::string icon =
        " " + (*listItemEntity.hasDescription() ? *priority.getDescribedIcon() : *priority.getIcon()) + "  ";
    if (*(*listItemEntity.status()).isClosed()) {
        return StringHelpers::colorize(icon, GRAY);
    }
    return StringHelpers::colorize(icon, priority.getColor());
}

std::string
Theme::titleColor(const ListItemEntity& listItemEntity)
{
    // The status color, whatever the priority: a gray for low priorities was unreadable on light themes
    return (*listItemEntity.status()).getColor();
}

std::string
Theme::formatLineCount(int lines)
{
    if (lines >= 100000) {
        return "+99k ln";
    }
    if (lines >= 1000) {
        return std::to_string(lines / 1000) + "k ln";
    }
    return std::to_string(lines) + " ln";
}

std::string
Theme::buildDescriptionMark(const ListItemEntity& listItemEntity)
{
    // No row of the list has a description: no column at all
    if (descriptionColumnLength == 0) {
        return "";
    }
    // Same color and style as the title text (italic, struck through...)
    const std::string color = titleColor(listItemEntity);
    const std::string style = (*listItemEntity.status()).getStyle();
    const auto styled = [&color, &style](const std::string& text) {
        const std::string colored = StringHelpers::colorize(text, color);
        return style.empty() ? colored : StringHelpers::colorize(colored, style);
    };
    if (!wideDescription) {
        // Narrow: just the icon, nothing for an item without description
        return *listItemEntity.hasDescription() ? "  " + styled(descriptionMark) + " " : "";
    }
    if (!*listItemEntity.hasDescription()) {
        return StringHelpers::adjustStringLength("", descriptionColumnLength);
    }
    // The count is right-aligned before the icon: "   57 ln <mark>", "  157 ln <mark>", "   1k ln <mark>"
    const std::string count = formatLineCount(listItemEntity.getDescriptionLines());
    // The padding stays outside the style, so a strikethrough does not run over it
    const std::string padding = std::string(2 + LINE_COUNT_LENGTH - count.size(), ' ');
    return StringHelpers::adjustStringLength(padding + styled(count + " " + descriptionMark), descriptionColumnLength);
}

std::string
Theme::buildValueWithDescription(const ListItemEntity& listItemEntity,
                                 const int leftOffset,
                                 const std::string& rightColumns)
{
    const std::string value = buildValue(listItemEntity, leftOffset);
    const std::string columns = buildDescriptionMark(listItemEntity) + rightColumns;
    const size_t firstLineEnd = value.find('\n');
    if (firstLineEnd == std::string::npos) {
        // One line, padded to the title width: the columns line up after it
        return value + columns;
    }
    if (columns.empty()) {
        return value;
    }

    // Wrapped title: pad the first line to the title width, then the columns
    std::string firstLine = value.substr(0, firstLineEnd);
    const int titleWidth = consoleRowLength - leftOffset - idColumnExtraLength() - descriptionColumnLength;
    const int padding = titleWidth - static_cast<int>(StringHelpers::countCharsWithoutBashCodes(firstLine));
    if (padding > 0) {
        firstLine += std::string(padding, ' ');
    }
    // The last line is padded to the title width too: drop that padding, nothing follows it any more
    std::string rest = value.substr(firstLineEnd);
    rest.erase(rest.find_last_not_of(' ') + 1);
    return firstLine + columns + rest;
}

std::string
Theme::buildValue(const ListItemEntity& listItemEntity, const int leftOffset)
{
    // Trailing spaces (word separator, column padding) stay outside the style: a strikethrough ends with the text
    const std::string color = titleColor(listItemEntity);
    auto colorizeValue = [&listItemEntity, &color](const std::string& text) {
        const size_t textEnd = text.find_last_not_of(' ') + 1;
        return StringHelpers::colorize(StringHelpers::colorize(text.substr(0, textEnd), color),
                                       (*listItemEntity.status()).getStyle()) +
               text.substr(textEnd);
    };

    // Each wrapped line is styled on its own, so a style like strikethrough does not run over the
    // indentation of the next line
    const int connectorLength = childConnector.empty() ? 0 : CHILD_CONNECTOR_LENGTH;
    const int leadingSpaces = idColumnLength + PRIORITY_LENGTH + leftOffset + connectorLength;
    // The title leaves room for the description mark column that follows it
    std::string value =
        autoLineBreak(*listItemEntity.getValue(),
                      consoleRowLength - leftOffset - idColumnExtraLength() - connectorLength - descriptionColumnLength,
                      leadingSpaces);

    const std::string lineBreak = "\n" + StringHelpers::adjustStringLength("", leadingSpaces);
    std::string continuation = lineBreak;
    std::string render;
    if (!childConnector.empty()) {
        // Child row: the connector takes the first columns of the value, wrapped lines line up under the
        // child's text and keep the vertical line while more children follow
        continuation = "\n" + StringHelpers::adjustStringLength("", leadingSpaces - CHILD_CONNECTOR_LENGTH) +
                       StringHelpers::colorize(childConnector == "├─ " ? "│  " : "   ", GRAY);
        render = StringHelpers::colorize(childConnector, GRAY);
    }
    size_t start = 0;
    size_t found;
    while ((found = value.find(lineBreak, start)) != std::string::npos) {
        render += colorizeValue(value.substr(start, found - start)) + continuation;
        start = found + lineBreak.size();
    }
    render += colorizeValue(value.substr(start));
    return render;
}

std::string
Theme::buildDate(const ListItemEntity& listItemEntity)
{
    if (!*(*listItemEntity.status()).isClosed() && *listItemEntity.getDueAt() > 0) {
        if (*(*listItemEntity.status()).isPassive()) {
            return StringHelpers::colorize(
                StringHelpers::adjustStringLength(
                    "Deadl.: " + DateHelpers::formatTimestampToHumanDate(*listItemEntity.getDueAt(), "date"),
                    DATE_LENGTH),
                (*listItemEntity.status()).getColor());
        }

        // if due date > now + 10 days
        if (*listItemEntity.getDueAt() > time(nullptr) + 864000) {
            return StringHelpers::colorize(
                StringHelpers::adjustStringLength(
                    "Deadl.: " + DateHelpers::formatTimestampToHumanDate(*listItemEntity.getDueAt(), "date"),
                    DATE_LENGTH),
                GREEN);
        }
        // if due date > now + 4 days
        else if (*listItemEntity.getDueAt() > time(nullptr) + 345600) {
            return StringHelpers::colorize(
                StringHelpers::adjustStringLength(
                    "Deadl.: " + DateHelpers::formatTimestampToHumanDate(*listItemEntity.getDueAt(), "date"),
                    DATE_LENGTH),
                LIGHT_YELLOW);
        }
        // if date < now
        else if (*listItemEntity.getDueAt() < time(nullptr) + 86400) {
            return StringHelpers::colorize(
                "Deadl.: " + DateHelpers::formatTimestampToHumanDate(*listItemEntity.getDueAt(), "date"), BG_RED);
        }

        return StringHelpers::colorize(
            StringHelpers::adjustStringLength(
                "Deadl.: " + DateHelpers::formatTimestampToHumanDate(*listItemEntity.getDueAt(), "date"), DATE_LENGTH),
            LIGHT_RED);
    }

    if (!*(*listItemEntity.status()).isClosed()) {
        if (DateHelpers::isTimestampToday(*listItemEntity.getCreatedAt())) {
            return StringHelpers::colorize(
                StringHelpers::adjustStringLength(
                    "Today at " + DateHelpers::formatTimestamp(*listItemEntity.getCreatedAt(), "shortTime"),
                    DATE_LENGTH),
                LIGHT_GREEN);
        } else if (DateHelpers::isTimestampNDaysFromToday(*listItemEntity.getCreatedAt(), -1)) {
            return StringHelpers::colorize(
                StringHelpers::adjustStringLength(
                    "Yesterday at " + DateHelpers::formatTimestamp(*listItemEntity.getCreatedAt(), "shortTime"),
                    DATE_LENGTH),
                GREEN);
        }
        return StringHelpers::adjustStringLength(
            DateHelpers::formatTimestampToHumanDate(*listItemEntity.getCreatedAt()), DATE_LENGTH);
    } else {
        return StringHelpers::colorize(
            StringHelpers::adjustStringLength(
                "Elaps.: " +
                    DateHelpers::timestampToDuration(*listItemEntity.getCreatedAt(), *listItemEntity.getUpdatedAt()),
                DATE_LENGTH),
            GRAY);
    }
}

void
Theme::printFullLine(std::string color)
{
    if (color.empty()) {
        color = GRAY;
    }

    std::string tmp =
        StringHelpers::colorize(StringHelpers::adjustStringLengthWithString("─", consoleWidth, "─"), color);
    ioService.print(tmp);
}

void
Theme::printAList(std::vector<std::string> lines)
{
    for (const std::string& line : lines) {
        ioService.print(line);
    }
}

void
Theme::renderListStatLine(ListName& listName, time_t from, time_t to, std::string name)
{
    long created = listItemService.countCreatedBetween(listName, from, to);
    long completed = listItemService.countClosedBetween(listName, from, to);
    double percentage =
        completed > 0 ? std::floor((static_cast<double>(completed) / static_cast<double>(created)) * 10000) / 100 : 0;
    std::string percentageStr = std::to_string(percentage);
    percentageStr = percentageStr.substr(0, percentageStr.size() - 4);
    if (percentage >= 100) {
        percentageStr = StringHelpers::colorize(percentageStr, GREEN);
    } else if (percentage >= 50) {
        percentageStr = StringHelpers::colorize(percentageStr, LIGHT_YELLOW);
    } else if (percentage == 0) {
    } else {
        percentageStr = StringHelpers::colorize(percentageStr, RED);
    }

    std::string title = " ";
    title += StringHelpers::toUpper(name);
    title += ":";
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength(title, statsWhenLength));
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength(
        std::to_string(completed) + "/" + std::to_string(created), statsCreatedCompletedLength));
    ioService.printWithoutLineBreak(StringHelpers::adjustStringLength(percentageStr + "%", statsPercentageLength));
    ioService.br();
}

std::string
Theme::autoLineBreak(const std::string& value, const int& length, const int leadingSpaces)
{
    // Widths are terminal columns (an emoji or a CJK character takes 2), never bytes
    const std::string br = "\n" + StringHelpers::adjustStringLength("", leadingSpaces);
    std::string result;
    std::string currentLine;
    int currentWidth = 0;
    const auto breakLine = [&]() {
        result += currentLine + br;
        currentLine = "";
        currentWidth = 0;
    };

    for (const std::string& word : splitString(value)) {
        const int wordWidth = static_cast<int>(StringHelpers::displayWidth(word));
        if (currentWidth + wordWidth >= length) {
            if (wordWidth >= length) {
                // A word longer than the line is cut between whole characters, an emoji is never split
                for (const std::string& grapheme : StringHelpers::graphemes(word)) {
                    const int graphemeWidth = StringHelpers::graphemeWidth(grapheme);
                    if (currentWidth > 0 && currentWidth + graphemeWidth > length) {
                        breakLine();
                    }
                    currentLine += grapheme;
                    currentWidth += graphemeWidth;
                }
                // The next word is separated by a space, or starts a new line when this one is full
                if (currentWidth >= length) {
                    breakLine();
                } else {
                    currentLine += " ";
                    currentWidth++;
                }
                continue;
            }
            breakLine();
        }
        currentLine += word + " ";
        currentWidth += wordWidth + 1;
    }

    // A cut word that filled the last line exactly: no empty line after it
    if (currentLine.empty() && !result.empty()) {
        return result.substr(0, result.size() - br.size());
    }
    return result + StringHelpers::adjustStringLength(currentLine, length);
}

std::string
Theme::buildStatusCount(int statusId, const std::string& label, int count)
{
    const StatusEntity status = listItemService.status().find(statusId);
    return StringHelpers::colorize(" " + *status.getIcon() + " ", status.getColor()) + label + ": " +
           std::to_string(count) + " ";
}

std::string
Theme::priorityIcon(int priorityId)
{
    return *listItemService.priority().find(priorityId).getIcon();
}

std::string
Theme::priorityColor(int priorityId)
{
    return listItemService.priority().find(priorityId).getColor();
}

std::string
Theme::buildPriorityCounts(const ListCountSummary& summary)
{
    return StringHelpers::colorize(priorityIcon(PriorityService::CRITICAL) + " ",
                                   priorityColor(PriorityService::CRITICAL)) +
           std::to_string(summary.getPriority(PriorityService::CRITICAL)) + " " +
           StringHelpers::colorize(priorityIcon(PriorityService::MAJOR) + " ", priorityColor(PriorityService::MAJOR)) +
           std::to_string(summary.getPriority(PriorityService::MAJOR)) + " " +
           StringHelpers::colorize(priorityIcon(PriorityService::NORMAL) + " ",
                                   priorityColor(PriorityService::NORMAL)) +
           std::to_string(summary.getPriority(PriorityService::NORMAL)) + " " +
           StringHelpers::colorize(priorityIcon(PriorityService::MINOR) + " ", priorityColor(PriorityService::MINOR)) +
           std::to_string(summary.getPriority(PriorityService::MINOR)) + " " +
           StringHelpers::colorize(priorityIcon(PriorityService::OPTIONAL) + " ",
                                   priorityColor(PriorityService::OPTIONAL)) +
           std::to_string(summary.getPriority(PriorityService::OPTIONAL));
}

std::string
Theme::buildShortStatsCounts(const ListCountSummary& summary)
{
    // ongoing / ended (archived or closed) = shipped + cancelled (+ archived while open) / deleted
    std::string totalStr = std::to_string(summary.ongoing);
    int totalCharLength = 3 + static_cast<int>(totalStr.length());
    totalStr = "📈 " + totalStr;

    std::string archivedStr = std::to_string(summary.ended());
    int archivedCharLength = 6 + static_cast<int>(archivedStr.length());
    archivedStr = "   📦 " + archivedStr;

    std::string deliveredStr = std::to_string(summary.delivered);
    int deliveredCharLength = 6 + static_cast<int>(deliveredStr.length());
    deliveredStr = " / 🚀 " + deliveredStr;

    std::string cancelledStr = std::to_string(summary.cancelled);
    int cancelledCharLength = 4 + static_cast<int>(cancelledStr.length());
    cancelledStr = " ✋ " + cancelledStr;

    std::string deletedStr = std::to_string(summary.deleted);
    int deletedCharLength = 4 + static_cast<int>(deletedStr.length());
    deletedStr = " 🧹 " + deletedStr;

    std::string statusPrintCount = totalStr + archivedStr + deliveredStr + cancelledStr + deletedStr;

    return statusPrintCount;
}

std::vector<std::string>
Theme::splitString(const std::string& str)
{
    std::istringstream iss(str);
    std::vector<std::string> tokens;

    std::copy(
        std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>(), std::back_inserter(tokens));

    return tokens;
}
