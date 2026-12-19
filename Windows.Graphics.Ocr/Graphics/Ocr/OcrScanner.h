//==============
// OcrScanner.h
//==============

#pragma once


//=======
// Using
//=======

#include "Graphics/Ocr/OcrResult.h"


//===========
// Namespace
//===========

namespace Graphics::Ocr {


//=============
// OCR-Scanner
//=============

class OcrScanner
{
public:
	// Common
	static Handle<OcrResult> ScanImage(Handle<String> Path);
};

}