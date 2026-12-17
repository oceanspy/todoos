#include "../../Command/Command.h"
#include "../../Config/ConfigService.h"
#include "../../Events/EventBus.h"
#include "../../FileDataStorageRepositories/ConfigRepository.h"
#include "../../FileDataStorageRepositories/DescriptionRepository.h"
#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../FileDataStorageRepositories/ListRepository.h"
#include "../../Helpers/StringHelpers.h"
#include "../../Helpers/TerminalStyle.h"
#include "../../List/CurrentList.h"
#include "../../List/ListCountSummary.h"
#include "../../List/ListItemService.h"
#include "../../List/ListItems/ListItemEntity.h"
#include "../../List/ListItems/PriorityService.h"
#include "../../List/ListItems/StatusService.h"
#include "../../List/ListService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../../Themes/Presets/Default.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <regex>
#include <sstream>

static ListItemEntity
buildOpenItem(const std::string& id,
              const std::string& value,
              const std::string& priority,
              const std::string& status,
              ListName& listName,
              time_t createdAt = 1704067200,
              time_t dueAt = 0)
{
    PriorityService priorityService;
    StatusService statusService;
    PriorityEntity priorityEntity = priorityService.getPriorityFromName(priority);
    StatusEntity statusEntity = statusService.getStatusFromName(status);
    return ListItemEntity::set(id, value, priorityEntity, statusEntity, dueAt, 0, createdAt, createdAt, listName);
}

static ListItemEntity
buildClosedItem(const std::string& id,
                const std::string& value,
                ListName& listName,
                time_t createdAt = 1704067200,
                time_t updatedAt = 1704844800)
{
    PriorityService priorityService;
    StatusService statusService;
    PriorityEntity priorityEntity = priorityService.getPriorityFromName("normal");
    StatusEntity statusEntity = statusService.getStatusFromName("completed");
    return ListItemEntity::set(id, value, priorityEntity, statusEntity, 0, updatedAt, createdAt, updatedAt, listName);
}

// Default theme that prints a row as a child row, with the connector print() would give it
class ChildRowTheme : public Default
{
  public:
    using Default::Default;
    std::string childRow(const ListItemEntity& item, const std::string& connector)
    {
        childConnector = connector;
        std::string row = printListRow(item, true);
        childConnector = "";
        return row;
    }
};

// Column (in characters) of the first character that is neither a space nor the `│` connector
static long
textColumn(const std::string& line)
{
    long column = 0;
    for (size_t i = 0; i < line.size(); i++) {
        if ((static_cast<unsigned char>(line[i]) & 0xC0) == 0x80) {
            continue;
        }
        if (line[i] != ' ' && line.compare(i, std::string("│").size(), "│") != 0) {
            return column;
        }
        column++;
    }
    return -1;
}

// Visible lines of a rendered row (color codes removed)
static std::vector<std::string>
visibleLines(const std::string& row)
{
    static const std::regex colorCodes("\033\\[[0-9;]*m");
    std::vector<std::string> lines;
    std::stringstream stream(std::regex_replace(row, colorCodes, ""));
    for (std::string line; std::getline(stream, line);) {
        lines.push_back(line);
    }
    return lines;
}

// Column (in characters, not bytes) of `text` in a UTF-8 line
static long
columnOf(const std::string& line, const std::string& text)
{
    size_t at = line.find(text);
    if (at == std::string::npos) {
        return -1;
    }
    long column = 0;
    for (size_t i = 0; i < at; i++) {
        if ((static_cast<unsigned char>(line[i]) & 0xC0) != 0x80) {
            column++;
        }
    }
    return column;
}

