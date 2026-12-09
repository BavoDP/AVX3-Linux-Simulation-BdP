// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include <ctype.h>

int
(isalpha)(int c)
{
  return ('A' <= (unsigned)c && (unsigned)c <= 'Z') ||
	 ('a' <= (unsigned)c && (unsigned)c <= 'z');
}

int
(isupper)(int c)
{
  return 'A' <= (unsigned)c && (unsigned)c <= 'Z';
}

int
(islower)(int c)
{
  return 'a' <= (unsigned)c && (unsigned)c <= 'z';
}

int
(isdigit)(int c)
{
  return '0' <= (unsigned)c && (unsigned)c <= '9';
}

int
(isxdigit)(int c)
{
  return ('0' <= (unsigned)c && (unsigned)c <= '9') ||
	 ('a' <= (unsigned)c && (unsigned)c <= 'f') ||
	 ('A' <= (unsigned)c && (unsigned)c <= 'F');
}

int
(isspace)(int c)
{
  return (0x09 <= (unsigned)c && (unsigned)c <= 0x0d) || ((unsigned)c == ' ');
}

int
(ispunct)(int c)
{
  return ('!' <= (unsigned)c && (unsigned)c <= '/') ||
         (':' <= (unsigned)c && (unsigned)c <= '@') ||
	 ('[' <= (unsigned)c && (unsigned)c <= '`') ||
	 ('{' <= (unsigned)c && (unsigned)c <= '~');
}

int
(isalnum)(int c)
{
  return ('A' <= (unsigned)c && (unsigned)c <= 'Z') ||
	 ('a' <= (unsigned)c && (unsigned)c <= 'z') ||
	 ('0' <= (unsigned)c && (unsigned)c <= '9');
}

int
(isprint)(int c)
{
  return (unsigned)c >= 0x20 && c != 0x7F;
}

int
(isgraph)(int c)
{
  return (unsigned)c > 0x20 && c != 0x7F;
}

int
(iscntrl)(int c)
{
  return (unsigned)c < 0x20 || c == 0x7F;
}

int
(tolower)(int c)
{
  return (unsigned char)'A' <= (unsigned char)c && (unsigned char)c <= (unsigned char)'Z' ? c + ('a' - 'A') : c;
}

int
(toupper)(int c)
{
  return (unsigned char)'a' <= (unsigned char)c && (unsigned char)c <= (unsigned char)'z' ? c + ('A' - 'a') : c;
}

int
(isblank)(int c)
{
  return c == ' ' || c == '\t';
}
