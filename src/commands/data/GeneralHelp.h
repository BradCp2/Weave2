//
// Created by mrble on 30/11/2026.
//

#ifndef WEAVE2_GENERALHELP_H
#define WEAVE2_GENERALHELP_H

#include <string>
#include <vector>

namespace weave::commands::data
{
    struct GeneralCommand {
        std::string command;
        std::string description;
    };

    struct GeneralFlag {
        std::string flags;
        std::string description;
    };

    struct GeneralHelp
    {
        std::string applicationName;
        std::string description;
        std::string usage;

        std::vector<GeneralCommand> commands;
        std::vector<GeneralFlag> flags;

        std::vector<std::string> exampleUsage;
        std::string documentation;
    };
}

#endif //WEAVE2_GENERALHELP_H
