#pragma once 
#include "guiglobal.h"
#include "../guiframewindow.h"

class GuiPainterPrivate
{

public:
	GuiPainterPrivate( GuiFrameWindow* win );
	virtual ~GuiPainterPrivate();

	void updatePainter( );

	GuiFrameWindow* frameWindow = nullptr;
	Graphics* graphics = nullptr;
	HBITMAP hBitmap = nullptr;
	HBITMAP hOldBitmap = nullptr;
	HDC hMemDc;
	Rect oldClipRect;

private:
	void clearPainter();
};

