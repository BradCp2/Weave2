//
// Created by mrble on 27/11/2026.
//

#ifndef WEAVE2_COMMANDHELP_H
#define WEAVE2_COMMANDHELP_H

#include <string>
#include <vector>

namespace weave::commands::data
{
    struct HelpArgument {
        std::string name;
        std::string description;
        bool required = true;
    };

    struct HelpFlag {
        std::string flags;
        std::string description;
    };

    struct CommandHelp {
        std::string name;
        std::string description;
        std::string usage;

        std::vector<HelpArgument> arguments;
        std::vector<HelpFlag> flags;
        std::vector<std::string> exampleUsage;
    };
}

#endif //WEAVE2_COMMANDHELP_H
