/*----------------------
   STRLIB.H header file
  ----------------------*/

#ifdef __cplusplus
#define EXPORT extern "C" __declspec (dllexport)
#else
#define EXPORT __declspec (dllexport)
#endif

     // The maximum number of strings STRLIB will store and their lengths

#define MAX_STRINGS 256
#define MAX_LENGTH  64

     // Callback function types for ANSI and Unicode strings

typedef BOOL (CALLBACK * GETSTRCBA) (PCSTR, PVOID) ;
typedef BOOL (CALLBACK * GETSTRCBW) (PCWSTR, PVOID) ;

     // Each function has ANSI and Unicode versions

EXPORT BOOL CALLBACK AddStringA (PCSTR) ;
EXPORT BOOL CALLBACK AddStringW (PCWSTR) ;

EXPORT BOOL CALLBACK DeleteStringA (PCSTR) ;
EXPORT BOOL CALLBACK DeleteStringW (PCWSTR) ;

EXPORT int CALLBACK GetStringsA (GETSTRCBA, PVOID) ;
EXPORT int CALLBACK GetStringsW (GETSTRCBW, PVOID) ;

     // Use the correct version depending on the UNICODE identifier

#ifdef UNICODE
#define GETSTRCB     GETSTRCBW
#define AddString    AddStringW
#define DeleteString DeleteStringW
#define GetStrings   GetStringsW
#else
#define GETSTRCB     GETSTRCBA
#define AddString    AddStringA
#define DeleteString DeleteStringA
#define GetStrings   GetStringsA
#endif
