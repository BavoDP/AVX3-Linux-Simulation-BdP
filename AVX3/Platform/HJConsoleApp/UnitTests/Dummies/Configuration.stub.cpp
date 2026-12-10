/// 
/// Stub of Configuration.cpp, which:
/// Provides a way for simulated modules to be configured at run time,
/// such as changing the CAN port to point at a certain place.
///
/// Different backends may be used depending on how the simulation is
/// used, such as an INI file for some cases or a hash in others.
///
/// @file   StubConfiguration.cpp
/// @date   03/09/15
///

// Includes
#include "HJConsoleApp/Configuration.h"

// Defines

// Types

// External data

// Local data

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

const char* CommandLineConfiguration::Get(const char* pclass, const char* pname, const char* pinstance)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return nullptr;
}


//===================================================================
// INIConfiguration

INIConfiguration::INIConfiguration(const char *pfilename)
{
    (void)pfilename;
}

const char* INIConfiguration::Get(const char* pclass, const char* pname, const char* pinstance)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return nullptr;
}


//===================================================================
// Main Configuration Class

const char* Configuration::Get(const char* pclass, const char* pname, const char* pinstance /*=NULL*/, const char* pdefault /*=NULL*/)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return pdefault;
}

int32_t Configuration::GetInt(const char* pclass, const char* pname, const char* pinstance /*=NULL*/, int32_t idefault /*=0*/)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return idefault;
}

uint32_t Configuration::GetUInt(const char* pclass, const char* pname, const char* pinstance /*=NULL*/, uint32_t udefault /*=0*/)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return udefault;
}

uint64_t Configuration::GetULLInt(const char* pclass, const char* pname, const char* pinstance /*=NULL*/, uint64_t ulldefault /*=0uLL*/)
{
    (void)pclass;
    (void)pname;
    (void)pinstance;
    return ulldefault;
}

const char* Configuration::GetExecutableName()
{
    return nullptr;
}

void Configuration::SetProvider(ConfigurationProvider* pprovider)
{
    (void)pprovider;
}

/// Expands any embedded %FOO% environment variables.
///
char* Configuration::ExpandEnvironment(const char* pin)
{
    (void)pin;
    return nullptr;
}

/// Runs once to initialise and bootstrap the configuration.
///
void Configuration::Bootstrap()
{
    
}
