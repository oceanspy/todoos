#include "SetTypeAction.h"
#include <algorithm>

SetTypeAction::SetTypeAction(IOService& ioService, ListItemService& listItemService)
  : ioService(ioService)
  , listItemService(listItemService)
{
}

void
SetTypeAction::execute(Command& command, ListName& listName)
{
    std::vector<std::string> arguments = command.getArguments();
    if (arguments.empty() || !command.hasOption("to") || command.getOption("to").empty()) {
        ioService.br();
        ioService.error("Please provide the type and the ID(s) of the element(s): set {type} --to {ids}");
        ioService.br();
        return;
    }

    const std::string typeSlug = arguments.at(0);
    if (!listItemService.type().isSlugValid(typeSlug)) {
        ioService.br();
        ioService.error("Please provide a valid type: " + listItemService.type().getSlugsAsString());
        ioService.br();
        return;
    }
    arguments.erase(arguments.begin());

    // --to takes the first id, the next ones stay in the arguments
    std::vector<std::string> ids = { command.getOption("to") };
    for (const std::string& id : arguments) {
        if (std::ranges::find(ids, id) == ids.end()) {
            ids.push_back(id);
        }
    }

    ioService.br();
    for (const std::string& id : ids) {
        try {
            listItemService.setType(id, listName, typeSlug);
            ioService.success("Type of: " + id + " set to " + typeSlug + ".");
        } catch (std::exception& e) {
            ioService.error(e.what());
        }
    }
    ioService.br();
}
