///////////////////////////////////////////////////////////////////
//                 IniParser.h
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
//               Added "Gechar" and "WriteChar"
//
///////////////////////////////////////////////////////////////////

#ifndef __INI_H__
#define __INI_H__

// Number bases
#define BASE_OCTAL            8
#define BASE_DECIMAL        10
#define BASE_HEXADECIMAL    16

//---------------------------------------------------------------
//        Callback Function Type Definition
//---------------------------------------------------------------
// The callback function used for parsing a "double-null terminated string".
// When called, the 1st parameter passed in will store the newly extracted sub
// string, the 2nd parameter is a 32-bit user defined data, this parameter can
// be NULL. The parsing will terminate if this function returns zero. To use
// the callback, function pointer needs to be passed to "CIni::ParseDNTString".
//typedef bool (CALLBACK *SUBSTRPROC)(const char *, void *);

class CIni
{
public:

    //-----------------------------------------------------------
    //    Constructors & Destructor
    //-----------------------------------------------------------
    CIni(); // Default constructor
    CIni(const char * lpPathName); // Construct with a given file name
    virtual ~CIni();

    //-----------------------------------------------------------
    //    Ini File Path Name Access
    //-----------------------------------------------------------
    void SetPathName(const char * lpPathName); // Specify a new file name
    unsigned int GetPathName(char * lpBuffer, unsigned int dwBufSize) const; // Retrieve current file name

    //------------------------------------------------------------
    //    String Access
    //------------------------------------------------------------
    //unsigned int GetString(const char * lpSection, const char * lpKey, char * lpBuffer, unsigned int dwBufSize, const char * lpDefault = nullptr) const;
    //bool WriteString(const char * lpSection, const char * lpKey, const char * lpValue) const;

    // Read a string from the ini file, append it with another string then write it
    // back to the ini file.
    //bool AppendString(const char * Section, const char * lpKey, const char * lpString) const;

    //------------------------------------------------------------
    //    Primitive Data Type Access
    //------------------------------------------------------------
    int GetInt(const char * lpSection, const char * lpKey, int nDefault, int nBase = BASE_DECIMAL) const;
//    bool WriteInt(const char * lpSection, const char * lpKey, int nValue, int nBase = BASE_DECIMAL) const;

    unsigned int GetUInt(const char * lpSection, const char * lpKey, unsigned int nDefault, int nBase = BASE_DECIMAL) const;
  //  bool WriteUInt(const char * lpSection, const char * lpKey, unsigned int nValue, int nBase = BASE_DECIMAL) const;

    bool GetBool(const char * lpSection, const char * lpKey, bool bDefault) const;
    //bool Writebool(const char * lpSection, const char * lpKey, bool bValue) const;

    double GetDouble(const char * lpSection, const char * lpKey, double fDefault) const;
    //bool WriteDouble(const char * lpSection, const char * lpKey, double fValue, int nPrecision = -1) const;

    char GetChar(const char * lpSection, const char * lpKey, char cDefault) const;
   // bool WriteChar(const char * lpSection, const char * lpKey, char c) const;

protected:


    //------------------------------------------------------------
    //    Member Data
    //------------------------------------------------------------
    char * m_pszPathName; // Stores path of the associated ini file
};

#endif // #ifndef __INI_H__
