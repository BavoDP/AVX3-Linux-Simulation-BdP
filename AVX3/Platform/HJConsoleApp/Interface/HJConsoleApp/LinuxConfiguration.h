/// Provides a way for simulated units/nodes to be configured at run time,
/// such as changing the CAN port to point at a certain place.
///
/// Different backends may be used depending on how the simulation is
/// used, such as an INI file for some cases or a command line in others.

#pragma once

#include <stdint.h>
#include <string>
// Includes

// Defines
#define MAX_PATH          260

// Types

class CCmdLineParser;
class CIni;

/// Interface for a source of configuration data.
///
class ConfigurationProvider
{
public:
    /// Gets the requested configuration item.
    ///
    /// @param pclass    the top level class name.  May be NULL for global
    /// @param pname     the name of the entry in the class
    /// @param pinstance the instance name of the class. May be NULL
    ///
    /// @return          the item, or NULL if not found
    ///
    virtual const char* Get(const char* pclass, const char* pname, const char* pinstance) = 0;
};


/// Configuration that comes directly from the command line.
///
/// Items are of the form: -[CLASS][instance].name=Value
///
class CommandLineConfiguration : public ConfigurationProvider
{
public:
    CommandLineConfiguration();
    ~CommandLineConfiguration() {}
    virtual const char* Get(const char* pclass, const char* pname, const char* pinstance);

    void SetArguments(std::string args);
private:
    CCmdLineParser* _pparser;
};

/// Configuration that comes from a INI file.
///
/// The class maps to the section and the name to the key.  If class
/// is NULL then the section 'global' is used.
///
class INIConfiguration : public ConfigurationProvider
{
public:
    INIConfiguration(const char* pfilename);
    ~INIConfiguration() {}
    virtual const char* Get(const char* pclass, const char* pname, const char* pinstance);

private:
    CIni* _pini;
};


/// Provides access to the node-wide runtime configuration.  Uses a
/// provider to actually get values.  By default, bootstraps up first
/// using the command line and then any INI file specified on the
/// command line.
///
/// All items may use \%FOO\% style environment variable expansions.
///
class Configuration
{
public:
	static const void SetCommandLineArguments(const char* args);

    /// Gets the requested configuration item.
    ///
    /// @param pclass    the top level class name.  May be NULL for global
    /// @param pname     the name of the entry in the class
    ///
    /// @return          true if the item exists in the configuraiton, or false if not found
    ///
    static const bool Exists(const char* pclass, const char* pname);

    /// Gets the requested configuration item.
    ///
    /// @param pclass    the top level class name.  May be NULL for global
    /// @param pname     the name of the entry in the class
    /// @param pinstance the instance name of the class. May be NULL
    /// @param pdefault  the default to return if the item was not found
    ///
    /// @return          the item, or the default if not found
    ///
    static const char* Get(const char* pclass, const char* pname, const char* pinstance = nullptr, const char* pdefault = nullptr);

    /// Gets the requested configuration item as an integer.
    ///
    /// @param pclass    the top level class name.  May be NULL for global
    /// @param pname     the name of the entry in the class
    /// @param pinstance the instance name of the class. May be NULL
    /// @param idefault  the default to return if the item was not found
    ///
    /// @return          the item, or the default if not found
    ///
    static int32_t GetInt(const char* pclass, const char* pname, const char* pinstance = nullptr, int32_t idefault =0);

    /// Gets the requested configuration item as an unsigned integer.
    ///
    /// @param pclass    the top level class name.  May be NULL for global
    /// @param pname     the name of the entry in the class
    /// @param pinstance the instance name of the class. May be NULL
    /// @param udefault  the default to return if the item was not found
    ///
    /// @return          the item, or the default if not found
    ///
    static uint32_t GetUInt(const char* pclass, const char* pname, const char* pinstance = nullptr, uint32_t udefault =0);

    /// Gets the requested configuration item as an unsigned long long integer.
    ///
    /// @param pclass       the top level class name.  May be NULL for global
    /// @param pname        the name of the entry in the class
    /// @param pinstance    the instance name of the class. May be NULL
    /// @param ulldefault   the default to return if the item was not found
    ///
    /// @return             the item, or the default if not found
    ///
    static uint64_t GetULLInt(const char* pclass, const char* pname, const char* pinstance = nullptr, uint64_t ulldefault =0uLL);

    /// Returns the executable name of the currently running node, such as
    /// 'CID', 'VCU', 'JCUHousekeeper', 'SDUCommsSimulator', 'SettingsTool',
    /// etc.
    /// Cannot be changed by a ConfigurationProvider.
    ///
    static const char* GetExecutableName();

    /// Returns the 'Simulator App Instance ID Number" - which is a
    /// Configuration-settable number that identifies this instance of a
    /// simulation as being within one 'Unit', and separate to others.
    ///
    static uint8_t GetSimulatorAppInstanceIDNumber()
        { return (uint8_t)Configuration::GetUInt(nullptr, "appnum"); }

    /// Change the provider from the default bootstrapped provider.
    ///
    static void SetProvider(ConfigurationProvider* pprovider);

private:
    static void Bootstrap();
    static char* ExpandEnvironment(const char* pin);

    static bool _initialised;
    static ConfigurationProvider* _pprovider;
    static const char* _exeName;
};
