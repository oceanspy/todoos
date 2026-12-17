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

    const bool withAttachedItems = command.hasOption("attached");
    // An id handled once (listed, or as the child of a listed parent) is not handled again
    std::vector<std::string> doneIds;

    ioService.br();
    for (const std::string& id : ids) {
        if (std::ranges::find(doneIds, id) != doneIds.end()) {
            continue;
        }
        doneIds.push_back(id);

        // With --attached, the children follow it, even when the item itself already has the type
        std::vector<std::string> childIds;
        try {
            if (withAttachedItems) {
                childIds = listItemService.getChildIdsFollowingType(id, listName, typeSlug);
            }
            listItemService.setType(id, listName, typeSlug);
            ioService.success("Type of: " + id + " set to " + typeSlug + ".");
        } catch (std::exception& e) {
            ioService.error(e.what());
        }

        for (const std::string& childId : childIds) {
            if (std::ranges::find(doneIds, childId) != doneIds.end()) {
                continue;
            }
            doneIds.push_back(childId);
            try {
                listItemService.setType(childId, listName, typeSlug);
                ioService.success("Type of: " + childId + " (child of " + id + ") set to " + typeSlug + ".");
            } catch (std::exception& e) {
                ioService.error(e.what());
            }
        }
    }
    ioService.br();
}
