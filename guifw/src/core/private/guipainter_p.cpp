#pragma once 
#include "guipainter_p.h"

GuiPainterPrivate::GuiPainterPrivate( GuiFrameWindow* win )
: frameWindow( win )
, graphics( NULL )
{
	
}

GuiPainterPrivate::~GuiPainterPrivate()
{
	
}

void GuiPainterPrivate::updatePainter()
{
	if ( frameWindow == NULL || !IsWindow(frameWindow->hwnd()))
	{
		return;
	}

	clearPainter();
	
	//Bitmap* memoryBitmap = new Bitmap( frameWindow->width(), frameWindow->height() );
	//graphics = Graphics::FromImage( memoryBitmap );
	
	// Create memory hdc
	HWND hwnd = frameWindow->hwnd();
	HDC wndDc = GetDC(hwnd);
	hMemDc = CreateCompatibleDC(wndDc);
	ReleaseDC(hwnd, wndDc);

	BYTE* pBits;
	BITMAPINFOHEADER bmih;
	ZeroMemory(&bmih, sizeof(BITMAPINFOHEADER));
	bmih.biSize = sizeof(BITMAPINFOHEADER);
	bmih.biWidth = frameWindow->width();
	bmih.biHeight = frameWindow->height();
	bmih.biPlanes = 1;
	bmih.biBitCount = 32;
	bmih.biCompression = BI_RGB;
	bmih.biSizeImage = 0;
	bmih.biXPelsPerMeter = 0;
	bmih.biYPelsPerMeter = 0;
	bmih.biClrUsed = 0;
	bmih.biClrImportant = 0;
	
	hBitmap = CreateDIBSection(hMemDc, (BITMAPINFO*)&bmih, 0, (VOID**)&pBits, NULL, 0);
	hOldBitmap = static_cast<HBITMAP>(SelectObject(hMemDc, hBitmap));

	graphics = Graphics::FromHDC(hMemDc);
	
	//graphics->SetInterpolationMode(InterpolationModeNearestNeighbor);
	//graphics->SetPixelOffsetMode(PixelOffsetModeHalf);
	//graphics->SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);
	//graphics->SetInterpolationMode(Gdiplus::InterpolationModeLowQuality);
}

void GuiPainterPrivate::clearPainter()
{
	Gui_SAFE_DELETE(graphics);

	if (hMemDc) {
		if (hBitmap) {
			if (hOldBitmap) {
				SelectObject(hMemDc, hOldBitmap);
				hOldBitmap = nullptr;
			}

			DeleteObject(hBitmap);
			hBitmap = nullptr;
		}

		DeleteDC(hMemDc);
		hMemDc = nullptr;
	}
}