TEST_CASE("Theme non-virtual functions", "[ThemeAbstract]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_ThemeAbstractTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    Command command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);

    PriorityService priorityService;
    StatusService statusService;
    ListItemRepository listItemRepository(
        configService, fileDataStorageServicePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    std::unique_ptr<DataSerializerInterface> jsonFileDataStorageServicePtr =
        std::make_unique<JsonSerializer>(ioService);
    ListRepository listRepository(configService, jsonFileDataStorageServicePtr.get());
    EventBus bus;
    ListService listService(ioService, configService, listRepository, bus);

    ListName listName = CurrentList(configService).determine(command);

    Default theme(ioService, listService, listItemService, 140, 140);

    // ---- parent / child rows ------------------------------------------------------

    SECTION("groupChildren puts children right after their parent; children of a hidden parent stay top-level")
    {
        ListName otherList = listService.createListName("tempList2Name");
        ListItemEntity parent = buildOpenItem("pppp", "parent", "normal", "queued", listName);
        ListItemEntity child1 = buildOpenItem("c111", "child 1", "normal", "queued", listName);
        ListItemEntity child2 = buildOpenItem("c222", "child 2", "optional", "queued", listName);
        ListItemEntity other = buildOpenItem("oooo", "other", "minor", "queued", listName);
        ListItemEntity orphan = buildOpenItem("c333", "orphan", "optional", "queued", listName);
        // same parent id, but in another list: not a child of pppp here
        ListItemEntity otherListItem = buildOpenItem("c444", "other list", "optional", "queued", otherList);
        child1.setParentId("pppp");
        child2.setParentId("pppp");
        orphan.setParentId("gone");
        otherListItem.setParentId("pppp");

        std::vector<ListItemEntity> rows = { child1, other, parent, orphan, otherListItem, child2 };
        ListItemService::groupChildren(rows);

        std::vector<std::string> ids;
        for (const ListItemEntity& row : rows) {
            ids.push_back(*row.getId());
        }
        REQUIRE(ids == std::vector<std::string>{ "oooo", "pppp", "c111", "c222", "c333", "c444" });

        REQUIRE(Theme::childConnectorFor(rows, 0).empty());
        REQUIRE(Theme::childConnectorFor(rows, 1).empty());
        REQUIRE(Theme::childConnectorFor(rows, 2) == "├─ ");
        REQUIRE(Theme::childConnectorFor(rows, 3) == "└─ ");
        REQUIRE(Theme::childConnectorFor(rows, 4).empty());
        REQUIRE(Theme::childConnectorFor(rows, 5).empty());
    }

    SECTION("a child of a child is shown top-level (one level only)")
    {
        ListItemEntity parent = buildOpenItem("pppp", "parent", "normal", "queued", listName);
        ListItemEntity child = buildOpenItem("c111", "child", "normal", "queued", listName);
        ListItemEntity grandChild = buildOpenItem("c222", "grand child", "normal", "queued", listName);
        child.setParentId("pppp");
        grandChild.setParentId("c111");

        std::vector<ListItemEntity> rows = { grandChild, child, parent };
        ListItemService::groupChildren(rows);
        REQUIRE(rows.size() == 3);
        REQUIRE(*rows[0].getId() == "c222");
        REQUIRE(Theme::childConnectorFor(rows, 0).empty());
        REQUIRE(Theme::childConnectorFor(rows, 2) == "└─ ");
        REQUIRE_NOTHROW(theme.print(listName, rows, false, true));
    }

    // ---- buildId ----------------------------------------------------------------

    SECTION("fitIdColumn — 5-char ids widen the ID column, TITLE shrinks so the line keeps its length")
    {
        ListName archiveName = ListName::createVariant(listName, "archive");
        ListItemEntity activeItem = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        ListItemEntity archivedItem = buildOpenItem("aaaaq", "test value", "normal", "queued", archiveName);

        theme.fitIdColumn({ activeItem });
        std::string activeHeader = theme.printListTitleRow();
        std::string activeRow = theme.printListRow(activeItem, true);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(theme.buildId(activeItem))) == 6);

        theme.fitIdColumn({ archivedItem });
        std::string archivedHeader = theme.printListTitleRow();
        std::string archivedRow = theme.printListRow(archivedItem, true);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(theme.buildId(archivedItem))) == 7);
        REQUIRE(theme.buildId(archivedItem).find("aaaaq") != std::string::npos);

        REQUIRE(StringHelpers::countCharsWithoutBashCodes(archivedHeader) ==
                StringHelpers::countCharsWithoutBashCodes(activeHeader));
        REQUIRE(StringHelpers::countCharsWithoutBashCodes(archivedRow) ==
                StringHelpers::countCharsWithoutBashCodes(activeRow));
        // TITLE column starts one char further right
        REQUIRE(archivedHeader.find("TITLE") == activeHeader.find("TITLE") + 1);
    }

    // ---- type line and tag ------------------------------------------------------

    SECTION("type line — its own column before the ids: gray │ for an untyped item, heavy ┃ in the type color")
    {
        ListItemEntity untyped = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        ListItemEntity feature = buildOpenItem("bbbb", "test value", "normal", "queued", listName);
        feature.setTypeSlug("feature");
        theme.fitIdColumn({ untyped, feature });

        REQUIRE(theme.buildTypeLine(untyped) == StringHelpers::colorize("│", GRAY));
        REQUIRE(theme.buildTypeLine(feature) == StringHelpers::colorize("┃", LIGHT_BLUE));
        // The id column is left as it is, the row starts with the type line
        REQUIRE(theme.buildId(untyped).rfind(" aaaa", 0) == 0);
        REQUIRE(theme.printListRow(untyped, true).rfind(StringHelpers::colorize("│", GRAY) + " aaaa", 0) == 0);
        REQUIRE(theme.printListRow(feature, true).rfind(StringHelpers::colorize("┃", LIGHT_BLUE) + " bbbb", 0) == 0);
        REQUIRE(theme.printListTitleRow().rfind("  ID", 0) == 0);
        // Typed or not, rows have the same length
        REQUIRE(StringHelpers::countCharsWithoutBashCodes(theme.printListRow(untyped, true)) ==
                StringHelpers::countCharsWithoutBashCodes(theme.printListRow(feature, true)));
    }

    SECTION("type tag — \"· {name}\" right after the title, italic, in the type color")
    {
        ListItemEntity bug = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        bug.setTypeSlug("bug");
        theme.fitIdColumn({ bug });
        const std::string value = theme.buildValue(bug, 0);
        REQUIRE(value.find(StringHelpers::colorize(StringHelpers::colorize("· Bug", RED), ITALIC)) !=
                std::string::npos);
        REQUIRE(StringHelpers::stripBashCodes(value).rfind("test value · Bug ", 0) == 0);
    }

    SECTION("removed type — still shown in its color; unknown type — its slug, in gray")
    {
        listItemService.type().add("spike", "light-cyan");
        listItemService.type().remove("spike");
        ListItemEntity spike = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        spike.setTypeSlug("spike");
        ListItemEntity unknown = buildOpenItem("bbbb", "test value", "normal", "queued", listName);
        unknown.setTypeSlug("legacy");
        theme.fitIdColumn({ spike, unknown });

        REQUIRE(theme.buildTypeLine(spike) == StringHelpers::colorize("┃", LIGHT_CYAN));
        REQUIRE(theme.buildValue(spike, 0).find(StringHelpers::colorize(StringHelpers::colorize("· Spike", LIGHT_CYAN),
                                                                        ITALIC)) != std::string::npos);
        REQUIRE(theme.buildTypeLine(unknown) == StringHelpers::colorize("┃", GRAY));
        REQUIRE(theme.buildValue(unknown, 0)
                    .find(StringHelpers::colorize(StringHelpers::colorize("· legacy", GRAY), ITALIC)) !=
                std::string::npos);
    }

    SECTION("empty list — the type line runs down to \"No items found.\"")
    {
        REQUIRE(theme.buildEmptyRow() == StringHelpers::colorize("│", GRAY) + " No items found.");
    }

    SECTION("closed typed item — heavy line and tag in gray")
    {
        ListItemEntity done = buildClosedItem("aaaa", "test value", listName);
        done.setTypeSlug("feature");
        theme.fitIdColumn({ done });
        REQUIRE(theme.buildTypeLine(done) == StringHelpers::colorize("┃", GRAY));
        REQUIRE(theme.buildValue(done, 0).find(
                    StringHelpers::colorize(StringHelpers::colorize("· Feature", GRAY), ITALIC)) != std::string::npos);
    }

    SECTION("type tag — wrapped with the title, never split, the line runs along the wrapped lines")
    {
        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        // Every title length: the tag always ends up whole, on the last line
        for (int words = 1; words <= 30; words++) {
            std::string title;
            for (int i = 0; i < words; i++) {
                title += "word" + std::to_string(i) + " ";
            }
            ListItemEntity item = buildOpenItem("aaaa", title, "normal", "queued", listName);
            item.setTypeSlug("feature");
            narrowTheme.fitIdColumn({ item });
            const std::string plain = StringHelpers::stripBashCodes(narrowTheme.buildValue(item, 0));
            const std::string lastLine = plain.substr(plain.rfind('\n') == std::string::npos ? 0 : plain.rfind('\n'));
            REQUIRE(lastLine.find("· Feature") != std::string::npos);
            REQUIRE(plain.find("· Feature") == plain.rfind("· Feature"));
            // Wrapped lines start with the heavy line of the item
            size_t lineBreak = plain.find('\n');
            while (lineBreak != std::string::npos) {
                REQUIRE(plain.compare(lineBreak + 1, std::string("┃").size(), "┃") == 0);
                lineBreak = plain.find('\n', lineBreak + 1);
            }
        }
    }

    // ---- autoLineBreak ------------------------------------------------------------

    SECTION("autoLineBreak — words fill lines of at most `length` columns, a trailing space after each")
    {
        REQUIRE(Theme::autoLineBreak({ "aa", "bb", "cc" }, 6) == std::vector<std::string>{ "aa bb ", "cc " });
        REQUIRE(Theme::autoLineBreak({ "aa", "bb" }, 20) == std::vector<std::string>{ "aa bb " });
    }

    SECTION("autoLineBreak — a word with a space (the type tag) is never split")
    {
        REQUIRE(Theme::autoLineBreak({ "title", "· Feature" }, 12) ==
                std::vector<std::string>{ "title ", "· Feature " });
    }

    SECTION("autoLineBreak — no words: one empty line")
    {
        REQUIRE(Theme::autoLineBreak({}, 10) == std::vector<std::string>{ "" });
    }

    SECTION("autoLineBreak — a word longer than the line is cut, no empty line after it")
    {
        REQUIRE(Theme::autoLineBreak({ "abcdefgh" }, 4) == std::vector<std::string>{ "abcd", "efgh" });
        REQUIRE(Theme::autoLineBreak({ "abcdef", "gh" }, 4) == std::vector<std::string>{ "abcd", "ef ", "gh " });
    }

    SECTION("autoLineBreak — widths are columns: an emoji takes 2 and is never cut")
    {
        REQUIRE(Theme::autoLineBreak({ "a😀b😀" }, 3) == std::vector<std::string>{ "a😀", "b😀" });
    }

    SECTION("buildListSource — empty without a source, grayed \"List chosen by\" with one")
    {
        REQUIRE(Theme::buildListSource(ListName("work", "default")).empty());
        REQUIRE(Theme::buildListSource(ListName("work", "default", "rule \xC2\xB7 dir: ~/work")) ==
                StringHelpers::colorize("List chosen by rule \xC2\xB7 dir: ~/work", GRAY));
    }

    SECTION("buildListTitleSuffix — grayed after the name: the filter, then what chose the list")
    {
        const ListName plain("work", "default");
        const ListName ruled("work", "default", "rule \xC2\xB7 dir: ~/work");
        REQUIRE(theme.buildListTitleSuffix(plain).empty());
        REQUIRE(theme.buildListTitleSuffix(ruled) ==
                "  " + StringHelpers::colorize("\xC2\xB7 rule \xC2\xB7 dir: ~/work", GRAY));

        theme.setFilter("type bug");
        REQUIRE(theme.buildListTitleSuffix(plain) == "  " + StringHelpers::colorize("\xC2\xB7 filter: type bug", GRAY));
        REQUIRE(theme.buildListTitleSuffix(ruled) ==
                "  " + StringHelpers::colorize("\xC2\xB7 filter: type bug \xC2\xB7 rule \xC2\xB7 dir: ~/work", GRAY));
    }

    SECTION("buildId — open item contains the ID")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        std::string result = theme.buildId(item);

        REQUIRE(result.find("aaaa") != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 6);
    }

    SECTION("buildId — closed item is grayed out")
    {
        ListItemEntity item = buildClosedItem("bbbb", "test value", listName);
        std::string result = theme.buildId(item);

        REQUIRE(result.find("bbbb") != std::string::npos);
        REQUIRE(result.find(GRAY) != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 6);
    }

    // ---- buildPriority ----------------------------------------------------------

    SECTION("buildPriority — open item uses priority color, not gray")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        std::string result = theme.buildPriority(item);

        REQUIRE(result.find(GRAY) == std::string::npos);
        REQUIRE(result.find(Theme::DESCRIPTION_MARK) == std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == Theme::PRIORITY_LENGTH);
    }

    SECTION("buildPriority — described item shows the hollow variant of its priority icon")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        item.setHasDescription(true);
        std::string result = theme.buildPriority(item);

        REQUIRE(result.find("◇") != std::string::npos);
        REQUIRE(result.find("◆") == std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == Theme::PRIORITY_LENGTH);
    }

    // ---- titleColor -------------------------------------------------------------

    SECTION("titleColor — the text color for every priority (no gray: unreadable on light themes)")
    {
        for (const std::string priority : { "optional", "minor", "normal", "major", "critical" }) {
            REQUIRE(theme.titleColor(buildOpenItem("aaaa", "v", priority, "queued", listName)) == WHITE);
        }
    }

    SECTION("titleColor — the status color; closed rows stay gray")
    {
        REQUIRE(theme.titleColor(buildOpenItem("aaaa", "v", "minor", "started", listName)) == LIGHT_YELLOW);
        REQUIRE(theme.titleColor(buildOpenItem("aaaa", "v", "optional", "blocked", listName)) == MAGENTA);
        REQUIRE(theme.titleColor(buildClosedItem("aaaa", "v", listName)) == GRAY);
    }

    SECTION("buildValue — the title text uses titleColor")
    {
        ListItemEntity low = buildOpenItem("aaaa", "low task", "minor", "queued", listName);
        ListItemEntity high = buildOpenItem("bbbb", "high task", "major", "queued", listName);
        REQUIRE(theme.buildValue(low, 0).find(std::string(WHITE) + "low task") != std::string::npos);
        REQUIRE(theme.buildValue(high, 0).find(std::string(WHITE) + "high task") != std::string::npos);
    }

    // ---- buildDescriptionMark ---------------------------------------------------

    SECTION("buildDescriptionMark — blank column when the item has no description")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        std::string result = theme.buildDescriptionMark(item);

        REQUIRE(result == std::string(Theme::DESCRIPTION_LENGTH, ' '));
    }

    SECTION("buildDescriptionMark — '<n>ln <mark>' in the title color after a gap")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        item.setHasDescription(true);
        std::string result = theme.buildDescriptionMark(item);

        REQUIRE(result.starts_with("     " + theme.titleColor(item) + "0 ln " + Theme::DESCRIPTION_MARK));
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == Theme::DESCRIPTION_LENGTH);
    }

    SECTION("buildDescriptionMark — follows the status color, like the title (started: light yellow)")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "started", listName);
        item.setHasDescription(true);
        std::string result = theme.buildDescriptionMark(item);

        REQUIRE(result.find(std::string(LIGHT_YELLOW) + "0 ln " + Theme::DESCRIPTION_MARK) != std::string::npos);
    }

    SECTION("formatLineCount — nln, then 1k-9k, 10k-99k, +99k; never wider than 7 cells")
    {
        REQUIRE(Theme::formatLineCount(0) == "0 ln");
        REQUIRE(Theme::formatLineCount(42) == "42 ln");
        REQUIRE(Theme::formatLineCount(999) == "999 ln");
        REQUIRE(Theme::formatLineCount(1000) == "1k ln");
        REQUIRE(Theme::formatLineCount(9999) == "9k ln");
        REQUIRE(Theme::formatLineCount(10000) == "10k ln");
        REQUIRE(Theme::formatLineCount(99999) == "99k ln");
        REQUIRE(Theme::formatLineCount(100000) == "+99k ln");
        for (const int lines : { 0, 999, 9999, 99999, 100000, 5000000 }) {
            REQUIRE(StringHelpers::displayWidth(Theme::formatLineCount(lines)) <= 7);
        }
    }

    SECTION("buildDescriptionMark — shows the description line count; the column keeps its width")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "major", "queued", listName);
        item.setHasDescription(true);
        for (const int lines : { 3, 128, 100000 }) {
            item.setDescriptionLines(lines);
            const std::string result = theme.buildDescriptionMark(item);
            // Right-aligned before the icon: "      3 ln <mark>", "    128 ln <mark>", "  +99k ln <mark>"
            const std::string count = Theme::formatLineCount(lines);
            const std::string padding(2 + Theme::LINE_COUNT_LENGTH - count.size(), ' ');
            REQUIRE(StringHelpers::stripBashCodes(result) ==
                    padding + count + " " + Theme::DESCRIPTION_MARK + "  "); // 2 cells before the status
            REQUIRE(static_cast<int>(StringHelpers::displayWidth(result)) == Theme::DESCRIPTION_LENGTH);
        }
    }

    SECTION("buildDescriptionMark — takes the title style: italic when triaged, struck through when cancelled")
    {
        ListItemEntity triaged = buildOpenItem("aaaa", "test value", "major", "triaged", listName);
        triaged.setHasDescription(true);
        std::string triagedMark = theme.buildDescriptionMark(triaged);
        REQUIRE(triagedMark.find(std::string(ITALIC) + theme.titleColor(triaged) + "0 ln " + Theme::DESCRIPTION_MARK) !=
                std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::displayWidth(triagedMark)) == Theme::DESCRIPTION_LENGTH);

        ListItemEntity cancelled = buildOpenItem("bbbb", "test value", "major", "cancelled", listName);
        cancelled.setHasDescription(true);
        REQUIRE(theme.buildDescriptionMark(cancelled).find(std::string(STRIKETHROUGH)) != std::string::npos);
        // The strikethrough starts at the count, not on the padding before it
        REQUIRE(theme.buildDescriptionMark(cancelled).starts_with("     " + std::string(STRIKETHROUGH)));

        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        REQUIRE(narrowTheme.buildDescriptionMark(triaged).find(std::string(ITALIC)) != std::string::npos);
    }

    SECTION("buildDescriptionMark — gray label for a described closed item")
    {
        ListItemEntity item = buildClosedItem("bbbb", "test value", listName);
        item.setHasDescription(true);
        std::string result = theme.buildDescriptionMark(item);

        REQUIRE(result.find(std::string(GRAY) + "0 ln " + Theme::DESCRIPTION_MARK) != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == Theme::DESCRIPTION_LENGTH);
    }

    SECTION("buildDescriptionMark — narrow terminal: just the icon, nothing without a description")
    {
        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "queued", listName);
        REQUIRE(narrowTheme.buildDescriptionMark(item).empty());

        item.setHasDescription(true);
        std::string result = narrowTheme.buildDescriptionMark(item);
        REQUIRE(result == "  " + narrowTheme.titleColor(item) + Theme::DESCRIPTION_MARK + RESET_STYLE + " ");
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) ==
                Theme::NARROW_DESCRIPTION_LENGTH);
        REQUIRE(narrowTheme.buildPriority(item).find("◇") != std::string::npos);
    }

    // ---- buildValueWithDescription ----------------------------------------------

    SECTION("buildValueWithDescription — narrow, wrapped title: the mark ends the first line, aligned")
    {
        Default narrowTheme(ioService, listService, listItemService, 60, 60);
        ListItemEntity item =
            buildOpenItem("aaaa",
                          "a title long enough to wrap over several lines in a narrow terminal for sure",
                          "normal",
                          "queued",
                          listName);
        item.setHasDescription(true);
        std::string result = narrowTheme.buildValueWithDescription(item, 0);

        const size_t firstLineEnd = result.find('\n');
        REQUIRE(firstLineEnd != std::string::npos);
        const std::string firstLine = result.substr(0, firstLineEnd);
        REQUIRE(firstLine.find(Theme::DESCRIPTION_MARK) != std::string::npos);
        REQUIRE(result.substr(firstLineEnd).find(Theme::DESCRIPTION_MARK) == std::string::npos);

        // Same width as a one-line described title: the marks line up from row to row
        ListItemEntity shortItem = buildOpenItem("bbbb", "short", "normal", "queued", listName);
        shortItem.setHasDescription(true);
        REQUIRE(StringHelpers::countCharsWithoutBashCodes(firstLine) ==
                StringHelpers::countCharsWithoutBashCodes(narrowTheme.buildValueWithDescription(shortItem, 0)));
    }

    SECTION("buildValueWithDescription — wide, wrapped title: the label and right columns end the first line")
    {
        ListItemEntity item = buildOpenItem(
            "aaaa",
            "a title long enough to wrap over several lines even in a wide terminal, with quite a lot of extra words",
            "normal",
            "queued",
            listName);
        item.setHasDescription(true);
        std::string result = theme.buildValueWithDescription(item, 0, "|columns|");

        const size_t firstLineEnd = result.find('\n');
        REQUIRE(firstLineEnd != std::string::npos);
        const std::string firstLine = result.substr(0, firstLineEnd);
        REQUIRE(firstLine.find(Theme::DESCRIPTION_MARK) != std::string::npos);
        REQUIRE(firstLine.ends_with("|columns|"));
        REQUIRE(result.substr(firstLineEnd).find(Theme::DESCRIPTION_MARK) == std::string::npos);
        REQUIRE(result.substr(firstLineEnd).find("|columns|") == std::string::npos);
        // Nothing follows the last line: no trailing padding
        REQUIRE_FALSE(result.ends_with(" "));
    }

    // ---- buildStatus ------------------------------------------------------------

    SECTION("buildStatus — padded to STATUS_LENGTH")
    {
        ListItemEntity item = buildOpenItem("aaaa", "test value", "normal", "started", listName);
        std::string result = theme.buildStatus(item);

        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 20);
    }

    // ---- buildValue -------------------------------------------------------------

    SECTION("buildValue — value text present in output")
    {
        ListItemEntity item = buildOpenItem("aaaa", "my task title", "normal", "queued", listName);
        std::string result = theme.buildValue(item, 0);

        REQUIRE(result.find("my task title") != std::string::npos);
    }

    SECTION("buildValue — long text wraps with newline")
    {
        std::string longValue = "";
        for (int i = 0; i < 20; i++) {
            longValue += "word" + std::to_string(i) + " ";
        }
        ListItemEntity item = buildOpenItem("aaaa", longValue, "normal", "queued", listName);
        std::string result = theme.buildValue(item, 0);

        REQUIRE(result.find('\n') != std::string::npos);
    }

    // ---- buildDate --------------------------------------------------------------

    SECTION("buildDate — closed item shows elapsed duration")
    {
        ListItemEntity item = buildClosedItem("bbbb", "test", listName, 1704067200, 1704844800);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Elaps.:") != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 25);
    }

    SECTION("buildDate — open item with old created date shows human date")
    {
        // created 2024-01-01 — not today, not yesterday
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Today") == std::string::npos);
        REQUIRE(result.find("Yesterday") == std::string::npos);
        REQUIRE(result.find("Elaps.:") == std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 25);
    }

    SECTION("buildDate — open item with due date far in future shows deadline")
    {
        time_t futureDue = time(nullptr) + 60 * 60 * 24 * 30; // 30 days from now
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200, futureDue);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
    }

    SECTION("buildDate — open item with overdue due date shows red background")
    {
        time_t overdue = time(nullptr) - 60 * 60 * 24; // 1 day ago
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200, overdue);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
        REQUIRE(result.find(BG_RED) != std::string::npos);
    }

    SECTION("buildDate — open item due in 2 days shows LIGHT_RED deadline")
    {
        time_t due2Days = time(nullptr) + 60 * 60 * 24 * 2;
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200, due2Days);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
        REQUIRE(result.find(LIGHT_RED) != std::string::npos);
    }

    SECTION("buildDate — open item due in 5 days shows LIGHT_YELLOW deadline")
    {
        time_t due5Days = time(nullptr) + 60 * 60 * 24 * 5;
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200, due5Days);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
        REQUIRE(result.find(LIGHT_YELLOW) != std::string::npos);
    }

    SECTION("buildDate — open item due in 11 days shows GREEN deadline")
    {
        time_t due11Days = time(nullptr) + 60 * 60 * 24 * 11;
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, 1704067200, due11Days);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
        REQUIRE(result.find(GREEN) != std::string::npos);
    }

    SECTION("buildDate — open item created today shows 'Today at'")
    {
        time_t todayTs = time(nullptr) - 1800; // 30 minutes ago
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, todayTs);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Today") != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 25);
    }

    SECTION("buildDate — open item created yesterday shows 'Yesterday at'")
    {
        time_t yesterdayTs = time(nullptr) - 90000; // 25 hours ago
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "queued", listName, yesterdayTs);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Yesterday") != std::string::npos);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(result)) == 25);
    }

    SECTION("buildDate — passive status with near-overdue due date uses status color not BG_RED")
    {
        // "paused" is passive — overrides time-based coloring regardless of urgency
        time_t overdue = time(nullptr) - 60 * 60 * 24;
        ListItemEntity item = buildOpenItem("aaaa", "test", "normal", "paused", listName, 1704067200, overdue);
        std::string result = theme.buildDate(item);

        REQUIRE(result.find("Deadl.:") != std::string::npos);
        REQUIRE(result.find(BG_RED) == std::string::npos);
    }

    SECTION("buildStatus — different statuses produce different output")
    {
        ListItemEntity todoItem = buildOpenItem("aaaa", "test", "normal", "queued", listName);
        ListItemEntity startedItem = buildOpenItem("aaaa", "test", "normal", "started", listName);
        ListItemEntity reviewItem = buildOpenItem("aaaa", "test", "normal", "triaged", listName);

        REQUIRE(theme.buildStatus(todoItem) != theme.buildStatus(startedItem));
        REQUIRE(theme.buildStatus(todoItem) != theme.buildStatus(reviewItem));
        REQUIRE(theme.buildStatus(startedItem) != theme.buildStatus(reviewItem));
    }

    SECTION("buildStatus — closed item has same length as open item")
    {
        ListItemEntity openItem = buildOpenItem("aaaa", "test", "normal", "queued", listName);
        ListItemEntity closedItem = buildClosedItem("aaaa", "test", listName);

        REQUIRE(StringHelpers::countCharsWithoutBashCodes(theme.buildStatus(openItem)) ==
                StringHelpers::countCharsWithoutBashCodes(theme.buildStatus(closedItem)));
    }

    // ---- buildValue (additional) ------------------------------------------------

    SECTION("buildValue — closed item has different styling than open item")
    {
        ListItemEntity openItem = buildOpenItem("aaaa", "same text", "normal", "queued", listName);
        ListItemEntity closedItem = buildClosedItem("aaaa", "same text", listName);

        REQUIRE(theme.buildValue(openItem, 0) != theme.buildValue(closedItem, 0));
    }

    SECTION("buildValue — leftOffset reduces wrap threshold")
    {
        std::string longValue;
        for (int i = 0; i < 30; i++)
            longValue += "word" + std::to_string(i) + " ";
        ListItemEntity item = buildOpenItem("aaaa", longValue, "normal", "queued", listName);

        std::string noOffset = theme.buildValue(item, 0);
        std::string withOffset = theme.buildValue(item, 12);
        REQUIRE(noOffset != withOffset);
    }

    // ---- autoLineBreak edge cases (via buildValue, private) ---------------------

    SECTION("buildValue — single word longer than column width wraps with newline")
    {
        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        std::string longWord(80, 'x');
        ListItemEntity item = buildOpenItem("aaaa", longWord, "normal", "queued", listName);
        std::string result = narrowTheme.buildValue(item, 0);
        REQUIRE(result.find('\n') != std::string::npos);
    }

    SECTION("buildValue — building item with empty value throws at construction")
    {
        REQUIRE_THROWS(buildOpenItem("aaaa", "", "normal", "queued", listName));
    }

    SECTION("buildValue — single short word does not wrap")
    {
        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        ListItemEntity item = buildOpenItem("aaaa", "hi", "normal", "queued", listName);
        std::string result = narrowTheme.buildValue(item, 0);
        REQUIRE(result.find("hi") != std::string::npos);
    }

    SECTION("buildValue — larger offset produces different wrapping than zero offset")
    {
        Default narrowTheme(ioService, listService, listItemService, 80, 80);
        std::string longValue;
        for (int i = 0; i < 15; i++)
            longValue += "word" + std::to_string(i) + " ";
        ListItemEntity item = buildOpenItem("aaaa", longValue, "normal", "queued", listName);
        REQUIRE(narrowTheme.buildValue(item, 0) != narrowTheme.buildValue(item, 20));
    }

    // ---- I/O smoke tests --------------------------------------------------------

    SECTION("printFullLine — does not throw")
    {
        REQUIRE_NOTHROW(theme.printFullLine());
        REQUIRE_NOTHROW(theme.printFullLine(RED));
    }

    SECTION("printAList — empty list does not throw")
    {
        REQUIRE_NOTHROW(theme.printAList({}));
    }

    SECTION("printAList — list with lines does not throw")
    {
        REQUIRE_NOTHROW(theme.printAList({ "line one", "line two" }));
    }

    SECTION("print — empty item list with showTitle does not throw")
    {
        std::vector<ListItemEntity> emptyItems;
        REQUIRE_NOTHROW(theme.print(listName, emptyItems, false, true));
    }

    SECTION("printMultipleList — empty items does not throw")
    {
        std::vector<ListName> listNames = { listName };
        std::vector<ListItemEntity> emptyItems;
        REQUIRE_NOTHROW(theme.printMultipleList(listNames, emptyItems));
    }

    SECTION("print — with items does not throw")
    {
        std::vector<ListItemEntity> items = {
            buildOpenItem("aaaa", "first task", "normal", "queued", listName),
            buildOpenItem("bbbb", "second task", "minor", "started", listName),
        };
        REQUIRE_NOTHROW(theme.print(listName, items, false, true));
    }

    SECTION("print — showListName=true does not throw")
    {
        std::vector<ListItemEntity> items = { buildOpenItem("aaaa", "task", "normal", "queued", listName) };
        REQUIRE_NOTHROW(theme.print(listName, items, true, true));
    }

    SECTION("print — showTitle=false does not throw")
    {
        std::vector<ListItemEntity> items = { buildOpenItem("aaaa", "task", "normal", "queued", listName) };
        REQUIRE_NOTHROW(theme.print(listName, items, false, false));
    }

    SECTION("printMultipleList — with items does not throw")
    {
        std::vector<ListName> listNames = { listName };
        std::vector<ListItemEntity> items = { buildOpenItem("aaaa", "task one", "normal", "queued", listName) };
        REQUIRE_NOTHROW(theme.printMultipleList(listNames, items));
    }

    // ---- printMultipleList with multiple lists ----------------------------------

    SECTION("printMultipleList — two lists with items does not throw")
    {
        ListName listName2 = listService.createListName("tempList2Name");
        std::vector<ListItemEntity> items = { buildOpenItem("aaaa", "task one", "normal", "queued", listName) };
        std::vector<ListName> listNames = { listName, listName2 };
        REQUIRE_NOTHROW(theme.printMultipleList(listNames, items));
    }

    // ---- buildPriorityCounts ----------------------------------------------------

    SECTION("buildPriorityCounts — counts appear in output")
    {
        ListCountSummary summary;
        summary.addPriority(PriorityService::CRITICAL);
        summary.addPriority(PriorityService::CRITICAL);
        summary.addPriority(PriorityService::MAJOR);
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::MINOR);
        summary.addPriority(PriorityService::OPTIONAL);

        std::string result = theme.buildPriorityCounts(summary);

        // raw string contains the digit counts (bash codes don't contain digits)
        REQUIRE(result.find("2") != std::string::npos); // critical = 2
        REQUIRE(result.find("1") != std::string::npos); // major = 1
        REQUIRE(result.find("3") != std::string::npos); // normal = 3
    }

    SECTION("buildPriorityCounts — empty summary shows zeros for all priority levels")
    {
        ListCountSummary summary;
        std::string result = theme.buildPriorityCounts(summary);

        // count values are followed by a space separator; bash codes never have '0' followed by ' '
        int zeroCount = 0;
        for (std::string::size_type pos = 0; (pos = result.find("0 ", pos)) != std::string::npos; pos++) {
            zeroCount++;
        }
        // four "0 " separators (critical major normal minor) + last "0" without trailing space
        REQUIRE(zeroCount == 4);
        REQUIRE(result.rfind('0') != std::string::npos); // last priority (optional) also zero
    }

    SECTION("buildPriorityCounts — output is not empty")
    {
        ListCountSummary summary;
        REQUIRE_FALSE(theme.buildPriorityCounts(summary).empty());
    }

    // ---- buildStatusCount -------------------------------------------------------

    SECTION("buildStatusCount — the row status icon in the status color, then the label and count")
    {
        const StatusEntity started = listItemService.status().find(StatusService::STARTED);
        const std::string result = theme.buildStatusCount(StatusService::STARTED, "Started", 3);
        REQUIRE(result == StringHelpers::colorize(" " + *started.getIcon() + " ", started.getColor()) + "Started: 3 ");
        REQUIRE(StringHelpers::displayWidth(result) == 14);
    }

    // ---- buildShortStatsCounts --------------------------------------------------

    SECTION("buildShortStatsCounts — result is not empty")
    {
        ListCountSummary summary;
        REQUIRE_FALSE(theme.buildShortStatsCounts(summary).empty());
    }

    SECTION("buildShortStatsCounts — all-zero summary does not throw")
    {
        ListCountSummary summary;
        REQUIRE_NOTHROW(theme.buildShortStatsCounts(summary));
    }

    SECTION("buildShortStatsCounts — ongoing count appears in result")
    {
        ListCountSummary summary;
        summary.ongoing = 42;
        REQUIRE(theme.buildShortStatsCounts(summary).find("42") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — ended counts everything archived plus the closed active items")
    {
        ListCountSummary summary;
        summary.total = 36; // active list: 35 open + 1 cancelled
        summary.ongoing = 35;
        summary.archived = 275; // 199 completed + 71 cancelled + 5 archived while triaged
        summary.delivered = 199;
        summary.cancelled = 72;
        const std::string result = StringHelpers::stripBashCodes(theme.buildShortStatsCounts(summary));
        REQUIRE(result.find("📈 35   📦 276 / 🚀 199 ✋ 72") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — delivered count appears in result")
    {
        ListCountSummary summary;
        summary.delivered = 99;
        REQUIRE(theme.buildShortStatsCounts(summary).find("99") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — cancelled count appears in result")
    {
        ListCountSummary summary;
        summary.cancelled = 7;
        REQUIRE(theme.buildShortStatsCounts(summary).find("7") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — deleted count appears in result")
    {
        ListCountSummary summary;
        summary.deleted = 3;
        REQUIRE(theme.buildShortStatsCounts(summary).find("3") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — all distinct values appear together")
    {
        ListCountSummary summary;
        summary.total = 100;
        summary.ongoing = 100;
        summary.archived = 200;
        summary.delivered = 300;
        summary.cancelled = 400;
        summary.deleted = 500;
        std::string result = theme.buildShortStatsCounts(summary);
        REQUIRE(result.find("100") != std::string::npos);
        REQUIRE(result.find("200") != std::string::npos);
        REQUIRE(result.find("300") != std::string::npos);
        REQUIRE(result.find("400") != std::string::npos);
        REQUIRE(result.find("500") != std::string::npos);
    }

    SECTION("buildShortStatsCounts — two different summaries produce different results")
    {
        ListCountSummary summaryA;
        summaryA.ongoing = 5;
        ListCountSummary summaryB;
        summaryB.ongoing = 10;
        REQUIRE(theme.buildShortStatsCounts(summaryA) != theme.buildShortStatsCounts(summaryB));
    }
}

TEST_CASE("Theme child rows", "[ThemeAbstract]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_ThemeChildRowsTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    Command command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    PriorityService priorityService;
    StatusService statusService;
    ListItemRepository listItemRepository(
        configService, fileDataStorageServicePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    std::unique_ptr<DataSerializerInterface> jsonFileDataStorageServicePtr =
        std::make_unique<JsonSerializer>(ioService);
    ListRepository listRepository(configService, jsonFileDataStorageServicePtr.get());
    EventBus bus;
    ListService listService(ioService, configService, listRepository, bus);
    ListName listName = CurrentList(configService).determine(command);

    ChildRowTheme theme(ioService, listService, listItemService, 140, 140);
    theme.fitIdColumn({});

    SECTION("a child row has the same visible width as a top-level row; its text starts after the connector")
    {
        ListItemEntity item = buildOpenItem("aaaa", "short value", "normal", "queued", listName);
        std::vector<std::string> topLevel = visibleLines(theme.printListRow(item, true));
        std::vector<std::string> child = visibleLines(theme.childRow(item, "└─ "));

        REQUIRE(topLevel.size() == 1);
        REQUIRE(child.size() == 1);
        REQUIRE(StringHelpers::countCharsWithoutBashCodes(child[0]) ==
                StringHelpers::countCharsWithoutBashCodes(topLevel[0]));
        REQUIRE(columnOf(child[0], "└─ ") == columnOf(topLevel[0], "short value"));
        REQUIRE(columnOf(child[0], "short value") == columnOf(topLevel[0], "short value") + 3);
    }

    SECTION("wrapped child lines line up under the child's text; `├─` keeps a `│`, `└─` does not")
    {
        std::string longValue;
        for (int i = 0; i < 12; i++) {
            longValue += "wrapping words ";
        }
        longValue += "end";
        ListItemEntity item = buildOpenItem("aaaa", longValue, "normal", "queued", listName);

        std::vector<std::string> middle = visibleLines(theme.childRow(item, "├─ "));
        REQUIRE(middle.size() >= 2);
        const long connectorColumn = columnOf(middle[0], "├─ ");
        for (size_t i = 1; i < middle.size(); i++) {
            // The first "│" is the type line, in its own column: the connector's comes after it
            REQUIRE(middle[i].rfind("│", 0) == 0);
            REQUIRE(columnOf(middle[i].substr(std::string("│").size()), "│") + 1 == connectorColumn);
            // the text starts 3 columns after the connector column: "│" + 2 spaces
            REQUIRE(textColumn(middle[i]) == connectorColumn + 3);
        }

        std::vector<std::string> last = visibleLines(theme.childRow(item, "└─ "));
        REQUIRE(last.size() == middle.size());
        for (size_t i = 1; i < last.size(); i++) {
            // Only the type line: no connector "│" after it
            REQUIRE(last[i].find("│", std::string("│").size()) == std::string::npos);
            REQUIRE(textColumn(last[i]) == connectorColumn + 3);
        }

        // the first line (with the right columns) ends at the same column as a top-level row's first line
        std::vector<std::string> topLevel = visibleLines(theme.printListRow(item, true));
        REQUIRE(StringHelpers::countCharsWithoutBashCodes(last[0]) ==
                StringHelpers::countCharsWithoutBashCodes(topLevel[0]));
    }

    installation.wipe();
}

// Column (in terminal columns: an emoji takes 2) where `text` starts in a line
static long
displayColumnOf(const std::string& line, const std::string& text)
{
    const size_t at = line.find(text);
    return at == std::string::npos ? -1 : static_cast<long>(StringHelpers::displayWidth(line.substr(0, at)));
}

TEST_CASE("Theme description mark layout", "[ThemeAbstract]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_ThemeDescriptionLayoutTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    Command command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    PriorityService priorityService;
    StatusService statusService;
    ListItemRepository listItemRepository(
        configService, fileDataStorageServicePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    std::unique_ptr<DataSerializerInterface> jsonFileDataStorageServicePtr =
        std::make_unique<JsonSerializer>(ioService);
    ListRepository listRepository(configService, jsonFileDataStorageServicePtr.get());
    EventBus bus;
    ListService listService(ioService, configService, listRepository, bus);
    ListName listName = CurrentList(configService).determine(command);

    const int narrowWidth = 80;
    ChildRowTheme narrow(ioService, listService, listItemService, narrowWidth, narrowWidth);
    narrow.fitIdColumn({});

    std::string longValue;
    for (int i = 0; i < 10; i++) {
        longValue += "wrapping words ";
    }
    longValue += "end";

    auto described = [&listName](const std::string& id, const std::string& value) {
        ListItemEntity item = buildOpenItem(id, value, "major", "queued", listName);
        item.setHasDescription(true);
        return item;
    };
    auto widestLine = [](const std::vector<std::string>& lines) {
        size_t widest = 0;
        for (const std::string& line : lines) {
            widest = std::max(widest, StringHelpers::countCharsWithoutBashCodes(line));
        }
        return static_cast<int>(widest);
    };

    SECTION("narrow row: the mark ends the first line, at the same column for short and wrapped titles")
    {
        std::vector<std::string> shortRow = visibleLines(narrow.printListRow(described("aaaa", "short"), true));
        std::vector<std::string> longRow = visibleLines(narrow.printListRow(described("bbbb", longValue), true));
        std::vector<std::string> plainRow =
            visibleLines(narrow.printListRow(buildOpenItem("cccc", "short", "major", "queued", listName), true));

        REQUIRE(shortRow.size() == 1);
        REQUIRE(longRow.size() >= 2);
        REQUIRE(columnOf(longRow[0], Theme::DESCRIPTION_MARK) == columnOf(shortRow[0], Theme::DESCRIPTION_MARK));
        for (size_t i = 1; i < longRow.size(); i++) {
            REQUIRE(longRow[i].find(Theme::DESCRIPTION_MARK) == std::string::npos);
        }
        // Never wider than the terminal; the mark column is the only extra width over a plain row
        REQUIRE(widestLine(shortRow) <= narrowWidth);
        REQUIRE(widestLine(longRow) <= narrowWidth);
        REQUIRE(static_cast<int>(StringHelpers::countCharsWithoutBashCodes(shortRow[0])) ==
                static_cast<int>(StringHelpers::countCharsWithoutBashCodes(plainRow[0])) +
                    Theme::NARROW_DESCRIPTION_LENGTH);
        // No wide-terminal label
        REQUIRE(shortRow[0].find(" ln") == std::string::npos);
    }

    SECTION("narrow child row: the mark lines up with the top-level rows' mark, on the first line only")
    {
        std::vector<std::string> topLevel = visibleLines(narrow.printListRow(described("aaaa", "short"), true));
        for (const std::string connector : { "├─ ", "└─ " }) {
            std::vector<std::string> child = visibleLines(narrow.childRow(described("bbbb", longValue), connector));

            REQUIRE(child.size() >= 2);
            REQUIRE(columnOf(child[0], Theme::DESCRIPTION_MARK) == columnOf(topLevel[0], Theme::DESCRIPTION_MARK));
            for (size_t i = 1; i < child.size(); i++) {
                REQUIRE(child[i].find(Theme::DESCRIPTION_MARK) == std::string::npos);
            }
            REQUIRE(widestLine(child) <= narrowWidth);
        }
    }

    SECTION("narrow multi-list view: with the list name column, the marks still line up within the width")
    {
        std::vector<std::string> shortRow = visibleLines(narrow.printListRow(described("aaaa", "short"), false));
        std::vector<std::string> longRow = visibleLines(narrow.printListRow(described("bbbb", longValue), false));

        REQUIRE(longRow.size() >= 2);
        REQUIRE(columnOf(longRow[0], Theme::DESCRIPTION_MARK) == columnOf(shortRow[0], Theme::DESCRIPTION_MARK));
        REQUIRE(widestLine(shortRow) <= narrowWidth);
        REQUIRE(widestLine(longRow) <= narrowWidth);
    }

    SECTION("narrow closed item: the mark is gray like the title")
    {
        ListItemEntity item = buildClosedItem("aaaa", "done", listName);
        item.setHasDescription(true);
        std::string row = narrow.printListRow(item, true);

        REQUIRE(row.find(std::string(GRAY) + Theme::DESCRIPTION_MARK) != std::string::npos);
    }

    SECTION("breakpoint: 120 columns gets the icon on the first line, 121 the label and status on it")
    {
        Default atNarrow(ioService, listService, listItemService, 120, 120);
        Default atWide(ioService, listService, listItemService, 121, 121);
        atNarrow.fitIdColumn({});
        atWide.fitIdColumn({});
        std::string veryLongValue = longValue + " " + longValue;

        std::vector<std::string> narrowRow =
            visibleLines(atNarrow.printListRow(described("aaaa", veryLongValue), true));
        REQUIRE(narrowRow.size() >= 2);
        REQUIRE(narrowRow[0].find(Theme::DESCRIPTION_MARK) != std::string::npos);
        REQUIRE(narrowRow[0].find(" ln") == std::string::npos);
        REQUIRE(widestLine(narrowRow) <= 120);

        std::vector<std::string> wideRow = visibleLines(atWide.printListRow(described("aaaa", veryLongValue), true));
        REQUIRE(wideRow.size() >= 2);
        REQUIRE(wideRow[0].find("0 ln " + std::string(Theme::DESCRIPTION_MARK)) != std::string::npos);
        REQUIRE(wideRow[0].find("queued") != std::string::npos);
        REQUIRE(wideRow.back().find(Theme::DESCRIPTION_MARK) == std::string::npos);
        REQUIRE(wideRow.back().find("queued") == std::string::npos);
        REQUIRE(widestLine(wideRow) <= 121);
    }

    SECTION("no described row: no description column, the title keeps its full width")
    {
        ListItemEntity plain = buildOpenItem("aaaa", "short", "major", "queued", listName);
        const size_t withColumn = StringHelpers::displayWidth(narrow.printListRow(plain, true));

        narrow.fitDescriptionColumn({ plain });
        REQUIRE(narrow.buildDescriptionMark(plain).empty());
        const size_t withoutColumn = StringHelpers::displayWidth(narrow.printListRow(plain, true));
        REQUIRE(static_cast<int>(withoutColumn) == static_cast<int>(withColumn) + Theme::NARROW_DESCRIPTION_LENGTH);
        REQUIRE(static_cast<int>(withoutColumn) == narrowWidth);

        Default wide(ioService, listService, listItemService, 140, 140);
        wide.fitDescriptionColumn({ plain });
        REQUIRE(wide.buildDescriptionMark(plain).empty());

        // One described row brings the column back
        narrow.fitDescriptionColumn({ plain, described("bbbb", "short") });
        REQUIRE(narrow.buildDescriptionMark(described("bbbb", "short")).find(Theme::DESCRIPTION_MARK) !=
                std::string::npos);
    }

    SECTION("title width comes from the columns: a full row fills the row length")
    {
        REQUIRE_FALSE(Theme::isWide(120));
        REQUIRE(Theme::isWide(121));
        REQUIRE(Theme::titleWidth(80) == 80 - Theme::TYPE_LINE_LENGTH - 6 - Theme::PRIORITY_LENGTH);
        REQUIRE(Theme::titleWidth(140) ==
                140 - Theme::TYPE_LINE_LENGTH - 6 - Theme::PRIORITY_LENGTH - 20 - 25 - Theme::WIDE_ROW_MARGIN);

        ListItemEntity plain = buildOpenItem("aaaa", "short", "major", "queued", listName);
        for (const int width : { 80, 120, 121, 140, 200 }) {
            Default theme(ioService, listService, listItemService, width, width);
            theme.fitIdColumn({ plain });
            theme.fitDescriptionColumn({ plain, described("bbbb", "short") });
            const int margin = Theme::isWide(width) ? Theme::WIDE_ROW_MARGIN : 0;
            // Wide: every row fills it; narrow: a described row fills it, the others leave its icon column free
            REQUIRE(static_cast<int>(StringHelpers::displayWidth(
                        theme.printListRow(described("bbbb", "short"), true))) == width - margin);
            const int plainWidth = Theme::isWide(width) ? width - margin : width - Theme::NARROW_DESCRIPTION_LENGTH;
            REQUIRE(static_cast<int>(StringHelpers::displayWidth(theme.printListRow(plain, true))) == plainWidth);
            REQUIRE(widestLine(visibleLines(theme.printListRow(described("bbbb", longValue), true))) <= width - margin);
        }
    }

    SECTION("a wider configured icon (emoji) widens its column, the marks still line up")
    {
        narrow.setDescriptionMark("📝");
        std::vector<std::string> shortRow = visibleLines(narrow.printListRow(described("aaaa", "short"), true));
        std::vector<std::string> longRow = visibleLines(narrow.printListRow(described("bbbb", longValue), true));
        REQUIRE(displayColumnOf(shortRow[0], "📝") == displayColumnOf(longRow[0], "📝"));
        REQUIRE(widestLine(shortRow) <= narrowWidth);
        REQUIRE(widestLine(longRow) <= narrowWidth);

        Default wide(ioService, listService, listItemService, 140, 140);
        wide.setDescriptionMark("📝");
        std::string label = wide.buildDescriptionMark(described("aaaa", "short"));
        REQUIRE(static_cast<int>(StringHelpers::displayWidth(label)) == Theme::DESCRIPTION_LENGTH + 1);
    }

    SECTION("emoji, accents and CJK in titles keep every column aligned")
    {
        const std::string emojiTitle =
            "📥 Réunion équipe 日本語 👨\u200D👩\u200D👧 avec des émojis ⚖️ partout 🇧🇪 pour tester le rendu 🔨 ✅";
        for (const int width : { 60, 80, 120, 140 }) {
            ChildRowTheme theme(ioService, listService, listItemService, width, width);
            theme.fitIdColumn({});
            const int margin = Theme::isWide(width) ? Theme::WIDE_ROW_MARGIN : 0;

            std::vector<std::string> asciiRow = visibleLines(theme.printListRow(described("aaaa", "short"), true));
            std::vector<std::string> emojiRow = visibleLines(theme.printListRow(described("bbbb", emojiTitle), true));
            std::vector<std::string> childRow = visibleLines(theme.childRow(described("cccc", emojiTitle), "├─ "));

            REQUIRE(widestLine(emojiRow) <= width - margin);
            REQUIRE(widestLine(childRow) <= width - margin);
            if (Theme::isWide(width)) {
                // First line: the label and the status start at the same column as on a plain row
                REQUIRE(displayColumnOf(emojiRow[0], "0 ln") == displayColumnOf(asciiRow[0], "0 ln"));
                REQUIRE(displayColumnOf(emojiRow[0], "queued") == displayColumnOf(asciiRow[0], "queued"));
                REQUIRE(displayColumnOf(childRow[0], "queued") == displayColumnOf(asciiRow[0], "queued"));
            } else {
                REQUIRE(displayColumnOf(emojiRow[0], Theme::DESCRIPTION_MARK) ==
                        displayColumnOf(asciiRow[0], Theme::DESCRIPTION_MARK));
                REQUIRE(displayColumnOf(childRow[0], Theme::DESCRIPTION_MARK) ==
                        displayColumnOf(asciiRow[0], Theme::DESCRIPTION_MARK));
            }
        }
    }

    SECTION("a long word of emoji is cut between emoji, never inside one, within the width")
    {
        std::string emojiWord;
        for (int i = 0; i < 60; i++) {
            emojiWord += "📥";
        }
        std::string row =
            narrow.printListRow(buildOpenItem("aaaa", emojiWord + " next", "major", "queued", listName), true);
        std::vector<std::string> lines = visibleLines(row);

        REQUIRE(lines.size() >= 2);
        REQUIRE(widestLine(lines) <= narrowWidth);
        size_t emojiCount = 0;
        for (const std::string& line : lines) {
            for (const std::string& grapheme : StringHelpers::graphemes(line)) {
                REQUIRE((grapheme == "📥" || StringHelpers::displayWidth(grapheme) == 1));
                emojiCount += grapheme == "📥" ? 1 : 0;
            }
        }
        REQUIRE(emojiCount == 60);
        // The word after it is not glued to it
        REQUIRE(row.find("📥next") == std::string::npos);
        REQUIRE(row.find("next") != std::string::npos);
    }

    installation.wipe();
}
