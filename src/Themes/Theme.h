#ifndef TODOOS_THEME_H
#define TODOOS_THEME_H

#include <iterator>
#include <sstream>
#include <utility>
#include <vector>

#include "../Helpers/DateHelpers.h"
#include "../Helpers/StringHelpers.h"
#include "../IOService/IOService.h"
#include "../List/ListCountSummary.h"
#include "../List/ListItemService.h"
#include "../List/ListName.h"
#include "../List/ListService.h"

class Theme
{
  public:
    static const int PRIORITY_LENGTH = 4;
    // Column before the status: "    12 ln <mark>  " for an item that has a description, blank otherwise
    static const int DESCRIPTION_LENGTH = 13;
    // Narrow terminals: "  <mark> " at the end of the first line of a described item
    static const int NARROW_DESCRIPTION_LENGTH = 4;
    // Default description icon, shown by any font; `descriptionIcon` in the config replaces it (e.g. a Nerd Font icon)
    static constexpr const char* DESCRIPTION_MARK = "✎";
    // Cells of the line count, right-aligned before the description icon (the longest, "+99k ln", fills them)
    static constexpr int LINE_COUNT_LENGTH = 7;
    // Above this row length, rows show the status and date columns and the "12 ln <mark>" column
    static const int WIDE_BREAKPOINT = 120;
    // Wide rows keep their last column free
    static const int WIDE_ROW_MARGIN = 1;
    static bool isWide(int consoleRowMaxLength) { return consoleRowMaxLength > WIDE_BREAKPOINT; }
    // Title column width for a row of `consoleRowMaxLength` columns: what the other columns leave
    static int titleWidth(int consoleRowMaxLength);
    Theme(IOService& ioService,
          ListService& listService,
          ListItemService& listItemService,
          int consoleWidth,
          int consoleRowLength)
      : ioService(ioService)
      , listService(listService)
      , listItemService(listItemService)
      , consoleWidth(consoleWidth)
      , consoleRowLength(consoleRowLength) {};

    // Concrete — identical across themes
    void print(ListName& listName, std::vector<ListItemEntity> listItems, bool showListName, bool showTitle);
    void printMultipleList(std::vector<ListName>& listNames, std::vector<ListItemEntity>& listItems);
    void printAList(std::vector<std::string> lines);
    void printFullLine(std::string color = GRAY);
    // The separator under the column titles: "┌───…", the type line starts from it
    void printListSeparator();
    // Words in lines of `length` columns at most (a trailing space after the last word of each). A word is never
    // split, unless it is longer than a line: it is then cut between whole characters.
    static std::vector<std::string> autoLineBreak(const std::vector<std::string>& words, int length);
    // Type line: its own column before the ids, "│" for an untyped item and a heavy "┃" in the type color for
    // a typed one (gray once closed). It runs along the wrapped lines of the title.
    static const int TYPE_LINE_LENGTH = 1;
    // "│ No items found.": the row of an empty list
    std::string buildEmptyRow() const;
    std::string buildTypeLine(const ListItemEntity& listItemEntity) const;
    // "· Feature" (the name of the type) put after the title, "" for the default type
    std::string typeTag(const ListItemEntity& listItemEntity) const;
    // The tag in the type color (gray for a closed item), italic
    std::string buildTypeTag(const ListItemEntity& listItemEntity) const;
    std::string buildId(const ListItemEntity& listItemEntity);
    std::string buildStatus(const ListItemEntity& listItemEntity);
    std::string buildPriority(const ListItemEntity& listItemEntity);
    std::string buildDesc(const ListItemEntity& listItemEntity);
    std::string buildValue(const ListItemEntity& listItemEntity, const int leftOffset);
    std::string buildDescriptionMark(const ListItemEntity& listItemEntity);
    // Line count of a description, at most 7 cells: "42 ln", "1k ln" (1,000-9,999), "99k ln", "+99k ln" (100,000+)
    static std::string formatLineCount(int lines);
    // Color of the title text (and of the description mark): the status color
    std::string titleColor(const ListItemEntity& listItemEntity);
    // The title, then the description mark and rightColumns (status, date): on the first line of a wrapped title
    std::string buildValueWithDescription(const ListItemEntity& listItemEntity,
                                          const int leftOffset,
                                          const std::string& rightColumns = "");
    std::string buildDate(const ListItemEntity& listItemEntity);
    std::string buildPriorityCounts(const ListCountSummary& summary);
    // Icon and terminal color of a priority, as PriorityService defines them: the stats lines match the rows
    std::string priorityIcon(int priorityId);
    std::string priorityColor(int priorityId);
    // " <status icon> Label: count ", the icon in the status color, as in the list rows
    std::string buildStatusCount(int statusId, const std::string& label, int count);
    std::string buildShortStatsCounts(const ListCountSummary& summary);
    // Widens the ID column for archived / deleted (5-char) ids; the TITLE column shrinks accordingly
    void fitIdColumn(const std::vector<ListItemEntity>& listItems);
    // No description column when none of the rows has a description: the title keeps its full width
    void fitDescriptionColumn(const std::vector<ListItemEntity>& listItems);
    // Icon of the description mark (any width: its column follows)
    void setDescriptionMark(const std::string& icon);
    // Connector of the row `index`: "├─ " / "└─ " (last one) for a child shown under its parent, "" otherwise.
    // Expects the rows grouped by ListItemService::groupChildren.
    static std::string childConnectorFor(const std::vector<ListItemEntity>& listItems, size_t index);

