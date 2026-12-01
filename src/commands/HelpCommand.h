//
// Created by mrble on 17/11/2026.
//

#ifndef WEAVE2_HELPCOMMAND_H
#define WEAVE2_HELPCOMMAND_H

#include "ICommand.h"
#include "data/CommandRegistry.h"

namespace weave::commands
{
    class HelpCommand : public ICommand
    {
    public:
        /**
         * @brief Inherits contructors from ICommand.
         *
         * Allows test command to be constructed via factory with
         * both a ParsedCommand and CommandContext.
         */
        using ICommand::ICommand;

        HelpCommand
        (
            const cli::data::parsedCommand& parsedCommand,
            data::CommandContext& context,
            const data::CommandRegistry& commandRegistry
        );

        /**
         * @brief Returns the name identifying this command.
         * @return The commands unique name.
         *
         * @see ICommand::name()
         */
        std::string name() const override { return "help"; }

        static data::CommandHelp help();

        static data::GeneralHelp generalHelp();

    protected:
        /**
         * @brief Validates command-specific arguments and flags.
         * @note Test command has no validation.
         * @return True, this command should always be valid.
         */
        bool validate() const override;

        /**
         * @brief Executes command-specific implementation.
         * @note Test command has no implementation.
         * @return 0, this command should always execute.
         */
        int execute() override;

    private:
        const data::CommandRegistry& commandRegistry_;
    };
}


#endif //WEAVE2_HELPCOMMAND_H
