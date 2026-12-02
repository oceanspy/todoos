#include "../../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../../IOService/IOService.h"
#include "../../../Serializers/CsvSerializer.h"
#include <catch2/catch_test_macros.hpp>
#include <fstream>

TEST_CASE("ListRuleRepository", "[ListRule]")
{
    namespace fs = std::filesystem;
    IOService ioService("cli");
    CsvSerializer csvSerializer(ioService);
    fs::path dir = fs::temp_directory_path() / "_todoos_ListRuleRepositoryTest";
    fs::remove_all(dir);
    fs::create_directories(dir);
    fs::path file = dir / "list_rules.csv";
    ListRuleRepository repository(&csvSerializer, file);

    SECTION("no file means no rule, and nothing is created by reading")
    {
        REQUIRE(repository.get().empty());
        REQUIRE_FALSE(fs::exists(file));
    }

    SECTION("create appends in order, get reads them back")
    {
        repository.create(ListRuleEntity("ab12", "dir", "~/a", "daily"));
        repository.create(ListRuleEntity("cd34", "dir", "~/b", "work"));
        std::vector<ListRuleEntity> rules = repository.get();
        REQUIRE(rules.size() == 2);
        REQUIRE(rules[0].getId() == "ab12");
        REQUIRE(rules[1].getList() == "work");
    }

    SECTION("update replaces one rule and keeps the order")
    {
        repository.create(ListRuleEntity("ab12", "dir", "~/a", "daily"));
        repository.create(ListRuleEntity("cd34", "dir", "~/b", "work"));
        ListRuleEntity changed("ab12", "dir", "~/a", "other");
        REQUIRE(repository.update("ab12", changed));
        REQUIRE(repository.get()[0].getList() == "other");
        REQUIRE(repository.get()[1].getId() == "cd34");
        REQUIRE_FALSE(repository.update("zz99", changed));
    }

    SECTION("remove deletes one rule")
    {
        repository.create(ListRuleEntity("ab12", "dir", "~/a", "daily"));
        repository.create(ListRuleEntity("cd34", "dir", "~/b", "work"));
        REQUIRE(repository.remove("ab12"));
        REQUIRE(repository.get().size() == 1);
        REQUIRE_FALSE(repository.remove("ab12"));
    }

    SECTION("comments, short lines and hand-written columns are handled")
    {
        std::ofstream out(file);
        out << "# id,type,rule,list,variant,priority,status\n";
        out << "ab12,dir,~/a,daily,archive,10,paused\n";
        out << "broken,line\n";
        out << "cd34,dir,~/b,work\n";
        out.close();

        std::vector<ListRuleEntity> rules = repository.get();
        REQUIRE(rules.size() == 2);
        REQUIRE(rules[0].getVariant() == "archive");
        REQUIRE(rules[0].getPriority() == 10);
        REQUIRE(rules[1].getStatus() == "active");
    }

    SECTION("a path with a comma survives a save")
    {
        repository.save({ ListRuleEntity("ab12", "dir", "~/a,b", "daily") });
        REQUIRE(repository.get()[0].getRule() == "~/a,b");
    }

    fs::remove_all(dir);
}
