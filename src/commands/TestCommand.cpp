//
// Created by mrble on 19/10/2026.
//

#include "TestCommand.h"

weave::commands::data::CommandHelp weave::commands::TestCommand::help()
{
    return {
        .name = "test",
        .description = "test command for debug purposes.",
        .usage = "Weave2 test",
        .arguments = {},
        .flags = {},
        .exampleUsage = {
            "weave2 test"
        }
    };
}

bool weave::commands::TestCommand::validate() const
{
    if (parsedCommand_.flags.contains("-h") || parsedCommand_.flags.contains("--help"))
    {
        context_.eventQueue.pushEvent(
            events::EventType::Information,
            events::EventSource::Hidden,
            help()
        );
        return false;
    }
    return true;
}

int weave::commands::TestCommand::execute()
{
    context_.eventQueue.pushEvent(
        events::EventType::Success,
        events::EventSource::Command,
        "Executed Successfully.\n"
        );

    return 1;
}
