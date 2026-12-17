#include "AddItemAction.h"

AddItemAction::AddItemAction(IOService& ioService,
                             CommandService& commandService,
                             ListItemService& listItemService,
                             ListService& listService)
  : ioService(ioService)
  , commandService(commandService)
  , listItemService(listItemService)
  , listService(listService)
{
}

std::string
AddItemAction::execute(Command& command, ListName& listName)
{
    std::string id;
    const std::vector<std::string> arguments = command.getArguments();
    std::vector<std::string> itemValueFromArguments = command.getArguments();

    if (arguments.empty()) {
        ioService.br();
        ioService.error("Please provide the value you want to add.");
        ioService.br();
        return id;
    }

    std::string priorityValue;
    std::string* priority = nullptr;
    if (command.hasOption("priority") && listItemService.priority().isNameValid(command.getOption("priority"))) {
        priorityValue = command.getOption("priority");
        priority = &priorityValue;
    }

    std::string statusValue;
    std::string* status = nullptr;
    if (command.hasOption("status") && listItemService.status().isNameValid(command.getOption("status"))) {
        statusValue = command.getOption("status");
        status = &statusValue;
    }

    time_t dueAt = 0;
    if (command.hasOption("deadline")) {
        try {
            std::string dateString = command.getOption("deadline");
            dueAt = DateHelpers::relativeDateToTimestamp(dateString);
        } catch (std::exception& e) {
            ioService.br();
            ioService.error("Invalid deadline date.");
            ioService.br();
            return id;
        }
    }

    // --type {type}: only a defined type is accepted
    std::string typeSlug = TypeService::DEFAULT_SLUG;
    if (command.hasOption("type")) {
        typeSlug = command.getOption("type");
        if (!listItemService.type().isSlugValid(typeSlug)) {
            ioService.br();
            ioService.error("Invalid type. Available types: " + listItemService.type().getSlugsAsString());
            ioService.br();
            return id;
        }
    }

    // --to {id}: the new item is a child of that item
    const std::string parentId = command.hasOption("to") ? command.getOption("to") : "";
    // --id {id}: used when free, a generated id otherwise
    const std::string requestedId = command.hasOption("id") ? command.getOption("id") : "";

    // --create-attached-from-list {list}: one child per open top-level item of that list. The source
    // items are read before the new item is written, so nothing is added when the list is invalid.
    const bool withAttachedFromList = command.hasOption("create-attached-from-list");
    const std::string sourceListValue = withAttachedFromList ? command.getOption("create-attached-from-list") : "";
    std::vector<ListItemEntity> sourceItems;
    if (withAttachedFromList) {
        if (!parentId.empty()) {
            ioService.br();
            ioService.error("Items cannot be attached to a child item: --create-attached-from-list cannot be used "
                            "with --to.");
            ioService.br();
            return id;
        }
        try {
            ListName sourceListName = listService.createListName(sourceListValue);
            sourceItems = listItemService.getOpenTopLevelItems(sourceListName);
        } catch (std::exception& e) {
            ioService.br();
            ioService.error("List " + sourceListValue + " not found.");
            ioService.br();
            return id;
        }
    }

    try {
        id = listItemService.add(listName,
                                 StringHelpers::vectorToString(itemValueFromArguments),
                                 priority,
                                 status,
                                 dueAt,
                                 parentId,
                                 requestedId,
                                 typeSlug);
    } catch (std::exception& e) {
        ioService.br();
        ioService.error("Item could not be added.");
        ioService.info(e.what());
        ioService.br();
        return id;
    }

    long attachedCount = 0;
    for (const ListItemEntity& sourceItem : sourceItems) {
        const std::string sourcePriority = *sourceItem.priority()->getName();
        // The child takes the --type given, otherwise the type of its source item (as it takes its priority)
        const std::string childTypeSlug = command.hasOption("type") ? typeSlug : sourceItem.getTypeSlug();
        try {
            listItemService.add(listName, *sourceItem.getValue(), &sourcePriority, nullptr, 0, id, "", childTypeSlug);
            attachedCount++;
        } catch (std::exception& e) {
            ioService.br();
            ioService.error("Item \"" + *sourceItem.getValue() + "\" could not be attached.");
            ioService.info(e.what());
        }
    }

    ioService.br();
    if (!requestedId.empty() && requestedId != id) {
        ioService.info("Id " + requestedId + " is already used, a new id was generated.");
    }
    if (withAttachedFromList && sourceItems.empty()) {
        ioService.info("No open item in list " + sourceListValue + ", nothing attached.");
    }
    std::string attachedMessage;
    if (attachedCount > 0) {
        attachedMessage = " with " + std::to_string(attachedCount) + " attached item" + (attachedCount > 1 ? "s" : "") +
                          " from " + sourceListValue;
    }
    ioService.success("Item " + id + " correctly added" + (parentId.empty() ? "" : " to " + parentId) +
                      attachedMessage + ".");
    ioService.br();
    return id;
}
