#include <stdio.h>
#include <Windows.h>

#include "CommandParser.h"

namespace HamJet {
namespace Runner
{
    using namespace HamJet::RTE;

    int CommandParser::Start(char* ppipeName, std::function<void(Command*)> commandHandler)
    {
        _commandHandler = commandHandler;
        _ppipeReactor = new Blocking::Reactor();
        _pcommandPipe = new Comms::ClientPipe(ppipeName, this, nullptr);
        _ppipeReactor->Add(_pcommandPipe);
        _ppipeReactor->Run();
        return 0;
    }

    bool CommandParser::Dispatch(Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count)
    {
        memcpy(_cmdline, pbuffer, count);
        _cmdline[count] = '\0';
        ParseLine();
        _commandHandler(&_cmd);
        return 0;
    }

    void CommandParser::Send(Commands* pverb, DWORD error)
    {
        char response[40];
        sprintf_s(response, 40, "%s %u", _preverseMap[static_cast<unsigned int>(*pverb)], error);
        _pcommandPipe->Write((const uint8_t *)(&response), strlen(response));
    }

    int CommandParser::ParseLine()
    {
        std::string command = _cmdline;
        printf( "CMDLINE:[%s]\r\n", _cmdline );
        std::string verb = command.substr(0, command.find(" "));
        std::string args = command.substr(command.find(" ") + 1);
        std::map<std::string, std::tuple<Commands, bool>>::const_iterator mappedValue = _commandMap.find(verb);
        if (mappedValue == _commandMap.end())
        {
            printf("Couldn't parse command \'%s\'\n", verb.c_str());
            _cmd.Verb = Commands::COMMAND_NULL;
            return 0;
        }
        _cmd.Verb = std::get<0>(mappedValue->second);
        if (std::get<1>(mappedValue->second))
        {
            // takes an argument
            args._Copy_s(_cmd.Arg, sizeof(_cmd.Arg), Command::MaxLineLength);
            _cmd.Arg[args.length()] = '\0';
            printf( "ARG:[%s]\r\n", _cmd.Arg );
        }
        else
        {
            // make sure old args don't get repeated for this new command!
            _cmd.Arg[0] = '\0';
        }
        return 1;
    }

}
}