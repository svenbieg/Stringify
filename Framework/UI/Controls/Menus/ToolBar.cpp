//=============
// ToolBar.cpp
//=============

#include "ToolBar.h"


//===========
// Namespace
//===========

namespace UI::Controls::Menus {


//========
// Common
//========

Handle<ToolBarPanel> ToolBar::AddPanel()
{
return ToolBarPanel::Create(this);
}


//==========================
// Con-/Destructors Private
//==========================

ToolBar::ToolBar(Window* parent):
WrapPanel(parent)
{
Padding.Set(-6, 0, 0, 0);
}

}