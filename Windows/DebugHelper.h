//===============
// DebugHelper.h
//===============

#pragma once


//=======
// Using
//=======

#include "StringClass.h"


//==============
// Debug-Helper
//==============

#ifdef _DEBUG

class DebugHelper
{
public:
	// Common
	static VOID Breakpoint();
	static VOID Print(LPCSTR Message);
	static VOID Print(LPCWSTR Message);
	template <class... args_t> static VOID Print(LPCSTR Format, args_t... Arguments)
		{
		auto msg=String::Create(Format, Arguments...);
		Print(msg->Begin());
		}
};

#else

class DebugHelper
{
public:
	// Common
	inline VOID Breakpoint() {};
	inline VOID Print(LPCSTR) {};
	inline VOID Print(LPCWSTR) {};
	template <class... args_t> static VOID Print(LPCSTR Format, args_t... Arguments) {};
};

#endif
