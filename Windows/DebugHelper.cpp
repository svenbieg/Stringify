//=================
// DebugHelper.cpp
//=================

#include "DebugHelper.h"

#ifdef _DEBUG


//=======
// Using
//=======

#include <debugapi.h>


//========
// Common
//========

VOID DebugHelper::Breakpoint()
{
DebugBreak();
}

VOID DebugHelper::Print(LPCSTR msg)
{
OutputDebugStringA(msg);
}

VOID DebugHelper::Print(LPCWSTR msg)
{
OutputDebugStringW(msg);
}

#endif
