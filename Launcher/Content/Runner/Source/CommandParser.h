#pragma once

#include <Windows.h>
#include <functional>
#include <map>
#include <stdint.h>
#include <string>

#include "HamRTime/Extensions/Blocking/Win32Reactor.h"
#include "HamRTime/Extensions/Comms/Win32ClientPipe.h"

namespace HamJet::Runner
{
    enum class Commands : unsigned int
    {
        COMMAND_NULL = 0,
        COMMAND_RUN,
        COMMAND_STOP,
        COMMAND_SET,
        COMMAND_SHOW,
        COMMAND_HIDE,
        COMMAND_APP_DIED,
        COMMAND_LAST
    };

    class Command
    {
    public:
        static const int MaxArgLength = 1000;
        static const int MaxVerbLength = 5;
        static const int MaxLineLength = MaxArgLength + MaxVerbLength;

        Commands Verb;
        char Arg[MaxArgLength];
    };

    typedef void(*HandlerFunction)(Command);

    class CommandParser : public HamJet::RTE::Comms::DataHandler
    {
    public:
        CommandParser()
        {
            // start with the 'Reverse Map' as far as parsing is concerned
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_NULL)] = "null";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_RUN)] = "run";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_STOP)] = "stop";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_SET)] = "set";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_SHOW)] = "show";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_HIDE)] = "hide";
            _preverseMap[static_cast<unsigned int>(Commands::COMMAND_APP_DIED)] = "died";

            // now generate the map of command strings to 'Commands' enum
            // map["<commandname>"] = tuple{ Commands::<commandenum>, <takes arguments>}
            _commandMap[_preverseMap[static_cast<unsigned int>(Commands::COMMAND_RUN)]] = std::make_tuple(Commands::COMMAND_RUN, true);
            _commandMap[_preverseMap[static_cast<unsigned int>(Commands::COMMAND_STOP)]] = std::make_tuple(Commands::COMMAND_STOP, false);
            _commandMap[_preverseMap[static_cast<unsigned int>(Commands::COMMAND_SET)]] = std::make_tuple(Commands::COMMAND_SET, true);
            _commandMap[_preverseMap[static_cast<unsigned int>(Commands::COMMAND_SHOW)]] = std::make_tuple(Commands::COMMAND_SHOW, false);
            _commandMap[_preverseMap[static_cast<unsigned int>(Commands::COMMAND_HIDE)]] = std::make_tuple(Commands::COMMAND_HIDE, false);


        };

        int Start(char* ppipeName, std::function<void(Command*)> commandHandler);
        void Send(Commands* pverb, DWORD error);
        bool Dispatch(HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count) override;
        void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override
        {
            // Not used
        }

        static const int MaxPipeNameLength = 100;
        HamJet::RTE::Blocking::Reactor* _ppipeReactor;

    private:
        DWORD ReadLineFromPipe();
        int ParseLine();

        HamJet::RTE::Comms::ClientPipe* _pcommandPipe;
        char _cmdline[Command::MaxLineLength];
        Command _cmd;

        std::function<void(Command*)> _commandHandler;
        std::map<std::string, std::tuple<Commands, bool>> _commandMap;
        const char* _preverseMap[static_cast<unsigned int>(Commands::COMMAND_LAST)];
        HANDLE _receiveFromPipeThread;

    };
}