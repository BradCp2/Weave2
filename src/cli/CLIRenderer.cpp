//
// Created by mrble on 09/10/2026.
//

#include "CLIRenderer.h"
#include "commands/data/CommandHelp.h"

#include <iostream>
#include <variant>
#include <type_traits>

namespace weave::cli
{
    CLIRenderer::CLIRenderer(events::EventQueue& eventQueue) : eventQueue(eventQueue) {}

    CLIRenderer::~CLIRenderer()
    {
        stop();
    }

    void CLIRenderer::start()
    {
        if (_renderThread.joinable()) return;

        _renderThread = std::thread(&CLIRenderer::renderLoop, this);
    }

    void CLIRenderer::stop()
    {
        eventQueue.stop();

        if (_renderThread.joinable()) _renderThread.join();
    }

    void CLIRenderer::renderLoop()
    {
        events::Event event;

        while (eventQueue.waitForEvent(event))
        {
            renderEvent(event);
        }
    }

    void CLIRenderer::renderEvent(const events::Event &event)
    {
        if (!shouldDisplay(event.type)) return;

        std::cout
            << toString(event.type)
            << toString(event.source);

        std::visit(
            [this](const auto& payload)
            {
                using T = std::decay_t<decltype(payload)>;

                if constexpr (std::is_same_v<T, std::string>)
                {
                    std::cout << payload;
                }
                else if constexpr (std::is_same_v<T, commands::data::CommandHelp>)
                {
                    renderHelp(payload);
                }
                else if constexpr (std::is_same_v<T, commands::data::GeneralHelp>)
                {
                    renderGeneralHelp(payload);
                }
            },
            event.payload
        );
    }

    void CLIRenderer::renderHelp(const commands::data::CommandHelp &commandHelp)
    {
        std::cout << "\nCOMMAND: " << commandHelp.name << "\n\n";

        std::cout << "DESCRIPTION:\n";
        std::cout << "\t" << commandHelp.description << "\n\n";

        std::cout << "USAGE:\n";
        std::cout << "\t" << commandHelp.usage << "\n\n";

        std::cout << "ARGUMENTS:\n";
        if (commandHelp.arguments.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& argument : commandHelp.arguments) {
                std::cout << "\t" << argument.name;
                std::cout << "\t" << argument.description << "\n";
            }
        }
        std::cout << "\n";

        std::cout << "FLAGS:\n";
        if (commandHelp.flags.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& flag : commandHelp.flags) {
                std::cout << "\t" << flag.flags;
                std::cout << "\t" << flag.description << "\n";
            }
        }
        std::cout << "\n";

        std::cout << "EXAMPLES:\n";
        if (commandHelp.exampleUsage.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& exampleUsage : commandHelp.exampleUsage) {
                std::cout << "\t" << exampleUsage << "\n";
            }
        }
        std::cout << "\n";
    }

    void CLIRenderer::renderGeneralHelp(const commands::data::GeneralHelp &generalHelp)
    {
        std::cout << generalHelp.applicationName << "\n\n";

        std::cout << generalHelp.description << "\n\n";

        std::cout << "USAGE:\n";
        std::cout << "\t" << generalHelp.usage << "\n\n";

        std::cout << "COMMANDS:\n";
        if (generalHelp.commands.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& command : generalHelp.commands) {
                std::cout << "\t" << command.command;
                std::cout << "\t" << command.description << "\n";
            }
        }
        std::cout << "\n";

        std::cout << "FLAGS:\n";
        if (generalHelp.flags.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& flag : generalHelp.flags) {
                std::cout << "\t" << flag.flags;
                std::cout << "\t" << flag.description << "\n";
            }
        }
        std::cout << "\n";

        std::cout << "EXAMPLES:\n";
        if (generalHelp.exampleUsage.empty()) {
            std::cout << "\tNone\n";
        }
        else {
            for (const auto& exampleUsage : generalHelp.exampleUsage) {
                std::cout << "\t" << exampleUsage << "\n";
            }
        }
        std::cout << "\n";

        std::cout << "DOCUMENTATION:\n";
        std::cout << "\t" << generalHelp.documentation << "\n\n";

        std::cout << "Use 'weave2 help <command>' for more information about a command." << std::endl;
        std::cout << "\n";
    }

    bool CLIRenderer::shouldDisplay(events::EventType type) const
    {
        switch (type)
        {
            case events::EventType::Information:
            case events::EventType::Error:
            case events::EventType::Warning:
                return true;

            case events::EventType::Success:
            case events::EventType::Verbose:
                return isDebug || isVerbose;

            case events::EventType::Debug:
                return isDebug;
        }

        return false;
    }

    constexpr std::string_view CLIRenderer::toString(events::EventType type)
    {
        switch (type) {
            case events::EventType::Error: return "\033[31m[Error]\033[0m";
            case events::EventType::Warning: return "\033[33m[Warning]\033[0m";
            case events::EventType::Debug: return "\033[34m[Debug]\033[0m";
            case events::EventType::Success: return "\033[32m[Success]\033[0m";
            case events::EventType::Information: return "";
            case events::EventType::Verbose: return "";
        }
        return "\033[31m [Unknown]\033[0m";
    }

    constexpr std::string_view CLIRenderer::toString(events::EventSource source)
    {
        switch (source) {
            case events::EventSource::Parser: return " (Parser) ";
            case events::EventSource::Dispatcher: return " (Dispatcher) ";
            case events::EventSource::Command: return " (Command) ";
            case events::EventSource::Worker: return " (Worker) ";
            case events::EventSource::Hidden: return "";
        }
        return "Unknown";
    }

    void CLIRenderer::setVerbose(bool enabled)
    {
        isVerbose = enabled;
    }

    void CLIRenderer::setDebug(bool enabled)
    {
        isDebug = enabled;
    }
}
