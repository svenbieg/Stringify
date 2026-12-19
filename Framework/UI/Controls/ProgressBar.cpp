//=================
// ProgressBar.cpp
//=================

#include "ProgressBar.h"


//=======
// Using
//=======

using namespace Graphics;


//===========
// Namespace
//===========

namespace UI::Controls {


//========
// Common
//========

Handle<Brush> ProgressBar::GetBorderBrush()
{
return m_Theme->BorderBrush;
}


//==========================
// Con-/Destructors Private
//==========================

ProgressBar::ProgressBar(Window* parent):
Panel(parent)
{
MinSize.Set(0, 14);
}

}