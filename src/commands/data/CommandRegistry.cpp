//
// Created by mrble on 19/10/2026.
//

#include "CommandRegistry.h"

namespace weave::commands::data
{
    void CommandRegistry::registerCommand(
        const std::string &name,
        CommandFactory factory,
        CommandHelp help
        )
    {
        commandSet.insert_or_assign(
            name,
            CommandEntry{
                .factory = std::move(factory),
                .help = std::move(help),
            }
        );
    }

    const CommandHelp* CommandRegistry::getCommandHelp(std::string const &name) const
    {
        const auto it = commandSet.find(name);

        if (it == commandSet.end()) {
            return nullptr;
        }

        return &it->second.help;
    }

    std::unique_ptr<ICommand> CommandRegistry::createCommand(
        const std::string &name,
        const cli::data::parsedCommand &parsedCommand,
        CommandContext &context) const
    {
        const auto it = commandSet.find(name);

        if (it == commandSet.end()) {
            return nullptr;
        }
        
        return it->second.factory(parsedCommand, context);
    }
} // commands