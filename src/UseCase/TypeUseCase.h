#ifndef TODOOS_TYPEUSECASE_H
#define TODOOS_TYPEUSECASE_H

#include "../Command/Command.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"

// type [list] | type add {slug} {color} [{name}] | type remove {slug}
class TypeUseCase
{
  public:
    TypeUseCase(IOService& ioService, ListItemService& listItemService);
    void execute(Command& command);
    void show();

    static constexpr const char* ACTIONS = "list add remove";

  private:
    IOService& ioService;
    ListItemService& listItemService;
    void add(const std::vector<std::string>& arguments);
    void remove(const std::vector<std::string>& arguments);
};

#endif // TODOOS_TYPEUSECASE_H
