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
    static const int PRIORITY_LENGTH = 5;
    // Nerd Font "file-document" icon, shown after the priority of an item that has a description
    static constexpr const char* DESCRIPTION_MARK = "\U000F0219";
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
    std::string buildId(const ListItemEntity& listItemEntity);
    std::string buildStatus(const ListItemEntity& listItemEntity);
    std::string buildPriority(const ListItemEntity& listItemEntity);
    std::string buildDesc(const ListItemEntity& listItemEntity);
    std::string buildValue(const ListItemEntity& listItemEntity, const int leftOffset);
    std::string buildDate(const ListItemEntity& listItemEntity);
    std::string buildPriorityCounts(const ListCountSummary& summary);
    // Icon and terminal color of a priority, as PriorityService defines them: the stats lines match the rows
    std::string priorityIcon(int priorityId);
    std::string priorityColor(int priorityId);
    std::string buildShortStatsCounts(const ListCountSummary& summary);
    // Widens the ID column for archived / deleted (5-char) ids; the TITLE column shrinks accordingly
    void fitIdColumn(const std::vector<ListItemEntity>& listItems);
    // Connector of the row `index`: "├─ " / "└─ " (last one) for a child shown under its parent, "" otherwise.
    // Expects the rows grouped by ListItemService::groupChildren.
    static std::string childConnectorFor(const std::vector<ListItemEntity>& listItems, size_t index);

    // "List chosen by {source}" in gray, "" when listName has no source
    static std::string buildListSource(const ListName& listName);
    // "  · {source}" in gray, to put after the list name; "" when listName has no source
    static std::string buildListSourceSuffix(const ListName& listName);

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
    int statsWhenLength = 0;
    int statsCreatedCompletedLength = 0;
    int statsPercentageLength = 0;

    void renderListStatLine(ListName& listName, time_t from, time_t to, std::string name);
    static std::string autoLineBreak(const std::string& value, const int& length, const int leadingSpaces = 0);

  private:
    static std::vector<std::string> splitString(const std::string& str);
};

#endif // TODOOS_THEME_H
