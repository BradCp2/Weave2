//
// Created by mrble on 17/11/2026.
//

#include "HelpCommand.h"

weave::commands::data::CommandHelp weave::commands::HelpCommand::help() {
    return {
        .name = "help",
        .description = "Displays general and specific help for Weave2 and its commands.",
        .usage = "Weave2 help",
        .arguments = {},
        .flags = {
            {
                .flags = "-h / --help",
                .description = "Displays help for the specified command."
            }
        },
        .exampleUsage = {
            "weave2 help",
            "weave2 add -h",
            "weave2 add --help"
        }
    };
}

weave::commands::data::GeneralHelp weave::commands::HelpCommand::generalHelp() {
    return {
        .applicationName = "Weave2-v0.4.0-dev - Local Version Control System",
        .description = "A lightweight, locally hosted version control system\nfor managing repositories and tracking development history.",
        .usage = "weave2 <command> [arguments] [flags]",
        .commands = {
            {
                .command = "test",
                .description = "Test command for debugging (dev feature)."
            }
        },
        .flags = {
            {
                .flags = "-h, --help",
                .description = "Display help for specific commands."
            },
            {
            .flags = "-v, --verbose",
            .description = "Enable verbose output."
            },
            {
            .flags = "--debug",
            .description = "Enable debug output (dev feature)."
            }
        },
        .exampleUsage = {
        "weave2 init",
        "weave2 add README.md",
        "weave2 commit -m \"Initial commit\"",
            "weave2 log"
        },
        .documentation = "https://github.com/BradCp2/Weave2"
    };
}

weave::commands::HelpCommand::HelpCommand
(
    const cli::data::parsedCommand& parsedCommand,
    data::CommandContext& context,
    const data::CommandRegistry& commandRegistry
)
    : ICommand(parsedCommand, context),
    commandRegistry_(commandRegistry)
{}

bool weave::commands::HelpCommand::validate() const
{
    if (parsedCommand_.arguments.size() > 1) {
        context_.eventQueue.pushEvent(
            events::EventType::Error,
            events::EventSource::Command,
            "Invalid number of arguments \"" + std::to_string(parsedCommand_.arguments.size()) + "\", expected 1 or less."
        );
        return false;
    }
    return true;
}

int weave::commands::HelpCommand::execute()
{
    if (parsedCommand_.arguments.empty())
    {
        context_.eventQueue.pushEvent
        (
            events::EventType::Information,
            events::EventSource::Hidden,
            generalHelp()
        );
    }
    else
    {
        const data::CommandHelp *commandHelp = commandRegistry_.getCommandHelp(parsedCommand_.arguments[0]);

        if (commandHelp == nullptr)
        {
            context_.eventQueue.pushEvent(
                events::EventType::Error,
                events::EventSource::Command,
                "Cannot find help for unknown command \"" + parsedCommand_.arguments[0] + "\""
            );
        }
        else
        {
            context_.eventQueue.pushEvent(
                events::EventType::Information,
                events::EventSource::Hidden,
                *commandHelp);
        }
    }

    return 1;
}
