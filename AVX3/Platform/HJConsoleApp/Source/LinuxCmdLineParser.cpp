// CmdLineParser.cpp: implementation of the CCmdLineParser class.
//
// Copyright (c) Pavel Antonov, 2002
//
// This code is provided "as is", with absolutely no warranty expressed
// or implied. Any use is at your own risk.
//
//////////////////////////////////////////////////////////////////////

#include "HJConsoleApp/LinuxCmdLineParser.h"
#include "HamRTime/Compatibility.h"
#include <string.h>

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;

// A ugly hack by MLH.  tchar.h doesn't exist under cygwin
#define _T(_x) _x
#define _tcsinc(_a) (_a + 1)

const char CCmdLineParser::m_sDelimeters[] = _T("-/");
const char CCmdLineParser::m_sQuotes[] = _T("\"");    // Can be _T("\"\'"),  for instance
const char CCmdLineParser::m_sValueSep[] = _T(" ="); // Space MUST be in set

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCmdLineParser::CCmdLineParser(const char * sCmdLine)
{
    if(sCmdLine) {
        Parse(sCmdLine);
    }
}

CCmdLineParser::~CCmdLineParser()
{
    m_ValsMap.clear();
}

bool CCmdLineParser::Parse(const char * args) {
    if(!args) return false;

    m_sCmdLine = args;
    m_ValsMap.clear();
    const CCmdLineParser_String sEmpty;

    int nArgs = 0;
    const char * sCurrent = m_sCmdLine.c_str();
    while(true) {
        // /Key:"arg"
        if(strlen(sCurrent) == 0) { break; } // No data left
        const char * sArg = strpbrk(sCurrent, m_sDelimeters);
        if(!sArg) break; // No delimeters found
        sArg++;
        // Key:"arg"
        if(strlen(sArg) == 0) break; // String ends with delimeter
        const char * sVal = strpbrk(sArg, m_sValueSep);
        Trace::WriteLine("%s: %s", "LinuxCmdLineParser.cpp - Parse() - Value:", sVal);
        if(sVal == NULL) { //Key ends command line
            CCmdLineParser_String csKey(sArg);
            m_ValsMap.insert(CValsMap::value_type(csKey, sEmpty));
            break;
        } else if(sVal[0] == _T(' ') || strlen(sVal) == 1 ) { // Key with no value or cmdline ends with /Key:
            CCmdLineParser_String csKey(sArg, sVal - sArg);
            if(!csKey.empty()) { // Prevent /: case
                m_ValsMap.insert(CValsMap::value_type(csKey, sEmpty));
            }
            sCurrent = _tcsinc(sVal);
            continue;
        } else { // Key with value
            CCmdLineParser_String csKey(sArg, sVal - sArg);

            sVal = _tcsinc(sVal);
            // "arg"
            const char* sQuote = strpbrk(sVal, m_sQuotes);
            const char* sEndQuote = NULL;
            if(sQuote == sVal) { // Quoted String
                sQuote = _tcsinc(sVal);
                sEndQuote = strpbrk(sQuote, m_sQuotes);
            } else {
                sQuote = sVal;
                sEndQuote = strchr(sQuote, _T(' '));
            }

            if(sEndQuote == NULL) { // No end quotes or terminating space, take rest of string
                CCmdLineParser_String csVal(sQuote);
                if(!csKey.empty()) { // Prevent /:val case
                    m_ValsMap.insert(CValsMap::value_type(csKey, csVal));
                }
                break;
            } else { // End quote or space present
                if(!csKey.empty()) {    // Prevent /:"val" case
                    CCmdLineParser_String csVal(sQuote, sEndQuote - sQuote);
                    m_ValsMap.insert(CValsMap::value_type(csKey, csVal));
                }
                sCurrent = _tcsinc(sEndQuote);
                continue;
            }
        }

    }

    return (nArgs > 0);
}

CCmdLineParser::CValsMap::const_iterator CCmdLineParser::findKey(const char * sKey) const
{
    return m_ValsMap.find(sKey);
}
// TRUE if "Key" present in command line
bool CCmdLineParser::HasKey(const char * sKey) const {
    CValsMap::const_iterator it = findKey(sKey);
    if(it == m_ValsMap.end()) return false;
    return true;
}

// Is "key" present in command line and have some value
bool CCmdLineParser::HasVal(const char * sKey) const {
    CValsMap::const_iterator it = findKey(sKey);
    if(it == m_ValsMap.end()) return false;
    if(it->second.empty()) return false;
    return true;
}
// Returns value if value was found or NULL otherwise
const char * CCmdLineParser::GetVal(const char * sKey) const {
    CValsMap::const_iterator it = findKey(sKey);
    if(it == m_ValsMap.end()) return NULL;
    // Note that this does allocate a copy (wouldn't need to if this returned a const...), but it doesn't use
    // global new, so it doesn't trigger the SystemHeap Lock detection.
    return strdup(it->second.c_str());
}
// Returns true if value was found
bool CCmdLineParser::GetVal(const char * sKey, CCmdLineParser_String& sValue) const {
    CValsMap::const_iterator it = findKey(sKey);
    if(it == m_ValsMap.end()) return false;
    sValue = it->second;
    return true;
}

CCmdLineParser::POSITION CCmdLineParser::getFirst() const {
    return m_ValsMap.begin();
}
CCmdLineParser::POSITION CCmdLineParser::getNext(POSITION& pos, CCmdLineParser_String& sKey, CCmdLineParser_String& sValue) const {
    if(isLast(pos)) {
        sKey = "";
        return pos;
    } else {
        sKey = pos->first;
        sValue = pos->second;
        pos++;
        return pos;
    }
}
// just helper ;)
bool CCmdLineParser::isLast(POSITION& pos) const {
    return (pos == m_ValsMap.end());
}
