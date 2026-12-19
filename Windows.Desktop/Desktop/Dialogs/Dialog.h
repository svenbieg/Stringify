//==========
// Dialog.h
//==========

#pragma once


//=======
// Using
//=======

#include "UI/Overlapped.h"


//===========
// Namespace
//===========

namespace Desktop::Dialogs {


//========
// Dialog
//========

class Dialog: public UI::Overlapped
{
public:
	// Common
	INT Show();

protected:
	// Con-/Destructors
	Dialog();

	// Common
	LRESULT HandleMessage(UINT Message, WPARAM WParam, LPARAM LParam)override;

private:
	// Common
	VOID Center();
	BOOL m_Visible;
};

}