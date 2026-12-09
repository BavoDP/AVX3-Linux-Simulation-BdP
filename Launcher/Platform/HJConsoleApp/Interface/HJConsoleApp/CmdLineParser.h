// CmdLineParser.h: interface for the CCmdLineParser class.
//
// Copyright (c) Pavel Antonov, 2002
//
// This code is provided "as is", with absolutely no warranty expressed
// or implied. Any use is at your own risk.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CMDLINEPARSER_H__BE51B7B0_4BC9_44F1_9B88_DF33BE4280DF__INCLUDED_)
#define AFX_CMDLINEPARSER_H__BE51B7B0_4BC9_44F1_9B88_DF33BE4280DF__INCLUDED_

#include <string>
typedef std::string CCmdLineParser_String ;

#include <windows.h>

#include <map>
using std::map;

class CCmdLineParser {
public:
    // The default Compare is std::less<Key> which means that a std::string (allocating) must be created to call find(Key&).
    // std::less<> on the other hand is "transparent" which means no conversion to std::string is required to compare with LPCTSTR,
    // it can Compare them directly (which seems simple enough, but took until C++14).
    // https://en.cppreference.com/w/cpp/utility/functional/less_void
    class CValsMap : public map<CCmdLineParser_String, CCmdLineParser_String, std::less<>> {};
    typedef CValsMap::const_iterator POSITION;
public:
    CCmdLineParser(LPCTSTR sCmdLine = NULL);
    virtual ~CCmdLineParser();

    bool Parse(LPCTSTR sCmdLine);

    std::string getCmdLine() const { return m_sCmdLine; }

    const CValsMap& getVals() const { return m_ValsMap; }

    // Start iterating through keys and values
    POSITION getFirst() const;
    // Get next key-value pair, returns empty sKey if end reached
    POSITION getNext(POSITION& pos, CCmdLineParser_String& sKey, CCmdLineParser_String& sValue) const;
    // just helper ;)
    bool isLast(POSITION& pos) const;

    // TRUE if "Key" present in command line
    bool HasKey(LPCTSTR sKey) const;
    // Is "key" present in command line and have some value
    bool HasVal(LPCTSTR sKey) const;
    // Returns value if value was found or NULL otherwise
    LPCTSTR GetVal(LPCTSTR sKey) const;
    // Returns true if value was found
    bool GetVal(LPCTSTR sKey, CCmdLineParser_String& sValue) const;

private:
    CValsMap::const_iterator findKey(LPCTSTR sKey) const;
private:
    CCmdLineParser_String m_sCmdLine;
    CValsMap    m_ValsMap;

    static const TCHAR m_sDelimeters[];
    static const TCHAR m_sValueSep[];
    static const TCHAR m_sQuotes[];
};

#endif // !defined(AFX_CMDLINEPARSER_H__BE51B7B0_4BC9_44F1_9B88_DF33BE4280DF__INCLUDED_)
