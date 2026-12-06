#include "graphics.h"

namespace Utility
{
	namespace Graphics
	{
		SizeF getTextBounds( const Font& font,const StringFormat& strFormat,const std::wstring& szText )
		{
			//GraphicsPath path;
			//FontFamily fontfamily;
			//font.GetFamily(&fontfamily);
			//path.AddString(szText.c_str(),-1,&fontfamily,font.GetStyle(),font.GetSize(),PointF(0,0),&strFormat);
			//RectF rcBound;
			//path.GetBounds(&rcBound);

			//return SizeF(rcBound.Width,rcBound.Height); //path 怎么测不准？？

			HDC hDC = ::GetDC(NULL);
			Gdiplus::Graphics gh(hDC);
			Gdiplus::RectF out;
			Gdiplus::StringFormat *stringFormat = Gdiplus::StringFormat::GenericTypographic()->Clone();
			stringFormat->SetFormatFlags( stringFormat->GetFormatFlags() | Gdiplus::StringFormatFlagsMeasureTrailingSpaces  );
			gh.MeasureString(szText.c_str(),szText.length(),&font,Gdiplus::PointF(0,0),stringFormat,&out);
			::ReleaseDC(NULL,hDC);
			delete stringFormat;
			return Gdiplus::SizeF(out.Width,out.Height);
		}

		// 根据 MimeType 获取 GDI+ 图像编码器的 CLSID
		int getEncoderClsid( const WCHAR* format, CLSID* pClsid )
		{
			UINT num = 0;         // number of image encoders
			UINT size = 0;        // size of the image encoder array in bytes
			ImageCodecInfo* pImageCodecInfo = NULL;
			GetImageEncodersSize(&num, &size);
			if(size == 0)
				return -1; // Failure

			pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
			if(pImageCodecInfo == NULL)
				return -1; // Failure

			GetImageEncoders(num, size, pImageCodecInfo);

			for(UINT j = 0; j < num; ++j)
			{
				if( wcscmp(pImageCodecInfo[j].MimeType, format) == 0 )
				{
					*pClsid = pImageCodecInfo[j].Clsid;
					free(pImageCodecInfo);
					return j; // Success
				}
			}
			free(pImageCodecInfo);
			return -1; // Failure
		}

		//  将 GDI+ Bitmap 保存为 PNG 文件
		bool saveBitmapToPng(Gdiplus::Image* pImage, const std::wstring& filePath) {
			if (!pImage || filePath.empty()) {
				return false;
			}

			CLSID pngClsid;
			getEncoderClsid(L"image/png", &pngClsid);
			Gdiplus::Status status = pImage->Save(filePath.c_str(), &pngClsid, NULL);
			return status == Gdiplus::Ok;
		}
	}
}