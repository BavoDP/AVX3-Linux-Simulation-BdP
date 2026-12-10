/// Provides a way for simulated modules to be configured at run time,
/// such as changing the CAN port to point at a certain place.
///
/// Different backends may be used depending on how the simulation is
/// used, such as an INI file for some cases or a hash in others.
///

// Includes
#include "HJConsoleApp/Configuration.h"

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include <shlwapi.h>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Utilities/StringHelper.h"

#include "HJConsoleApp/CmdLineParser.h"
#include "HJConsoleApp/IniParser.h"

// Defines

// Types

// External data

// Local data
ConfigurationProvider* Configuration::_pprovider;
const char* Configuration::_exeName;
bool Configuration::_initialised;


// Constant data

// Global data

// Macros

// External Functions

// Local Functions

//===================================================================
// CommandLineConfiguration

CommandLineConfiguration::CommandLineConfiguration()
{
    _pparser = new CCmdLineParser(::GetCommandLine());
}

const char* CommandLineConfiguration::Get(const char* pclass, const char* pname, const char* pinstance)
{
    char name[MAX_PATH];

    if (pclass == nullptr)
    {
        if (pinstance == nullptr)
        {
            HamJet::RTE::Utilities::StringHelper::Format( name, MAX_PATH, "%s", pname );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Format( name, MAX_PATH, "%s%s", pname, pinstance );
        }
    }
    else
    {
        if (pinstance == nullptr)
        {
            HamJet::RTE::Utilities::StringHelper::Format( name, MAX_PATH, "%s.%s", pclass, pname );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Format( name, MAX_PATH, "%s%s.%s", pclass, pinstance, pname );
        }
    }

    return _pparser->GetVal(name);
}


//===================================================================
// INIConfiguration

INIConfiguration::INIConfiguration(const char *pfilename)
{
    _pini = new CIni(pfilename);
}

const char* INIConfiguration::Get(const char* pclass, const char* pname, const char* pinstance)
{
    if (pclass == nullptr)
    {
        pclass = "global";
    }

    char section[MAX_PATH];

    if (pinstance == nullptr)
    {
        HamJet::RTE::Utilities::StringHelper::Format( section, MAX_PATH, pclass );
    }
    else
    {
        HamJet::RTE::Utilities::StringHelper::Format( section, MAX_PATH, "%s%s", pclass, pinstance );
    }

    char buffer[MAX_PATH] = "";
    _pini->GetString(section, pname, buffer, sizeof(buffer));

    if (strlen(buffer) > 0)
    {
        return _strdup(buffer);
    }
    return nullptr;
}


//===================================================================
// Main Configuration Class

const bool Configuration::Exists(const char* pclass, const char* pname)
{
    Bootstrap();

    if (_pprovider == nullptr)
    {
        return false;
    }
    else
    {
        const char* pgot = _pprovider->Get(pclass, pname, nullptr);

        return (pgot != nullptr);
    }
}

const char* Configuration::Get(const char* pclass, const char* pname, const char* pinstance /*=nullptr*/, const char* pdefault /*=NULL*/)
{
    Bootstrap();

    if (_pprovider == nullptr)
    {
        return pdefault;
    }
    else
    {
        const char* pgot = _pprovider->Get(pclass, pname, pinstance);

        if (pgot == nullptr)
        {
            return pdefault;
        }
        else
        {
            return ExpandEnvironment(pgot);
        }
    }
}

int32_t Configuration::GetInt(const char* pclass, const char* pname, const char* pinstance /*=nullptr*/, int32_t idefault /*=0*/)
{
    Bootstrap();

    if (_pprovider == nullptr)
    {
        return idefault;
    }
    else
    {
        const char* pgot = _pprovider->Get(pclass, pname, pinstance);

        if (pgot == nullptr)
        {
            return idefault;
        }
        else
        {
            pgot = ExpandEnvironment(pgot);

            // Convert to an integer
            char *pend;

            // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
            long value = strtol(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

            if (pend != pgot + strlen(pgot))
            {
                // The value wasn't parsed correctly.  Assert so you catch it.
                _DEBUG_ASSERT_(false);

                return idefault;
            }
            else
            {
                return (int32_t )value;
            }
        }
    }
}

uint32_t Configuration::GetUInt(const char* pclass, const char* pname, const char* pinstance /*=nullptr*/, uint32_t udefault /*=0*/)
{
    Bootstrap();

    if (_pprovider == nullptr)
    {
        return udefault;
    }
    else
    {
        const char* pgot = _pprovider->Get(pclass, pname, pinstance);

        if (pgot == nullptr)
        {
            return udefault;
        }
        else
        {
            pgot = ExpandEnvironment(pgot);

            // Convert to an integer
            char *pend;

            // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
            unsigned long value = strtoul(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

            if (pend != pgot + strlen(pgot))
            {
                // The value wasn't parsed correctly.  Assert so you catch it.
                _DEBUG_ASSERT_(false);

                return udefault;
            }
            else
            {
                return (uint32_t )value;
            }
        }
    }
}

uint64_t Configuration::GetULLInt(const char* pclass, const char* pname, const char* pinstance /*=nullptr*/, uint64_t ulldefault /*=0uLL*/)
{
    Bootstrap();

    if (_pprovider == nullptr)
    {
        return ulldefault;
    }
    else
    {
        const char* pgot = _pprovider->Get(pclass, pname, pinstance);

        if (pgot == nullptr)
        {
            return ulldefault;
        }
        else
        {
            pgot = ExpandEnvironment(pgot);

            // Convert to a 64-bit integer
            char *pend;

            // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
            unsigned long long value = strtoull(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

            if (pend != pgot + strlen(pgot))
            {
                // The value wasn't parsed correctly.  Assert so you catch it.
                _DEBUG_ASSERT_(false);

                return ulldefault;
            }
            else
            {
                return (uint64_t )value;
            }
        }
    }
}

const char* Configuration::GetExecutableName()
{
    Bootstrap();

    return _exeName;
}

void Configuration::SetProvider(ConfigurationProvider* pprovider)
{
    if (_pprovider != nullptr)
    {
        delete _pprovider;
    }

    _pprovider = pprovider;
}

/// Expands any embedded %FOO% environment variables.
///
char* Configuration::ExpandEnvironment(const char* pin)
{
    char expanded[MAX_PATH];

    ExpandEnvironmentStrings(pin, expanded, sizeof(expanded));

    return _strdup(expanded);
}

/// Runs once to initialise and bootstrap the configuration.
///
void Configuration::Bootstrap()
{
    if (!_initialised)
    {
        // Create the Executable name
        {
            char name[MAX_PATH];

            uint32_t count = GetModuleFileName(nullptr, name, sizeof(name));

            _DEBUG_ASSERT_(count < sizeof(name));

            PathStripPath(name);
            PathRemoveExtension(name);

            _exeName = _strdup(name);
        }

        // Use a command line parser to try to load an INI file
        CommandLineConfiguration* command = new CommandLineConfiguration();
        const char* iniName;

        iniName = command->Get(nullptr, "ini", NULL);

        if (iniName != nullptr)
        {
            // Found the INI file.  Use it.
            SetProvider(new INIConfiguration(ExpandEnvironment(iniName)));
        }
        else
        {
            // Fall back to the command line.
            SetProvider(command);
        }

        _initialised = true;
    }
}