    // "List chosen by {source}" in gray, "" when listName has no source
    static std::string buildListSource(const ListName& listName);
    // What the rows are filtered by (show -p / -s / -T / -x / -d), "" for none: shown in the list title
    void setFilter(const std::string& filter);
    // "  · filter: {filter} · {source}" in gray, after the list name: the filter first, then what chose the list;
    // "" when there is neither
    std::string buildListTitleSuffix(const ListName& listName) const;

    // Pure virtual — theme-specific
    virtual void printListTitle(ListName& listName) = 0;
    virtual void printMultipleListTitles(std::vector<ListName>& listNames) = 0;
    virtual void printATitle(std::string titleLine1, std::string titleLine2) = 0;
    virtual void printStats(ListName& listName) = 0;
    virtual std::string printListRow(const ListItemEntity& listItemEntity, bool printListNameInLine) = 0;
    virtual std::string printListTitleRow() = 0;

    virtual ~Theme() = default;

  protected:
    IOService& ioService;
    ListService& listService;
    ListItemService& listItemService;

    static const int ID_LENGTH = 6;
    static const int STATUS_LENGTH = 20;
    static const int DATE_LENGTH = 25;
    static const int LISTNAME_LENGTH = 12;

    int consoleWidth;
    int consoleRowLength;
    int idColumnLength = ID_LENGTH;
    // Connector of the row being printed, set by print / printMultipleList for buildValue
    std::string childConnector;
    static const int CHILD_CONNECTOR_LENGTH = 3;
    int idColumnExtraLength() const { return idColumnLength - ID_LENGTH; }
    // Description mark: "    12 ln <mark>  " column on wide terminals, "  <mark> " at the end of the first line
    // otherwise. descriptionColumnLength is 0 when no row has a description
    bool wideDescription = false;
    std::string descriptionMark = DESCRIPTION_MARK;
    std::string filter;
    int descriptionColumnLength = NARROW_DESCRIPTION_LENGTH;
    int shownDescriptionColumnLength() const;
    int statsWhenLength = 0;
    int statsCreatedCompletedLength = 0;
    int statsPercentageLength = 0;

    void renderListStatLine(ListName& listName, time_t from, time_t to, std::string name);

  private:
    static std::vector<std::string> splitString(const std::string& str);
};

#endif // TODOOS_THEME_H
