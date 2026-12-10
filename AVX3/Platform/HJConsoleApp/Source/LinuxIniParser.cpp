///////////////////////////////////////////////////////////////////
//                 IniParser.cpp
//
// "CIni" is a simple API wrap class used for ini file access.
// The purpose of this class is to make ini file access more
// convenient than direct API calls.
//
// This file is distributed "as is" and without any expressed or implied
// warranties. The author holds no responsibilities for any possible damages
// or loss of data that are caused by use of this file. The user must assume
// the entire risk of using this file.
//
// 7/08/2002    Bin Liu
//
// Update history:
//
//  7/08/2002 -- Initial release.
//  7/14/2002 -- Added "IncreaseInt" and "AppendString"
//  9/02/2002 -- Added "removeProfileSection" and "RemoveProfileEntry"
//  2/09/2003 -- The class has been made unicode-compliant
// 11/04/2003 -- Integrated MFC support, added in new member functions
//               for accessing arrays.
// 11/08/2003 -- Fixed "GetString" and "GetPathName" method, changed parameter
//               from "LPSTR" to "char *"
// 11/10/2003 -- Renamed method "GetKeys" to "GetKeyLines",
//               Added method "GetKeyNames"
//               Added parameter "bTrimString" to method "GetArray"
// 11/14/2003 -- Use "__AFXWIN_H__" instead of "_AFXDLL" to determine MFC presence
//               Removed length limit on "m_pszPathName"
//               Removed "GetStruct" and "WriteStruct"
//               Added "GetDataBlock", "WriteDataBlock", "AppendDataBlock"
//               Added "GetChar" and "WriteChar"
//
///////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////
// Cini Class Implementation
/////////////////////////////////////////////////////////////////////////////////

#include "HJConsoleApp/LinuxIniParser.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Math/Math.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define DEF_PROFILE_NUM_LEN        64 // numeric string length, could be quite long for binary format
#define DEF_PROFILE_THRESHOLD    512 // temporary string length
#define DEF_PROFILE_DELIMITER    _T(",") // default string delimiter
#define DEF_PROFILE_TESTSTRING    _T("{63788286-AE30-4D6B-95DF-3B451C1C79F9}") // Uuid for internal use

// A ugly hack by MLH.  tchar.h doesn't exist under cygwin
#define _T(_x) _x

// struct used to be passed to __KeyPairProc as a void * parameter
struct STR_LIMIT
{
    char * lpTarget;
    unsigned int dwRemain;
    unsigned int dwTotalCopied;
};

/////////////////////////////////////////////////////////////////////////////////
// Constructors & Destructor
/////////////////////////////////////////////////////////////////////////////////
CIni::CIni()
{
    m_pszPathName = nullptr;
}

CIni::CIni(const char * lpPathName)
{
    m_pszPathName = nullptr;
  //  SetPathName(lpPathName);
}

CIni::~CIni()
{
    if (m_pszPathName != nullptr)
        delete [] m_pszPathName;
}

/////////////////////////////////////////////////////////////////////////////////
// Ini File Path Access
/////////////////////////////////////////////////////////////////////////////////



// Retrieve ini file path name
unsigned int CIni::GetPathName(char * lpBuffer, unsigned int dwBufSize) const
{
    *lpBuffer = _T('\0');
    unsigned int dwLen = 0;
    if (lpBuffer != nullptr)
    {
        HamJet::RTE::Utilities::StringHelper::Format( lpBuffer, dwBufSize, m_pszPathName );
        dwLen = (unsigned int)strlen(lpBuffer);
    }
    else
    {
        // just calculate the required buffer int
        dwLen = (unsigned int)strlen(m_pszPathName);
    }
    return dwLen;
}

/////////////////////////////////////////////////////////////////////////////////
// Primitive Data Type Access
/////////////////////////////////////////////////////////////////////////////////

// Get a signed integral value
int CIni::GetInt(const char * lpSection, const char * lpKey, int nDefault, int nBase) const
{
    char sz[DEF_PROFILE_NUM_LEN + 1] = _T("");
    //GetString(lpSection, lpKey, sz, DEF_PROFILE_NUM_LEN);
    return *sz == _T('\0') ? nDefault : (int)sz;
}

// Get an unsigned integral value
unsigned int CIni::GetUInt(const char * lpSection, const char * lpKey, unsigned int nDefault, int nBase) const
{
    char sz[DEF_PROFILE_NUM_LEN + 1] = _T("");
    //GetString(lpSection, lpKey, sz, DEF_PROFILE_NUM_LEN);
    return *sz == _T('\0') ? nDefault : (unsigned int)sz;
}

// Get a boolean value
bool CIni::GetBool(const char * lpSection, const char * lpKey, bool bDefault) const
{
    char sz[DEF_PROFILE_NUM_LEN + 1] = _T("");
//    GetString(lpSection, lpKey, sz, DEF_PROFILE_NUM_LEN);
    return false; //StringToBool(sz, bDefault);
}

// Get a double floating value
double CIni::GetDouble(const char * lpSection, const char * lpKey, double fDefault) const
{
    char sz[DEF_PROFILE_NUM_LEN + 1] = _T("");
    //GetString(lpSection, lpKey, sz, DEF_PROFILE_NUM_LEN);
    return *sz == _T('\0') ? fDefault : 0.0;
}


// Write a double floating value to the ini file
//bool CIni::WriteDouble(const char * lpSection, const char * lpKey, double fValue, int nPrecision) const
//{
//    char szFmt[16] = _T("%f");
//
//    if ( nPrecision > 0 )
//    {
//        HamJet::RTE::Utilities::StringHelper::Format( szFmt, 16, _T( "%%.%df" ), nPrecision );
//    }
//
//    char szValue[DEF_PROFILE_NUM_LEN + 1] = _T("");
//    HamJet::RTE::Utilities::StringHelper::Format( szValue, 16, szFmt, fValue );
//    return WriteString(lpSection, lpKey, szValue);
//}

char CIni::GetChar(const char * lpSection, const char * lpKey, char cDefault) const
{
    char sz[2] = _T("");
//    GetString(lpSection, lpKey, sz, 1);
    return *sz == _T('\0') ? cDefault : sz[0];
}


