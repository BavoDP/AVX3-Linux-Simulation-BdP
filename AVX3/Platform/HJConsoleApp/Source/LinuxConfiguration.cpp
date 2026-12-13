/// Provides a way for simulated modules to be configured at run time,
/// such as changing the CAN port to point at a certain place.
///
/// Different backends may be used depending on how the simulation is
/// used, such as an INI file for some cases or a hash in others.
///

// Includes
#include "HJConsoleApp/LinuxConfiguration.h"

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <unistd.h>
#include <limits.h>
#include <cstring>
#include <wordexp.h>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Utilities/StringHelper.h"

#include "HJConsoleApp/LinuxCmdLineParser.h"
#include "HJConsoleApp/LinuxIniParser.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;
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
}

void CommandLineConfiguration::SetArguments(std::string args)
{
    Trace::WriteLine("%s: %s", "LinuxConfiguration.cpp - CommandLineCOnfiguration() - args:", args.c_str());
    _pparser = new CCmdLineParser(args.c_str());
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
   // _pini->GetString(section, pname, buffer, sizeof(buffer));

    if (strlen(buffer) > 0)
    {
        return strdup(buffer);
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
        //else
        //{
        //    return ExpandEnvironment(pgot);
        //}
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
        //else
        //{
        //    pgot = ExpandEnvironment(pgot);

        //    // Convert to an integer
        //    char *pend;

        //    // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
        //    long value = strtol(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

        //    if (pend != pgot + strlen(pgot))
        //    {
        //        // The value wasn't parsed correctly.  Assert so you catch it.
        //        _DEBUG_ASSERT_(false);

        //        return idefault;
        //    }
        //    else
        //    {
        //        return (int32_t )value;
        //    }
        //}
    }
}

const void Configuration::SetCommandLineArguments(std::string args)
{
	Bootstrap();
	if (_pprovider != nullptr)
	{
		delete _pprovider;
	}
	_pprovider = new CommandLineConfiguration();
	static_cast<CommandLineConfiguration*>(_pprovider)->SetArguments(args);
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
        //else
        //{
        //    pgot = ExpandEnvironment(pgot);

        //    // Convert to an integer
        //    char *pend;

        //    // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
        //    unsigned long value = strtoul(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

        //    if (pend != pgot + strlen(pgot))
        //    {
        //        // The value wasn't parsed correctly.  Assert so you catch it.
        //        _DEBUG_ASSERT_(false);

        //        return udefault;
        //    }
        //    else
        //    {
        //        return (uint32_t )value;
        //    }
        //}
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
        //else
        //{
        //    pgot = ExpandEnvironment(pgot);

        //    // Convert to a 64-bit integer
        //    char *pend;

        //    // Detect hexadecimal numbers, otherwise assume decimal (we NEVER use octal)
        //    unsigned long long value = strtoull(pgot, &pend, pgot[1] == 'x' || pgot[1] == 'X' ? 0 : 10);

        //    if (pend != pgot + strlen(pgot))
        //    {
        //        // The value wasn't parsed correctly.  Assert so you catch it.
        //        _DEBUG_ASSERT_(false);

        //        return ulldefault;
        //    }
        //    else
        //    {
        //        return (uint64_t )value;
        //    }
        //}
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

// Replicates Windows ExpandEnvironmentStringsA behavior
size_t ExpandEnvironmentStringsLinux(const char* src, char* dst, size_t dstSize) {
    if (!src) return 0;

    wordexp_t p;
    // WRDE_NOCMD disables command substitution (e.g., $(rm -rf)) for security
    int result = wordexp(src, &p, WRDE_NOCMD);

    if (result != 0) {
        // Fallback: copy original string if expansion fails (e.g., syntax error)
        size_t len = std::strlen(src);
        if (dst && dstSize > 0) {
            std::strncpy(dst, src, dstSize - 1);
            dst[dstSize - 1] = '\0';
        }
        return len + 1;
    }

    // Calculate total required length (joining expanded words with spaces)
    size_t requiredLen = 0;
    for (size_t i = 0; i < p.we_wordc; ++i) {
        requiredLen += std::strlen(p.we_wordv[i]);
        if (i + 1 < p.we_wordc) requiredLen += 1; // Space separator
    }

    // Copy to destination buffer if large enough
    if (dst && dstSize > requiredLen) {
        dst[0] = '\0';
        for (size_t i = 0; i < p.we_wordc; ++i) {
            std::strcat(dst, p.we_wordv[i]);
            if (i + 1 < p.we_wordc) std::strcat(dst, " ");
        }
    }

    wordfree(&p);
    return requiredLen + 1; // Return required buffer size including null terminator
}

/// Expands any embedded %FOO% environment variables.
///
char* Configuration::ExpandEnvironment(const char* pin)
{
    char expanded[MAX_PATH];

    size_t required = ExpandEnvironmentStringsLinux(pin, expanded, sizeof(expanded));

    return strdup(expanded);
}

// Mimics GetModuleFileName(NULL, lpFilename, nSize)
size_t GetExecutablePath(char* lpFilename, size_t nSize) {
    if (!lpFilename || nSize == 0) return 0;

    // readlink does NOT null-terminate the string, so reserve 1 byte for '\0'
    ssize_t len = readlink("/proc/self/exe", lpFilename, nSize - 1);

    if (len == -1) {
        lpFilename[0] = '\0';
        return 0; // Error occurred (check errno)
    }

    lpFilename[len] = '\0'; // Manually null-terminate
    return static_cast<size_t>(len);
}

void PathStripPath(char* pszPath) {
    if (!pszPath) return;

    // Find the last forward slash (standard on Linux)
    char* lastSlash = std::strrchr(pszPath, '/');

    // If a slash was found, shift the substring after it to the beginning
    if (lastSlash != nullptr) {
        // +1 to skip the '/' itself; +1 in length to include the null terminator '\0'
        std::memmove(pszPath, lastSlash + 1, std::strlen(lastSlash + 1) + 1);
    }
}

// Removes the file extension from a path in-place, similar to Win32 PathRemoveExtensionA
void PathRemoveExtension(char* path) {
    if (!path) return;

    // Find the last directory separator (Linux uses '/')
    char* lastSlash = std::strrchr(path, '/');

    // Start searching for the dot after the last slash (or from the start if no slash)
    char* searchStart = lastSlash ? lastSlash + 1 : path;

    // Find the last dot in the filename
    char* lastDot = std::strrchr(searchStart, '.');

    // Truncate the string at the dot (ignore leading dots like ".bashrc")
    if (lastDot && lastDot != searchStart) {
        *lastDot = '\0';
    }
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

            uint32_t count = GetExecutablePath(name, sizeof(name));

            _DEBUG_ASSERT_(count < sizeof(name));

            PathStripPath(name);
            PathRemoveExtension(name);

            _exeName = strdup(name);
        }

        Trace::WriteLine("%s: %s", "LinuxCOnfiguration.cpp - Bootstrap - _exeName", _exeName);

        // Use a command line parser to try to load an INI file
        //CommandLineConfiguration* command = new CommandLineConfiguration();
        //const char* iniName;

        //iniName = command->Get(nullptr, "ini", NULL);

        //if (iniName != nullptr)
        //{
        //    // Found the INI file.  Use it.
        //    SetProvider(new INIConfiguration(ExpandEnvironment(iniName)));
        //}
        //else
        //{
        //    // Fall back to the command line.
        //    SetProvider(command);
        //}

        _initialised = true;
    }
}
