//
// Created by mrble on 09/10/2026.
//

#include "WeaveApp.h"

#include "commands/TestCommand.h"
#include "commands/HelpCommand.h"

#include <memory>

#include "cli/CommandDispatcher.h"

weave::WeaveApp::WeaveApp() :
    workerManager_(eventQueue_),
    parser_(eventQueue_),
    renderer_(eventQueue_),
    context_{
        .repository = repository_,
        .workerManager = workerManager_,
        .eventQueue = eventQueue_,
    },
    dispatcher_(commandRegistry_, context_)
    {}

weave::WeaveApp::~WeaveApp() = default;

void weave::WeaveApp::registerCommands(
    const cli::data::parsedCommand& parsedCommand,
    commands::data::CommandContext& commandContext
    ){
    commandRegistry_.registerCommand(
        "test",
        [](const auto& parsedCommand, auto& commandContext)
        {
            return std::make_unique<commands::TestCommand>
            (
                parsedCommand,
                commandContext
            );
        },
        commands::TestCommand::help()
    );

    // Help command has unique access to `commandRegistry_` to access help information.
    commandRegistry_.registerCommand(
        "help",
        [this](const auto& parsedCommand, auto& commandContext)
        {
            return std::make_unique<commands::HelpCommand>
            (
                parsedCommand,
                commandContext,
                commandRegistry_
            );
        },
        commands::HelpCommand::help()
    );
}

int weave::WeaveApp::run(const std::vector<std::string>& tokens)
{
    parser_.parse(tokens);

    registerCommands(parser_.getParsedCommand(), context_);

    renderer_.setVerbose(parser_.hasVerbose());
    renderer_.setDebug(parser_.hasDebug());

    renderer_.start();

    eventQueue_.pushEvent
    (
        events::EventType::Debug,
        events::EventSource::Parser,
        parser_.toString()
    );

    if (!parser_.getParsedCommand().validFlag) { return 1;}

    return dispatcher_.dispatch(parser_.getParsedCommand());
}

